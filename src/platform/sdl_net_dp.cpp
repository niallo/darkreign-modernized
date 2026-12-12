#include "socket_host.h"
#include "sdl_net_dp.h"

#include <SDL3/SDL.h>
#include <SDL3_net/SDL_net.h>

#include <miniupnpc/miniupnpc.h>
#include <miniupnpc/upnpcommands.h>
#include <miniupnpc/upnperrors.h>

#include <algorithm>
#include <atomic>
#include <cctype>
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace {

constexpr int DP_RES_OK = 0;
constexpr int DP_RES_EMPTY = 2;
constexpr int DP_RES_BADSIZE = 4;
constexpr int DP_RES_BAD = 5;
constexpr int DP_RES_HOST_NOT_RESPONDING = 16;

constexpr uint16_t DP_ID_BROADCAST = 0xFA00;
constexpr uint16_t DP_ID_NONE = 0xFA01;
constexpr size_t DP_SESSION_DESC_SIZE = 95;
constexpr size_t DP_MAX_APP_PACKET = 255;

constexpr uint8_t WIRE_MSG_HELLO = 1;
constexpr uint8_t WIRE_MSG_WELCOME = 2;
constexpr uint8_t WIRE_MSG_ADD_PLAYER = 3;
constexpr uint8_t WIRE_MSG_DEL_PLAYER = 4;
constexpr uint8_t WIRE_MSG_APP_PACKET = 5;
constexpr uint8_t WIRE_MSG_SESSION_DESC = 6;
constexpr uint8_t WIRE_MSG_KICK = 7;
constexpr uint8_t WIRE_MSG_PING = 8;
constexpr uint8_t WIRE_MSG_PONG = 9;

#pragma pack(push, 1)
struct WireHeader {
    uint8_t msgType;
    uint8_t flags;
    uint16_t idFrom;
    uint16_t idTo;
    uint16_t payloadLen;
};
#pragma pack(pop)

static_assert(sizeof(WireHeader) == 8, "WireHeader must be 8 bytes");

struct RecvQueueItem {
    uint16_t idFrom;
    uint16_t idTo;
    std::vector<uint8_t> data;
};

struct TcpConn {
    Socket fd = invalidSocket;
    bool connecting = false;
    std::vector<uint8_t> txBuf;
};

void configureTcpSocket(Socket fd) {
    setNonblocking(fd);
    int one = 1;
    setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, reinterpret_cast<char *>(&one), sizeof(one));
#ifdef SO_NOSIGPIPE
    setsockopt(fd, SOL_SOCKET, SO_NOSIGPIPE, reinterpret_cast<char *>(&one), sizeof(one));
#endif
}

bool tcpFlush(TcpConn *conn) {
    if (!conn || conn->fd == invalidSocket) return false;
    while (!conn->txBuf.empty()) {
        ssize_t n = ::send(conn->fd, reinterpret_cast<const char *>(conn->txBuf.data()), conn->txBuf.size(), sendFlags);
        if (n > 0) {
            conn->txBuf.erase(conn->txBuf.begin(), conn->txBuf.begin() + n);
        } else if (n < 0 && (wouldBlock() || interrupted())) {
            if (interrupted()) continue;
            break;
        } else {
            return false;
        }
    }
    return true;
}

bool tcpWrite(TcpConn *conn, const void *data, size_t len) {
    if (!conn || conn->fd == invalidSocket) return false;
    const auto *bytes = static_cast<const uint8_t *>(data);
    conn->txBuf.insert(conn->txBuf.end(), bytes, bytes + len);
    return tcpFlush(conn);
}

// Returns >0 bytes read, 0 if would block, -1 on EOF or error.
int tcpRead(TcpConn *conn, void *dst, size_t cap) {
    if (!conn || conn->fd == invalidSocket) return -1;
    for (;;) {
        ssize_t n = ::recv(conn->fd, static_cast<char *>(dst), cap, 0);
        if (n > 0) return static_cast<int>(n);
        if (n == 0) return -1;  // EOF
        if (interrupted()) continue;
        if (wouldBlock()) return 0;
        return -1;
    }
}

void tcpDrainAndClose(TcpConn *conn, int maxMs) {
    if (!conn || conn->fd == invalidSocket) return;
    if (maxMs > 0 && !conn->txBuf.empty()) {
        uint64_t deadline = SDL_GetTicks() + static_cast<uint64_t>(maxMs);
        while (!conn->txBuf.empty()) {
            if (!tcpFlush(conn)) break;
            if (conn->txBuf.empty()) break;
            uint64_t now = SDL_GetTicks();
            if (now >= deadline) break;
            struct pollfd pfd{};
            pfd.fd = conn->fd;
            pfd.events = POLLOUT;
            pollSockets(&pfd, 1, static_cast<int>(deadline - now));
        }
    }
    closeSocket(conn->fd);
    conn->fd = invalidSocket;
    conn->connecting = false;
    conn->txBuf.clear();
}

struct PeerConn {
    uint16_t playerId = DP_ID_NONE;
    bool isLocal = false;
    bool helloDone = false;
    char name[32] = {};
    uint8_t addrBytes[10] = {};
    TcpConn *sock = nullptr;
    std::vector<uint8_t> rxBuf;
    uint32_t rttMs = 0;
    bool hasRtt = false;
    uint64_t lastPingSentMs = 0;
};

using JoinCallbackFn = int (*)(const void *sessionDesc, unsigned long *timeout,
                               unsigned long flags, void *context);
using CreatePlayerCallbackFn = void (*)(unsigned short playerId, long flags,
                                        void *unused, void *context);
using EnumPlayersCallbackFn = void (*)(unsigned short playerId, char *name,
                                       long flags, void *context);

struct UpnpSession {
    std::mutex mu;
    std::thread worker;
    std::atomic<bool> stopRequested{false};
    bool mapped = false;
    uint16_t mappedPort = 0;
    DrUpnpState state = DR_UPNP_IDLE;
    std::string localIp;
    std::string externalIp;
    std::string joinAddress;
    std::string statusText;
    UPNPUrls urls{};
    IGDdatas data{};
    bool urlsValid = false;
};

struct DpContext {
    bool isHost = false;
    bool open = false;
    bool connected = false;
    bool sessionLost = false;
    uint16_t port = 26214;
    uint16_t localPlayerId = DP_ID_NONE;
    uint16_t hostPlayerId = 1;
    uint16_t nextPlayerId = 2;
    char localName[32] = "Player";
    char targetHost[128] = "127.0.0.1";
    uint8_t sessionDesc[DP_SESSION_DESC_SIZE] = {};
    bool hasSessionDesc = false;

    Socket listenFd = invalidSocket;
    TcpConn *clientSock = nullptr;
    std::vector<uint8_t> clientRxBuf;
    uint64_t connectStartMs = 0;
    bool clientHelloSent = false;
    uint32_t hostRttMs = 0;
    bool hasHostRtt = false;
    uint64_t lastClientPingSentMs = 0;

    JoinCallbackFn pendingJoinCb = nullptr;
    void *pendingJoinCtx = nullptr;
    bool pendingJoinReady = false;
    bool pendingJoinOk = false;

    std::mutex ioMu;
    std::thread ioThread;
    std::atomic<bool> ioStop{false};
    Socket wakeSockets[2] = {invalidSocket, invalidSocket};

    std::vector<PeerConn> peers;
    std::deque<RecvQueueItem> rxQueue;
    UpnpSession upnp;
    std::string lastError;
};

struct GlobalNetConfig {
    bool loopback = false;
    bool isHost = true;
    bool enableUpnp = true;
    uint16_t port = 26214;
    char host[128] = "127.0.0.1";
};

GlobalNetConfig g_cfg;
DpContext *g_activeDp = nullptr;
bool g_sdlNetInitialized = false;

void ensureSdlNetInit() {
    if (!g_sdlNetInitialized) {
        if (NET_Init()) {
            g_sdlNetInitialized = true;
        } else {
            std::fprintf(stderr, "[sdl_net_dp] NET_Init failed: %s\n", SDL_GetError());
        }
    }
}

std::string detectLocalLanIp() {
    std::string best = "127.0.0.1";
    int count = 0;
    NET_Address **addresses = NET_GetLocalAddresses(&count);
    if (addresses) {
        for (int i = 0; i < count; ++i) {
            const char *ip = NET_GetAddressString(addresses[i]);
            in_addr parsed{};
            if (ip && inet_pton(AF_INET, ip, &parsed) == 1 &&
                (ntohl(parsed.s_addr) >> 24) != 127) {
                best = ip;
                break;
            }
        }
        NET_FreeLocalAddresses(addresses);
    }
    return best;
}

void upnpStopAndUnmap(UpnpSession &u) {
    u.stopRequested.store(true);
    if (u.worker.joinable()) {
        u.worker.join();
    }
    std::lock_guard<std::mutex> lk(u.mu);
    if (u.mapped && u.urlsValid) {
        char portStr[16];
        std::snprintf(portStr, sizeof(portStr), "%u", static_cast<unsigned>(u.mappedPort));
        int rc = UPNP_DeletePortMapping(u.urls.controlURL, u.data.first.servicetype,
                                        portStr, "TCP", nullptr);
        std::fprintf(stderr, "[sdl_net_dp] UPnP DeletePortMapping(%s/TCP) -> %d\n", portStr, rc);
        u.mapped = false;
    }
    if (u.urlsValid) {
        FreeUPNPUrls(&u.urls);
        u.urlsValid = false;
    }
    u.state = DR_UPNP_IDLE;
}

void upnpStartAsync(UpnpSession &u, uint16_t port, bool enableUpnp) {
    upnpStopAndUnmap(u);
    std::string localIp = detectLocalLanIp();
    char fallbackAddr[128];
    std::snprintf(fallbackAddr, sizeof(fallbackAddr), "%s:%u", localIp.c_str(),
                  static_cast<unsigned>(port));

    const char *envDisable = std::getenv("DR_DISABLE_UPNP");
    bool skipUpnp = !enableUpnp || (envDisable && envDisable[0] == '1');

    {
        std::lock_guard<std::mutex> lk(u.mu);
        u.stopRequested.store(false);
        u.localIp = localIp;
        u.externalIp.clear();
        u.mapped = false;
        u.mappedPort = port;
        if (skipUpnp) {
            u.state = DR_UPNP_UNAVAILABLE;
            u.joinAddress = std::string(fallbackAddr) + " (LAN)";
            u.statusText = "Local / Direct-IP";
            return;
        }
        u.state = DR_UPNP_DISCOVERING;
        u.joinAddress = std::string(fallbackAddr) + " (Discovering UPnP...)";
        u.statusText = "Discovering UPnP IGD...";
    }

    u.worker = std::thread([&u, port, fallbackAddr = std::string(fallbackAddr)]() {
        int error = 0;
        struct UPNPDev *devlist = upnpDiscover(1500, nullptr, nullptr,
                                               UPNP_LOCAL_PORT_ANY, 0, 2, &error);
        if (u.stopRequested.load()) {
            if (devlist) freeUPNPDevlist(devlist);
            return;
        }
        if (!devlist) {
            std::lock_guard<std::mutex> lk(u.mu);
            u.state = DR_UPNP_UNAVAILABLE;
            u.joinAddress = fallbackAddr + " (LAN / Manual Forward)";
            u.statusText = "UPnP unavailable (use LAN or forward port)";
            return;
        }

        UPNPUrls urls{};
        IGDdatas data{};
        char lanAddr[64] = {};
        char wanAddr[64] = {};
#if defined(MINIUPNPC_API_VERSION) && MINIUPNPC_API_VERSION >= 18
        int igdRes = UPNP_GetValidIGD(devlist, &urls, &data, lanAddr, sizeof(lanAddr),
                                      wanAddr, sizeof(wanAddr));
#else
        int igdRes = UPNP_GetValidIGD(devlist, &urls, &data, lanAddr, sizeof(lanAddr));
#endif
        freeUPNPDevlist(devlist);

        if (u.stopRequested.load() || igdRes != 1) {
            if (igdRes != 0) FreeUPNPUrls(&urls);
            std::lock_guard<std::mutex> lk(u.mu);
            u.state = DR_UPNP_UNAVAILABLE;
            u.joinAddress = fallbackAddr + " (LAN / Manual Forward)";
            u.statusText = "No UPnP IGD found (use LAN or forward port)";
            return;
        }

        char portStr[16];
        std::snprintf(portStr, sizeof(portStr), "%u", static_cast<unsigned>(port));
        int mapRc = UPNP_AddPortMapping(urls.controlURL, data.first.servicetype,
                                        portStr, portStr, lanAddr,
                                        "Dark Reign", "TCP", nullptr, "0");

        char extIp[64] = {};
        int extRc = UPNP_GetExternalIPAddress(urls.controlURL, data.first.servicetype, extIp);
        if (extRc != UPNPCOMMAND_SUCCESS || extIp[0] == '\0') {
            std::snprintf(extIp, sizeof(extIp), "%s", wanAddr[0] ? wanAddr : lanAddr);
        }

        std::lock_guard<std::mutex> lk(u.mu);
        if (u.stopRequested.load()) {
            if (mapRc == UPNPCOMMAND_SUCCESS) {
                UPNP_DeletePortMapping(urls.controlURL, data.first.servicetype,
                                       portStr, "TCP", nullptr);
            }
            FreeUPNPUrls(&urls);
            return;
        }

        if (mapRc == UPNPCOMMAND_SUCCESS) {
            u.urls = urls;
            u.data = data;
            u.urlsValid = true;
            u.mapped = true;
            u.mappedPort = port;
            u.state = DR_UPNP_OPEN;
            u.externalIp = extIp;
            char openAddr[128];
            std::snprintf(openAddr, sizeof(openAddr), "%s:%u (UPnP Open)",
                          extIp, static_cast<unsigned>(port));
            u.joinAddress = openAddr;
            u.statusText = "UPnP Port Open";
            std::fprintf(stderr, "[sdl_net_dp] UPnP mapped TCP %s -> %s:%s (ext=%s)\n",
                         portStr, lanAddr, portStr, extIp);
        } else {
            FreeUPNPUrls(&urls);
            u.state = DR_UPNP_UNAVAILABLE;
            u.joinAddress = fallbackAddr + " (LAN / Manual Forward)";
            u.statusText = "UPnP map failed (use LAN or forward port)";
            std::fprintf(stderr, "[sdl_net_dp] UPnP AddPortMapping failed (%d: %s)\n",
                         mapRc, strupnperror(mapRc));
        }
    });
}

bool sendWireMsg(TcpConn *sock, uint8_t msgType, uint16_t idFrom, uint16_t idTo,
                 const void *payload, uint16_t payloadLen) {
    if (!sock || sock->fd == invalidSocket) return false;
    WireHeader hdr{};
    hdr.msgType = msgType;
    hdr.flags = 0;
    hdr.idFrom = idFrom;
    hdr.idTo = idTo;
    hdr.payloadLen = payloadLen;

    uint8_t stackBuf[sizeof(WireHeader) + 512];
    size_t total = sizeof(WireHeader) + payloadLen;
    if (total <= sizeof(stackBuf)) {
        std::memcpy(stackBuf, &hdr, sizeof(WireHeader));
        if (payloadLen > 0 && payload) {
            std::memcpy(stackBuf + sizeof(WireHeader), payload, payloadLen);
        }
        return tcpWrite(sock, stackBuf, total);
    }

    std::vector<uint8_t> frame(total);
    std::memcpy(frame.data(), &hdr, sizeof(WireHeader));
    if (payloadLen > 0 && payload) {
        std::memcpy(frame.data() + sizeof(WireHeader), payload, payloadLen);
    }
    return tcpWrite(sock, frame.data(), frame.size());
}

void enqueueLocalPacket(DpContext *ctx, uint16_t idFrom, uint16_t idTo,
                        const void *data, size_t len) {
    if (!ctx || len == 0 || len > DP_MAX_APP_PACKET) return;
    RecvQueueItem item;
    item.idFrom = idFrom;
    item.idTo = idTo;
    item.data.resize(len);
    std::memcpy(item.data.data(), data, len);
    ctx->rxQueue.push_back(std::move(item));
}

void enqueueAddPlayerSysPacket(DpContext *ctx, uint16_t playerId, const char *name,
                               const uint8_t addrBytes[10]) {
    // 2-byte tag 0x3164 + NetSessionAddPlayerPacket (30 bytes) = 32 bytes
    uint8_t pkt[32] = {};
    uint16_t tag = 0x3164;
    std::memcpy(pkt + 0, &tag, 2);
    std::memcpy(pkt + 2, &playerId, 2);
    // pkt + 4..5: reserved = 0
    if (addrBytes) {
        std::memcpy(pkt + 6, addrBytes, 10);
    }
    if (name) {
        std::strncpy(reinterpret_cast<char *>(pkt + 16), name, 15);
        pkt[31] = '\0';
    }
    enqueueLocalPacket(ctx, playerId, ctx->localPlayerId, pkt, sizeof(pkt));
}

void enqueueDelPlayerSysPacket(DpContext *ctx, uint16_t playerId) {
    uint8_t pkt[4] = {};
    uint16_t tag = 0x3264;
    std::memcpy(pkt + 0, &tag, 2);
    std::memcpy(pkt + 2, &playerId, 2);
    enqueueLocalPacket(ctx, playerId, ctx->localPlayerId, pkt, sizeof(pkt));
}

void enqueueSessionLostSysPacket(DpContext *ctx) {
    uint8_t pkt[4] = {};
    uint16_t tag = 0x3964;
    std::memcpy(pkt + 0, &tag, 2);
    enqueueLocalPacket(ctx, ctx->hostPlayerId, ctx->localPlayerId, pkt, sizeof(pkt));
}

void updateSessionCurrentPlayers(DpContext *ctx) {
    if (!ctx) return;
    uint16_t count = 0;
    for (const auto &p : ctx->peers) {
        if (p.playerId != DP_ID_NONE && (p.isLocal || p.helloDone)) {
            ++count;
        }
    }
    std::memcpy(ctx->sessionDesc + 0x0f, &count, 2);
}

void hostBroadcastWire(DpContext *ctx, uint8_t msgType, uint16_t idFrom, uint16_t idTo,
                       const void *payload, uint16_t payloadLen, uint16_t excludeId = DP_ID_NONE) {
    for (auto &p : ctx->peers) {
        if (!p.isLocal && p.helloDone && p.sock && p.playerId != excludeId) {
            sendWireMsg(p.sock, msgType, idFrom, idTo, payload, payloadLen);
        }
    }
}

void hostRemovePeer(DpContext *ctx, size_t idx) {
    if (idx >= ctx->peers.size()) return;
    PeerConn p = ctx->peers[idx];
    if (p.sock) {
        tcpDrainAndClose(p.sock, 0);
        delete p.sock;
    }
    ctx->peers.erase(ctx->peers.begin() + static_cast<ptrdiff_t>(idx));
    updateSessionCurrentPlayers(ctx);

    if (p.helloDone && p.playerId != DP_ID_NONE) {
        std::fprintf(stderr, "[sdl_net_dp] Host: peer %u (%s) disconnected\n",
                     static_cast<unsigned>(p.playerId), p.name);
        enqueueDelPlayerSysPacket(ctx, p.playerId);
        uint16_t delId = p.playerId;
        hostBroadcastWire(ctx, WIRE_MSG_DEL_PLAYER, ctx->hostPlayerId, DP_ID_BROADCAST,
                          &delId, sizeof(delId));
    }
}

void hostSendWelcome(DpContext *ctx, PeerConn &client) {
    std::vector<uint8_t> buf;
    auto pushU16 = [&](uint16_t v) {
        buf.push_back(static_cast<uint8_t>(v & 0xFF));
        buf.push_back(static_cast<uint8_t>((v >> 8) & 0xFF));
    };
    pushU16(client.playerId);
    pushU16(ctx->hostPlayerId);
    buf.insert(buf.end(), ctx->sessionDesc, ctx->sessionDesc + DP_SESSION_DESC_SIZE);

    std::vector<const PeerConn *> readyPeers;
    for (const auto &p : ctx->peers) {
        if (p.playerId != DP_ID_NONE && (p.isLocal || p.helloDone)) {
            readyPeers.push_back(&p);
        }
    }
    buf.push_back(static_cast<uint8_t>(readyPeers.size()));
    for (const PeerConn *p : readyPeers) {
        pushU16(p->playerId);
        char name16[16] = {};
        std::strncpy(name16, p->name, 15);
        buf.insert(buf.end(), reinterpret_cast<const uint8_t *>(name16),
                   reinterpret_cast<const uint8_t *>(name16) + 16);
    }
    sendWireMsg(client.sock, WIRE_MSG_WELCOME, ctx->hostPlayerId, client.playerId,
                buf.data(), static_cast<uint16_t>(buf.size()));
}

void pollHost(DpContext *ctx) {
    if (ctx->listenFd == invalidSocket) return;

    // Accept all pending incoming TCP connections
    for (;;) {
        struct sockaddr_storage ss{};
        socklen_t slen = sizeof(ss);
        Socket cfd = ::accept(ctx->listenFd, reinterpret_cast<struct sockaddr *>(&ss), &slen);
        if (cfd == invalidSocket) {
            if (interrupted()) continue;
            break;
        }
        configureTcpSocket(cfd);
        auto *incoming = new TcpConn();
        incoming->fd = cfd;
        PeerConn peer;
        peer.sock = incoming;
        peer.isLocal = false;
        peer.helloDone = false;
        peer.playerId = DP_ID_NONE;
        if (ss.ss_family == AF_INET) {
            auto *sa4 = reinterpret_cast<struct sockaddr_in *>(&ss);
            std::memcpy(peer.addrBytes, &sa4->sin_addr, 4);
        } else if (ss.ss_family == AF_INET6) {
            auto *sa6 = reinterpret_cast<struct sockaddr_in6 *>(&ss);
            std::memcpy(peer.addrBytes, &sa6->sin6_addr, 10);
        }
        ctx->peers.push_back(std::move(peer));
        std::fprintf(stderr, "[sdl_net_dp] Host: accepted incoming TCP connection (TCP_NODELAY)\n");
    }

    // Flush and read from all client sockets
    for (size_t i = 0; i < ctx->peers.size();) {
        if (ctx->peers[i].isLocal || !ctx->peers[i].sock) {
            ++i;
            continue;
        }
        if (!tcpFlush(ctx->peers[i].sock)) {
            hostRemovePeer(ctx, i);
            continue;
        }
        uint8_t tmp[2048];
        bool disconnected = false;
        for (;;) {
            int n = tcpRead(ctx->peers[i].sock, tmp, sizeof(tmp));
            if (n > 0) {
                ctx->peers[i].rxBuf.insert(ctx->peers[i].rxBuf.end(), tmp, tmp + n);
            } else if (n == 0) {
                break;
            } else {
                disconnected = true;
                break;
            }
        }
        if (disconnected) {
            hostRemovePeer(ctx, i);
            continue;
        }

        // Process complete frames
        auto &rx = ctx->peers[i].rxBuf;
        bool peerRemoved = false;
        while (rx.size() >= sizeof(WireHeader)) {
            WireHeader hdr{};
            std::memcpy(&hdr, rx.data(), sizeof(WireHeader));
            if (hdr.payloadLen > 4096) {
                hostRemovePeer(ctx, i);
                peerRemoved = true;
                break;
            }
            if (rx.size() < sizeof(WireHeader) + hdr.payloadLen) {
                break;
            }
            std::vector<uint8_t> payload(rx.begin() + sizeof(WireHeader),
                                         rx.begin() + sizeof(WireHeader) + hdr.payloadLen);
            rx.erase(rx.begin(), rx.begin() + sizeof(WireHeader) + hdr.payloadLen);

            if (hdr.msgType == WIRE_MSG_HELLO && !ctx->peers[i].helloDone) {
                uint16_t maxPlayers = 8;
                std::memcpy(&maxPlayers, ctx->sessionDesc + 0x11, 2);
                if (maxPlayers == 0 || maxPlayers > 8) maxPlayers = 8;
                uint32_t extraFlags = 0;
                std::memcpy(&extraFlags, ctx->sessionDesc + 0x4f, 4);

                size_t activeCount = 0;
                for (const auto &p : ctx->peers) {
                    if (p.playerId != DP_ID_NONE && (p.isLocal || p.helloDone)) ++activeCount;
                }
                if (activeCount >= maxPlayers || (extraFlags & 1u)) {
                    sendWireMsg(ctx->peers[i].sock, WIRE_MSG_KICK, ctx->hostPlayerId, DP_ID_NONE,
                                nullptr, 0);
                    hostRemovePeer(ctx, i);
                    peerRemoved = true;
                    break;
                }

                ctx->peers[i].playerId = ctx->nextPlayerId++;
                ctx->peers[i].helloDone = true;
                std::memset(ctx->peers[i].name, 0, sizeof(ctx->peers[i].name));
                if (!payload.empty()) {
                    size_t copyLen = std::min<size_t>(payload.size(), sizeof(ctx->peers[i].name) - 1);
                    std::memcpy(ctx->peers[i].name, payload.data(), copyLen);
                } else {
                    std::snprintf(ctx->peers[i].name, sizeof(ctx->peers[i].name),
                                  "Player%u", static_cast<unsigned>(ctx->peers[i].playerId));
                }
                updateSessionCurrentPlayers(ctx);

                uint16_t assignedId = ctx->peers[i].playerId;
                std::fprintf(stderr, "[sdl_net_dp] Host: assigned playerId=%u name=\"%s\"\n",
                             static_cast<unsigned>(assignedId), ctx->peers[i].name);

                // Send WELCOME to the new client and an immediate PING to measure RTT
                hostSendWelcome(ctx, ctx->peers[i]);
                {
                    uint64_t nowMs = SDL_GetTicks();
                    ctx->peers[i].lastPingSentMs = nowMs;
                    sendWireMsg(ctx->peers[i].sock, WIRE_MSG_PING, ctx->hostPlayerId, assignedId,
                                &nowMs, sizeof(nowMs));
                }

                // Broadcast ADD_PLAYER to other connected clients
                uint8_t addPayload[18] = {};
                std::memcpy(addPayload, &assignedId, 2);
                std::strncpy(reinterpret_cast<char *>(addPayload + 2), ctx->peers[i].name, 15);
                hostBroadcastWire(ctx, WIRE_MSG_ADD_PLAYER, ctx->hostPlayerId, DP_ID_BROADCAST,
                                  addPayload, sizeof(addPayload), assignedId);

                // Enqueue ADD_PLAYER into Host's own dpReceive queue
                enqueueAddPlayerSysPacket(ctx, assignedId, ctx->peers[i].name,
                                          ctx->peers[i].addrBytes);
            } else if (hdr.msgType == WIRE_MSG_PING && payload.size() >= sizeof(uint64_t)) {
                sendWireMsg(ctx->peers[i].sock, WIRE_MSG_PONG, ctx->hostPlayerId,
                            ctx->peers[i].playerId, payload.data(), sizeof(uint64_t));
            } else if (hdr.msgType == WIRE_MSG_PONG && payload.size() >= sizeof(uint64_t)) {
                uint64_t sentMs = 0;
                std::memcpy(&sentMs, payload.data(), sizeof(sentMs));
                uint64_t nowMs = SDL_GetTicks();
                if (nowMs >= sentMs) {
                    uint32_t sample = static_cast<uint32_t>(nowMs - sentMs);
                    if (sample == 0) sample = 1;
                    if (sample < 10000) {
                        ctx->peers[i].rttMs = ctx->peers[i].hasRtt
                                                  ? (ctx->peers[i].rttMs * 3 + sample) / 4
                                                  : sample;
                        ctx->peers[i].hasRtt = true;
                    }
                }
            } else if (hdr.msgType == WIRE_MSG_APP_PACKET && ctx->peers[i].helloDone) {
                uint16_t senderId = ctx->peers[i].playerId;
                if (hdr.idTo == ctx->localPlayerId || hdr.idTo == 0 || hdr.idTo == DP_ID_BROADCAST) {
                    enqueueLocalPacket(ctx, senderId, hdr.idTo, payload.data(), payload.size());
                }
                if (hdr.idTo == 0 || hdr.idTo == DP_ID_BROADCAST) {
                    hostBroadcastWire(ctx, WIRE_MSG_APP_PACKET, senderId, hdr.idTo,
                                      payload.data(), static_cast<uint16_t>(payload.size()), senderId);
                } else if (hdr.idTo != ctx->localPlayerId) {
                    for (auto &dst : ctx->peers) {
                        if (!dst.isLocal && dst.helloDone && dst.playerId == hdr.idTo && dst.sock) {
                            sendWireMsg(dst.sock, WIRE_MSG_APP_PACKET, senderId, hdr.idTo,
                                        payload.data(), static_cast<uint16_t>(payload.size()));
                            break;
                        }
                    }
                }
            }
        }
        if (!peerRemoved) {
            uint64_t nowMs = SDL_GetTicks();
            if (ctx->peers[i].helloDone && ctx->peers[i].sock &&
                nowMs - ctx->peers[i].lastPingSentMs >= 1000) {
                ctx->peers[i].lastPingSentMs = nowMs;
                sendWireMsg(ctx->peers[i].sock, WIRE_MSG_PING, ctx->hostPlayerId,
                            ctx->peers[i].playerId, &nowMs, sizeof(nowMs));
            }
            ++i;
        }
    }
}

void markPendingJoinResultLocked(DpContext *ctx, bool ok) {
    if (!ctx->pendingJoinCb) return;
    ctx->pendingJoinReady = true;
    ctx->pendingJoinOk = ok;
}

void flushPendingJoinCallback(DpContext *ctx) {
    JoinCallbackFn cb = nullptr;
    void *cbCtx = nullptr;
    bool ok = false;
    uint8_t descCopy[DP_SESSION_DESC_SIZE] = {};
    {
        std::lock_guard<std::mutex> lk(ctx->ioMu);
        if (!ctx->pendingJoinReady || !ctx->pendingJoinCb) return;
        cb = ctx->pendingJoinCb;
        cbCtx = ctx->pendingJoinCtx;
        ok = ctx->pendingJoinOk;
        ctx->pendingJoinCb = nullptr;
        ctx->pendingJoinCtx = nullptr;
        ctx->pendingJoinReady = false;
        std::memcpy(descCopy, ctx->sessionDesc, DP_SESSION_DESC_SIZE);
    }
    unsigned long timeout = 0;
    cb(ok ? descCopy : nullptr, &timeout, 0, cbCtx);
}

void clientHandleDisconnect(DpContext *ctx, const char *reason) {
    if (ctx->clientSock) {
        tcpDrainAndClose(ctx->clientSock, 0);
        delete ctx->clientSock;
        ctx->clientSock = nullptr;
    }
    ctx->lastError = reason ? reason : "Disconnected from host";
    if (ctx->pendingJoinCb) {
        std::fprintf(stderr, "[sdl_net_dp] Client: join failed (%s)\n", ctx->lastError.c_str());
        markPendingJoinResultLocked(ctx, false);
        return;
    }
    if (!ctx->sessionLost) {
        std::fprintf(stderr, "[sdl_net_dp] Client: host disconnected (%s)\n", ctx->lastError.c_str());
        ctx->sessionLost = true;
        ctx->connected = false;
        enqueueSessionLostSysPacket(ctx);
    }
}

void pollClient(DpContext *ctx) {
    if (!ctx->clientSock) return;

    if (!ctx->clientHelloSent) {
        if (ctx->clientSock->connecting) {
            struct pollfd pfd{};
            pfd.fd = ctx->clientSock->fd;
            pfd.events = POLLOUT;
            int prc = pollSockets(&pfd, 1, 0);
            if (prc == 0) {
                if (SDL_GetTicks() - ctx->connectStartMs > 5000) {
                    clientHandleDisconnect(ctx, "Connection timed out");
                }
                return;
            }
            int soErr = 0;
            socklen_t soLen = sizeof(soErr);
            if (prc < 0 || getsockopt(ctx->clientSock->fd, SOL_SOCKET, SO_ERROR, reinterpret_cast<char *>(&soErr), &soLen) != 0 || soErr != 0) {
                clientHandleDisconnect(ctx, "Connection refused or unreachable");
                return;
            }
            ctx->clientSock->connecting = false;
        }
        char helloName[32] = {};
        std::strncpy(helloName, ctx->localName, sizeof(helloName) - 1);
        if (!sendWireMsg(ctx->clientSock, WIRE_MSG_HELLO, 0, 1, helloName, sizeof(helloName))) {
            clientHandleDisconnect(ctx, "Failed to send HELLO");
            return;
        }
        ctx->clientHelloSent = true;
        std::fprintf(stderr, "[sdl_net_dp] Client: TCP connected (TCP_NODELAY), sent HELLO(\"%s\")\n", helloName);
    }

    if (!tcpFlush(ctx->clientSock)) {
        clientHandleDisconnect(ctx, "Host closed connection");
        return;
    }

    uint8_t tmp[2048];
    for (;;) {
        int n = tcpRead(ctx->clientSock, tmp, sizeof(tmp));
        if (n > 0) {
            ctx->clientRxBuf.insert(ctx->clientRxBuf.end(), tmp, tmp + n);
        } else if (n == 0) {
            break;
        } else {
            clientHandleDisconnect(ctx, "Host closed connection");
            return;
        }
    }

    auto &rx = ctx->clientRxBuf;
    while (rx.size() >= sizeof(WireHeader)) {
        WireHeader hdr{};
        std::memcpy(&hdr, rx.data(), sizeof(WireHeader));
        if (hdr.payloadLen > 4096) {
            clientHandleDisconnect(ctx, "Corrupt wire frame");
            return;
        }
        if (rx.size() < sizeof(WireHeader) + hdr.payloadLen) {
            break;
        }
        std::vector<uint8_t> payload(rx.begin() + sizeof(WireHeader),
                                     rx.begin() + sizeof(WireHeader) + hdr.payloadLen);
        rx.erase(rx.begin(), rx.begin() + sizeof(WireHeader) + hdr.payloadLen);

        if (hdr.msgType == WIRE_MSG_WELCOME) {
            if (payload.size() < 4 + DP_SESSION_DESC_SIZE + 1) {
                clientHandleDisconnect(ctx, "Short WELCOME");
                return;
            }
            uint16_t assignedId = 0, hostId = 1;
            std::memcpy(&assignedId, payload.data() + 0, 2);
            std::memcpy(&hostId, payload.data() + 2, 2);
            std::memcpy(ctx->sessionDesc, payload.data() + 4, DP_SESSION_DESC_SIZE);
            ctx->hasSessionDesc = true;
            ctx->localPlayerId = assignedId;
            ctx->hostPlayerId = hostId;
            ctx->connected = true;

            uint8_t count = payload[4 + DP_SESSION_DESC_SIZE];
            size_t off = 4 + DP_SESSION_DESC_SIZE + 1;
            ctx->peers.clear();
            for (uint8_t i = 0; i < count && off + 18 <= payload.size(); ++i, off += 18) {
                PeerConn p;
                std::memcpy(&p.playerId, payload.data() + off, 2);
                std::memcpy(p.name, payload.data() + off + 2, 16);
                p.name[16] = '\0';
                p.isLocal = (p.playerId == assignedId);
                p.helloDone = true;
                ctx->peers.push_back(p);
                enqueueAddPlayerSysPacket(ctx, p.playerId, p.name, p.addrBytes);
            }
            std::fprintf(stderr, "[sdl_net_dp] Client: WELCOME assignedId=%u hostId=%u peers=%u\n",
                         static_cast<unsigned>(assignedId), static_cast<unsigned>(hostId),
                         static_cast<unsigned>(count));
            {
                uint64_t nowMs = SDL_GetTicks();
                ctx->lastClientPingSentMs = nowMs;
                sendWireMsg(ctx->clientSock, WIRE_MSG_PING, assignedId, hostId,
                            &nowMs, sizeof(nowMs));
            }
            markPendingJoinResultLocked(ctx, true);
        } else if (hdr.msgType == WIRE_MSG_PING && payload.size() >= sizeof(uint64_t)) {
            sendWireMsg(ctx->clientSock, WIRE_MSG_PONG, ctx->localPlayerId, ctx->hostPlayerId,
                        payload.data(), sizeof(uint64_t));
        } else if (hdr.msgType == WIRE_MSG_PONG && payload.size() >= sizeof(uint64_t)) {
            uint64_t sentMs = 0;
            std::memcpy(&sentMs, payload.data(), sizeof(sentMs));
            uint64_t nowMs = SDL_GetTicks();
            if (nowMs >= sentMs) {
                uint32_t sample = static_cast<uint32_t>(nowMs - sentMs);
                if (sample == 0) sample = 1;
                if (sample < 10000) {
                    ctx->hostRttMs = ctx->hasHostRtt
                                         ? (ctx->hostRttMs * 3 + sample) / 4
                                         : sample;
                    ctx->hasHostRtt = true;
                }
            }
        } else if (hdr.msgType == WIRE_MSG_ADD_PLAYER && payload.size() >= 18) {
            PeerConn p;
            std::memcpy(&p.playerId, payload.data(), 2);
            std::memcpy(p.name, payload.data() + 2, 16);
            p.name[16] = '\0';
            p.isLocal = (p.playerId == ctx->localPlayerId);
            p.helloDone = true;
            bool exists = false;
            for (const auto &ep : ctx->peers) {
                if (ep.playerId == p.playerId) { exists = true; break; }
            }
            if (!exists) ctx->peers.push_back(p);
            enqueueAddPlayerSysPacket(ctx, p.playerId, p.name, p.addrBytes);
        } else if (hdr.msgType == WIRE_MSG_DEL_PLAYER && payload.size() >= 2) {
            uint16_t delId = 0;
            std::memcpy(&delId, payload.data(), 2);
            ctx->peers.erase(
                std::remove_if(ctx->peers.begin(), ctx->peers.end(),
                               [delId](const PeerConn &p) { return p.playerId == delId; }),
                ctx->peers.end());
            enqueueDelPlayerSysPacket(ctx, delId);
        } else if (hdr.msgType == WIRE_MSG_SESSION_DESC && payload.size() >= DP_SESSION_DESC_SIZE) {
            std::memcpy(ctx->sessionDesc, payload.data(), DP_SESSION_DESC_SIZE);
            ctx->hasSessionDesc = true;
        } else if (hdr.msgType == WIRE_MSG_APP_PACKET) {
            enqueueLocalPacket(ctx, hdr.idFrom, hdr.idTo, payload.data(), payload.size());
        } else if (hdr.msgType == WIRE_MSG_KICK) {
            clientHandleDisconnect(ctx, "Kicked or session full");
            return;
        }
    }

    if (ctx->connected && ctx->clientSock) {
        uint64_t nowMs = SDL_GetTicks();
        if (nowMs - ctx->lastClientPingSentMs >= 1000) {
            ctx->lastClientPingSentMs = nowMs;
            sendWireMsg(ctx->clientSock, WIRE_MSG_PING, ctx->localPlayerId, ctx->hostPlayerId,
                        &nowMs, sizeof(nowMs));
        }
    }
}

void wakeIoThread(DpContext *ctx) {
    if (!ctx || ctx->wakeSockets[1] == invalidSocket) return;
    uint8_t b = 1;
    ssize_t unused = ::send(ctx->wakeSockets[1], reinterpret_cast<const char *>(&b), 1, 0);
    (void)unused;
}

void ioThreadMain(DpContext *ctx) {
    std::vector<struct pollfd> pfds;
    while (!ctx->ioStop.load()) {
        pfds.clear();
        {
            std::lock_guard<std::mutex> lk(ctx->ioMu);
            if (ctx->wakeSockets[0] != invalidSocket) {
                pfds.push_back({ctx->wakeSockets[0], POLLIN, 0});
            }
            if (ctx->open) {
                if (ctx->isHost) {
                    if (ctx->listenFd != invalidSocket) {
                        pfds.push_back({ctx->listenFd, POLLIN, 0});
                    }
                    for (const auto &p : ctx->peers) {
                        if (!p.isLocal && p.sock && p.sock->fd != invalidSocket) {
                            short ev = POLLIN;
                            if (!p.sock->txBuf.empty()) ev |= POLLOUT;
                            pfds.push_back({p.sock->fd, ev, 0});
                        }
                    }
                } else if (ctx->clientSock && ctx->clientSock->fd != invalidSocket) {
                    short ev = ctx->clientSock->connecting ? POLLOUT : POLLIN;
                    if (!ctx->clientSock->txBuf.empty()) ev |= POLLOUT;
                    pfds.push_back({ctx->clientSock->fd, ev, 0});
                }
            }
        }

        if (!pfds.empty()) {
            pollSockets(pfds.data(), pfds.size(), 25);
        } else {
            SDL_Delay(10);
        }

        if (ctx->ioStop.load()) break;

        {
            std::lock_guard<std::mutex> lk(ctx->ioMu);
            if (ctx->wakeSockets[0] != invalidSocket) {
                uint8_t drain[64];
                while (::recv(ctx->wakeSockets[0], reinterpret_cast<char *>(drain), sizeof(drain), 0) > 0) {}
            }
            if (ctx->open) {
                if (ctx->isHost) {
                    pollHost(ctx);
                } else {
                    pollClient(ctx);
                }
            }
        }
    }
}

void startIoThread(DpContext *ctx) {
    if (!ctx || ctx->ioThread.joinable()) return;
    openWakeSockets(ctx->wakeSockets);
    ctx->ioStop.store(false);
    ctx->ioThread = std::thread(ioThreadMain, ctx);
}

void stopIoThread(DpContext *ctx) {
    if (!ctx) return;
    ctx->ioStop.store(true);
    wakeIoThread(ctx);
    if (ctx->ioThread.joinable()) {
        ctx->ioThread.join();
    }
    for (int i = 0; i < 2; ++i) {
        if (ctx->wakeSockets[i] != invalidSocket) {
            closeSocket(ctx->wakeSockets[i]);
            ctx->wakeSockets[i] = invalidSocket;
        }
    }
}

void closeDpContext(DpContext *ctx) {
    if (!ctx) return;
    stopIoThread(ctx);
    upnpStopAndUnmap(ctx->upnp);

    std::lock_guard<std::mutex> lk(ctx->ioMu);
    for (auto &p : ctx->peers) {
        if (p.sock) {
            tcpDrainAndClose(p.sock, 50);
            delete p.sock;
            p.sock = nullptr;
        }
    }
    ctx->peers.clear();

    if (ctx->listenFd != invalidSocket) {
        closeSocket(ctx->listenFd);
        ctx->listenFd = invalidSocket;
    }
    if (ctx->clientSock) {
        tcpDrainAndClose(ctx->clientSock, 50);
        delete ctx->clientSock;
        ctx->clientSock = nullptr;
    }
    ctx->clientRxBuf.clear();
    ctx->rxQueue.clear();
    ctx->open = false;
    ctx->connected = false;
    ctx->pendingJoinCb = nullptr;
    ctx->pendingJoinCtx = nullptr;
    ctx->pendingJoinReady = false;
    ctx->hostRttMs = 0;
    ctx->hasHostRtt = false;
}

}  // namespace

void dr_net_configure_host(uint16_t port, bool enableUpnp) {
    g_cfg.loopback = false;
    g_cfg.isHost = true;
    g_cfg.port = port ? port : 26214;
    g_cfg.enableUpnp = enableUpnp;
}

void dr_net_configure_loopback(uint16_t port) {
    g_cfg.loopback = true;
    g_cfg.isHost = true;
    g_cfg.port = port;
    g_cfg.enableUpnp = false;
}

void dr_net_configure_join(const char *host, uint16_t port) {
    g_cfg.isHost = false;
    g_cfg.port = port ? port : 26214;
    std::snprintf(g_cfg.host, sizeof(g_cfg.host), "%s",
                  (host && *host) ? host : "127.0.0.1");
}

bool dr_net_parse_host_port(const char *spec, char *hostOut, size_t hostOutLen,
                            uint16_t *portOut, uint16_t defaultPort) {
    if (!spec || !*spec || !hostOut || hostOutLen == 0) return false;
    while (*spec && std::isspace(static_cast<unsigned char>(*spec))) ++spec;
    if (!*spec) return false;

    const char *colon = std::strrchr(spec, ':');
    uint16_t port = defaultPort;
    size_t hostLen = std::strlen(spec);
    if (colon && colon > spec) {
        char *endp = nullptr;
        unsigned long parsed = std::strtoul(colon + 1, &endp, 10);
        if (endp && (*endp == '\0' || std::isspace(static_cast<unsigned char>(*endp))) &&
            parsed > 0 && parsed <= 65535) {
            port = static_cast<uint16_t>(parsed);
            hostLen = static_cast<size_t>(colon - spec);
        }
    }
    while (hostLen > 0 && std::isspace(static_cast<unsigned char>(spec[hostLen - 1]))) {
        --hostLen;
    }
    if (hostLen == 0 || hostLen >= hostOutLen) return false;
    std::memcpy(hostOut, spec, hostLen);
    hostOut[hostLen] = '\0';
    if (portOut) *portOut = port;
    return true;
}

void dr_net_get_status(DrNetStatus *out) {
    if (!out) return;
    std::memset(out, 0, sizeof(*out));
    DpContext *ctx = g_activeDp;
    if (!ctx) {
        out->port = g_cfg.port;
        out->localPlayerId = DP_ID_NONE;
        std::snprintf(out->statusText, sizeof(out->statusText), "Offline");
        return;
    }
    bool isHost = false;
    bool connected = false;
    bool sessionLost = false;
    uint16_t port = 0;
    char targetHostCopy[128] = {};
    {
        std::lock_guard<std::mutex> lk(ctx->ioMu);
        out->active = ctx->open;
        out->isHost = ctx->isHost;
        out->connected = ctx->connected;
        out->sessionLost = ctx->sessionLost;
        out->port = ctx->port;
        out->localPlayerId = ctx->localPlayerId;
        int count = 0;
        for (const auto &p : ctx->peers) {
            if (p.playerId != DP_ID_NONE && (p.isLocal || p.helloDone)) ++count;
        }
        out->peerCount = count;
        std::snprintf(out->lastError, sizeof(out->lastError), "%s", ctx->lastError.c_str());
        isHost = ctx->isHost;
        connected = ctx->connected;
        sessionLost = ctx->sessionLost;
        port = ctx->port;
        std::snprintf(targetHostCopy, sizeof(targetHostCopy), "%s", ctx->targetHost);
    }

    if (isHost) {
        std::lock_guard<std::mutex> lk(ctx->upnp.mu);
        out->upnpState = ctx->upnp.state;
        std::snprintf(out->joinAddress, sizeof(out->joinAddress), "%s",
                      ctx->upnp.joinAddress.c_str());
        std::snprintf(out->statusText, sizeof(out->statusText), "%s",
                      ctx->upnp.statusText.c_str());
    } else {
        out->upnpState = DR_UPNP_IDLE;
        std::snprintf(out->joinAddress, sizeof(out->joinAddress), "%s:%u",
                      targetHostCopy, static_cast<unsigned>(port));
        std::snprintf(out->statusText, sizeof(out->statusText), "%s",
                      sessionLost ? "Host disconnected"
                      : (connected ? "Connected to host" : "Connecting..."));
    }
}

uint32_t dr_net_get_player_rtt_ms(uint16_t playerId) {
    DpContext *ctx = g_activeDp;
    if (!ctx) return 0;
    std::lock_guard<std::mutex> lk(ctx->ioMu);
    if (!ctx->open) return 0;
    if (!ctx->isHost) {
        if (playerId == ctx->hostPlayerId && ctx->hasHostRtt) {
            return ctx->hostRttMs;
        }
        return 0;
    }
    for (const auto &p : ctx->peers) {
        if (p.playerId == playerId) {
            return p.hasRtt ? p.rttMs : 0;
        }
    }
    return 0;
}

uint32_t dr_net_get_worst_rtt_ms(void) {
    DpContext *ctx = g_activeDp;
    if (!ctx) return 0;
    std::lock_guard<std::mutex> lk(ctx->ioMu);
    if (!ctx->open) return 0;
    if (!ctx->isHost) {
        return ctx->hasHostRtt ? ctx->hostRttMs : 0;
    }
    uint32_t worst = 0;
    for (const auto &p : ctx->peers) {
        if (!p.isLocal && p.helloDone && p.hasRtt && p.rttMs > worst) {
            worst = p.rttMs;
        }
    }
    return worst;
}

void dr_net_poll_transport(void) {
    DpContext *ctx = g_activeDp;
    if (!ctx) return;
    flushPendingJoinCallback(ctx);
}

void dr_net_shutdown_all(void) {
    if (g_activeDp) {
        closeDpContext(g_activeDp);
    }
    if (g_sdlNetInitialized) {
        NET_Quit();
        g_sdlNetInitialized = false;
    }
}

extern "C" {

extern char g_netSessionLocalPlayerName[];

int dpCreate(void **dpOut, const char * /*dllName*/, void * /*commInit*/, const char * /*thawFile*/) {
    ensureSdlNetInit();
    if (!dpOut) return DP_RES_BAD;
    auto *ctx = new DpContext();
    ctx->isHost = g_cfg.isHost;
    ctx->port = g_cfg.port;
    std::snprintf(ctx->targetHost, sizeof(ctx->targetHost), "%s", g_cfg.host);
    if (g_netSessionLocalPlayerName[0] != '\0') {
        std::snprintf(ctx->localName, sizeof(ctx->localName), "%s", g_netSessionLocalPlayerName);
    }
    *dpOut = ctx;
    g_activeDp = ctx;
    return DP_RES_OK;
}

int dpDestroy(void *dp, int /*flags*/) {
    auto *ctx = static_cast<DpContext *>(dp);
    if (!ctx) return DP_RES_OK;
    closeDpContext(ctx);
    if (g_activeDp == ctx) {
        g_activeDp = nullptr;
    }
    delete ctx;
    return DP_RES_OK;
}

int dpOpen(void *dp, void *sessionDesc, void *callback, void *context) {
    auto *ctx = static_cast<DpContext *>(dp);
    if (!ctx) return DP_RES_BAD;

    closeDpContext(ctx);
    ensureSdlNetInit();
    if (!g_sdlNetInitialized) return DP_RES_BAD;
    ctx->isHost = g_cfg.isHost;
    ctx->port = g_cfg.port;
    ctx->sessionLost = false;
    ctx->lastError.clear();
    std::snprintf(ctx->targetHost, sizeof(ctx->targetHost), "%s", g_cfg.host);
    if (g_netSessionLocalPlayerName[0] != '\0') {
        std::snprintf(ctx->localName, sizeof(ctx->localName), "%s", g_netSessionLocalPlayerName);
    }

    if (sessionDesc) {
        std::memcpy(ctx->sessionDesc, sessionDesc, DP_SESSION_DESC_SIZE);
        ctx->hasSessionDesc = true;
    }

    auto joinCb = reinterpret_cast<JoinCallbackFn>(callback);

    if (ctx->isHost) {
        Socket lfd = g_cfg.loopback ? invalidSocket : ::socket(AF_INET6, SOCK_STREAM, 0);
        if (lfd != invalidSocket) {
            int zero = 0;
            int one = 1;
            setsockopt(lfd, IPPROTO_IPV6, IPV6_V6ONLY, reinterpret_cast<char *>(&zero), sizeof(zero));
            setsockopt(lfd, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<char *>(&one), sizeof(one));
            struct sockaddr_in6 addr6{};
            addr6.sin6_family = AF_INET6;
            addr6.sin6_addr = in6addr_any;
            addr6.sin6_port = htons(ctx->port);
            if (::bind(lfd, reinterpret_cast<struct sockaddr *>(&addr6), sizeof(addr6)) != 0) {
                closeSocket(lfd);
                lfd = invalidSocket;
            }
        }
        if (lfd == invalidSocket) {
            lfd = ::socket(AF_INET, SOCK_STREAM, 0);
            if (lfd != invalidSocket) {
                int one = 1;
                setsockopt(lfd, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<char *>(&one), sizeof(one));
                struct sockaddr_in addr4{};
                addr4.sin_family = AF_INET;
                addr4.sin_addr.s_addr = htonl(g_cfg.loopback ? INADDR_LOOPBACK : INADDR_ANY);
                addr4.sin_port = htons(ctx->port);
                if (::bind(lfd, reinterpret_cast<struct sockaddr *>(&addr4), sizeof(addr4)) != 0) {
                    closeSocket(lfd);
                    lfd = invalidSocket;
                }
            }
        }
        if (lfd == invalidSocket || ::listen(lfd, 16) != 0) {
            if (lfd != invalidSocket) closeSocket(lfd);
            ctx->lastError = std::string("Failed to bind TCP port ") + std::to_string(ctx->port) +
                             ": " + socketErrorText();
            std::fprintf(stderr, "[sdl_net_dp] %s\n", ctx->lastError.c_str());
            return DP_RES_BAD;
        }
        if (ctx->port == 0) {
            sockaddr_in bound{};
            socklen_t length = sizeof(bound);
            if (getsockname(lfd, reinterpret_cast<sockaddr *>(&bound), &length) != 0) {
                closeSocket(lfd);
                return DP_RES_BAD;
            }
            ctx->port = ntohs(bound.sin_port);
        }
        configureTcpSocket(lfd);
        ctx->listenFd = lfd;
        ctx->open = true;
        ctx->connected = true;
        ctx->hostPlayerId = 1;
        ctx->localPlayerId = 1;
        ctx->nextPlayerId = 2;
        uint16_t one = 1;
        std::memcpy(ctx->sessionDesc + 0x0f, reinterpret_cast<char *>(&one), 2);

        std::fprintf(stderr, "[sdl_net_dp] Host listening on TCP port %u (TCP_NODELAY + IO thread)\n",
                     static_cast<unsigned>(ctx->port));
        startIoThread(ctx);
        if (!g_cfg.loopback) upnpStartAsync(ctx->upnp, ctx->port, g_cfg.enableUpnp);

        if (joinCb) {
            unsigned long timeout = 0;
            joinCb(ctx->sessionDesc, &timeout, 0, context);
        }
        return DP_RES_OK;
    }

    // Client mode: resolve and initiate non-blocking TCP connect with TCP_NODELAY
    struct addrinfo hints{};
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_family = AF_UNSPEC;
    struct addrinfo *res = nullptr;
    char portStr[16];
    std::snprintf(portStr, sizeof(portStr), "%u", static_cast<unsigned>(ctx->port));
    int gai = ::getaddrinfo(ctx->targetHost, portStr, &hints, &res);
    if (gai != 0 || !res) {
        ctx->lastError = std::string("Failed to resolve ") + ctx->targetHost + ": " + gai_strerror(gai);
        std::fprintf(stderr, "[sdl_net_dp] %s\n", ctx->lastError.c_str());
        return DP_RES_BAD;
    }

    Socket cfd = invalidSocket;
    bool isConnecting = false;
    for (struct addrinfo *ai = res; ai; ai = ai->ai_next) {
        cfd = ::socket(ai->ai_family, ai->ai_socktype, ai->ai_protocol);
        if (cfd == invalidSocket) continue;
        configureTcpSocket(cfd);
        int rc = ::connect(cfd, ai->ai_addr, ai->ai_addrlen);
        if (rc == 0) {
            isConnecting = false;
            break;
        }
        if (connectPending()) {
            isConnecting = true;
            break;
        }
        closeSocket(cfd);
        cfd = invalidSocket;
    }
    ::freeaddrinfo(res);

    if (cfd == invalidSocket) {
        ctx->lastError = std::string("TCP connect failed: ") + socketErrorText();
        std::fprintf(stderr, "[sdl_net_dp] %s\n", ctx->lastError.c_str());
        return DP_RES_BAD;
    }

    ctx->clientSock = new TcpConn();
    ctx->clientSock->fd = cfd;
    ctx->clientSock->connecting = isConnecting;

    ctx->open = true;
    ctx->connected = false;
    ctx->clientHelloSent = false;
    ctx->connectStartMs = SDL_GetTicks();
    ctx->pendingJoinCb = joinCb;
    ctx->pendingJoinCtx = context;
    ctx->pendingJoinReady = false;
    std::fprintf(stderr, "[sdl_net_dp] Client connecting to %s:%u...\n",
                 ctx->targetHost, static_cast<unsigned>(ctx->port));
    startIoThread(ctx);
    return DP_RES_OK;
}

int dpClose(void *dp) {
    auto *ctx = static_cast<DpContext *>(dp);
    if (!ctx) return DP_RES_OK;
    closeDpContext(ctx);
    return DP_RES_OK;
}

int dpCreatePlayer(void *dp, void *callback, void *context, const char *playerName) {
    auto *ctx = static_cast<DpContext *>(dp);
    if (!ctx) return DP_RES_BAD;

    auto cb = reinterpret_cast<CreatePlayerCallbackFn>(callback);
    uint16_t localId = DP_ID_NONE;
    {
        std::lock_guard<std::mutex> lk(ctx->ioMu);
        if (!ctx->open) return DP_RES_BAD;

        if (playerName && *playerName) {
            std::snprintf(ctx->localName, sizeof(ctx->localName), "%s", playerName);
        }

        if (ctx->isHost) {
            ctx->localPlayerId = ctx->hostPlayerId;
            bool exists = false;
            for (auto &p : ctx->peers) {
                if (p.isLocal) {
                    std::snprintf(p.name, sizeof(p.name), "%s", ctx->localName);
                    exists = true;
                    break;
                }
            }
            if (!exists) {
                PeerConn self;
                self.playerId = ctx->localPlayerId;
                self.isLocal = true;
                self.helloDone = true;
                std::snprintf(self.name, sizeof(self.name), "%s", ctx->localName);
                ctx->peers.push_back(self);
                enqueueAddPlayerSysPacket(ctx, self.playerId, self.name, self.addrBytes);
            }
            updateSessionCurrentPlayers(ctx);
            localId = ctx->localPlayerId;
        } else {
            localId = ctx->localPlayerId;
            if (localId == DP_ID_NONE) {
                return DP_RES_BAD;
            }
        }
    }

    if (cb) {
        cb(localId, 0, nullptr, context);
    }
    return DP_RES_OK;
}

int dpDestroyPlayer(void *dp, uint32_t playerId) {
    auto *ctx = static_cast<DpContext *>(dp);
    if (!ctx) return DP_RES_BAD;
    uint16_t pid = static_cast<uint16_t>(playerId);
    std::lock_guard<std::mutex> lk(ctx->ioMu);
    if (ctx->isHost) {
        for (size_t i = 0; i < ctx->peers.size(); ++i) {
            if (!ctx->peers[i].isLocal && ctx->peers[i].playerId == pid) {
                if (ctx->peers[i].sock) {
                    sendWireMsg(ctx->peers[i].sock, WIRE_MSG_KICK, ctx->hostPlayerId, pid, nullptr, 0);
                }
                hostRemovePeer(ctx, i);
                return DP_RES_OK;
            }
        }
    }
    return DP_RES_OK;
}

int dpSend(void *dp, uint32_t idFrom, uint32_t idTo, uint32_t /*flags*/, void *buffer, uint32_t size) {
    auto *ctx = static_cast<DpContext *>(dp);
    if (!ctx || !buffer) return DP_RES_BAD;
    if (size == 0 || size > DP_MAX_APP_PACKET) return DP_RES_BADSIZE;

    uint16_t from = static_cast<uint16_t>(idFrom);
    uint16_t to = static_cast<uint16_t>(idTo);
    bool needWake = false;
    int rc = DP_RES_OK;

    {
        std::lock_guard<std::mutex> lk(ctx->ioMu);
        if (!ctx->open) return DP_RES_BAD;

        if (ctx->isHost) {
            if (to == 0 || to == DP_ID_BROADCAST) {
                hostBroadcastWire(ctx, WIRE_MSG_APP_PACKET, from, to,
                                  buffer, static_cast<uint16_t>(size), from);
                for (const auto &p : ctx->peers) {
                    if (!p.isLocal && p.sock && !p.sock->txBuf.empty()) {
                        needWake = true;
                        break;
                    }
                }
            } else if (to == ctx->localPlayerId) {
                enqueueLocalPacket(ctx, from, to, buffer, size);
            } else {
                rc = DP_RES_BAD;
                for (size_t i = 0; i < ctx->peers.size(); ++i) {
                    if (!ctx->peers[i].isLocal && ctx->peers[i].helloDone && ctx->peers[i].playerId == to) {
                        if (!sendWireMsg(ctx->peers[i].sock, WIRE_MSG_APP_PACKET, from, to,
                                         buffer, static_cast<uint16_t>(size))) {
                            hostRemovePeer(ctx, i);
                            rc = DP_RES_BAD;
                        } else {
                            if (ctx->peers[i].sock && !ctx->peers[i].sock->txBuf.empty()) {
                                needWake = true;
                            }
                            rc = DP_RES_OK;
                        }
                        break;
                    }
                }
            }
        } else {
            // Client sends to host for delivery / relay
            if (!ctx->clientSock || ctx->sessionLost) {
                rc = DP_RES_BAD;
            } else if (!sendWireMsg(ctx->clientSock, WIRE_MSG_APP_PACKET, from, to,
                                    buffer, static_cast<uint16_t>(size))) {
                clientHandleDisconnect(ctx, "Send failed");
                rc = DP_RES_BAD;
            } else if (!ctx->clientSock->txBuf.empty()) {
                needWake = true;
            }
        }
    }

    if (needWake) wakeIoThread(ctx);
    return rc;
}

int dpReceive(void *dp, void *idFromOut, void *idToOut, uint32_t /*flags*/, void *buffer, uint32_t *sizeInOut) {
    auto *ctx = static_cast<DpContext *>(dp);
    if (!ctx || !buffer || !sizeInOut) return DP_RES_BAD;

    flushPendingJoinCallback(ctx);

    RecvQueueItem item;
    {
        std::lock_guard<std::mutex> lk(ctx->ioMu);
        if (ctx->rxQueue.empty()) {
            if (!ctx->isHost && ctx->sessionLost && !ctx->open) {
                return DP_RES_HOST_NOT_RESPONDING;
            }
            return DP_RES_EMPTY;
        }
        uint32_t cap = *sizeInOut;
        if (ctx->rxQueue.front().data.size() > cap) {
            *sizeInOut = static_cast<uint32_t>(ctx->rxQueue.front().data.size());
            return DP_RES_BADSIZE;
        }
        item = std::move(ctx->rxQueue.front());
        ctx->rxQueue.pop_front();
    }

    std::memcpy(buffer, item.data.data(), item.data.size());
    *sizeInOut = static_cast<uint32_t>(item.data.size());
    if (idFromOut) *static_cast<uint16_t *>(idFromOut) = item.idFrom;
    if (idToOut) *static_cast<uint16_t *>(idToOut) = item.idTo;
    return DP_RES_OK;
}

int dpGetSessionDesc(void *dp, void *descOut, uint32_t *sizeInOut) {
    auto *ctx = static_cast<DpContext *>(dp);
    if (!ctx || !descOut || !sizeInOut) return DP_RES_BAD;
    if (*sizeInOut < DP_SESSION_DESC_SIZE) return DP_RES_BADSIZE;
    std::lock_guard<std::mutex> lk(ctx->ioMu);
    std::memcpy(descOut, ctx->sessionDesc, DP_SESSION_DESC_SIZE);
    *sizeInOut = DP_SESSION_DESC_SIZE;
    return DP_RES_OK;
}

int dpSetSessionDesc(void *dp, void *descIn, uint32_t size) {
    auto *ctx = static_cast<DpContext *>(dp);
    if (!ctx || !descIn || size < DP_SESSION_DESC_SIZE) return DP_RES_BAD;
    std::lock_guard<std::mutex> lk(ctx->ioMu);
    std::memcpy(ctx->sessionDesc, descIn, DP_SESSION_DESC_SIZE);
    ctx->hasSessionDesc = true;
    if (ctx->isHost) {
        hostBroadcastWire(ctx, WIRE_MSG_SESSION_DESC, ctx->hostPlayerId, DP_ID_BROADCAST,
                          ctx->sessionDesc, static_cast<uint16_t>(DP_SESSION_DESC_SIZE));
    }
    return DP_RES_OK;
}

int dpGetPlayerName(void *dp, uint32_t playerId, char *nameBuf, uint32_t bufLen) {
    auto *ctx = static_cast<DpContext *>(dp);
    if (!ctx || !nameBuf || bufLen == 0) return DP_RES_BAD;
    uint16_t pid = static_cast<uint16_t>(playerId);
    std::lock_guard<std::mutex> lk(ctx->ioMu);
    for (const auto &p : ctx->peers) {
        if (p.playerId == pid) {
            std::snprintf(nameBuf, bufLen, "%s", p.name);
            return DP_RES_OK;
        }
    }
    return DP_RES_BAD;
}

int dpGetPlayerCaps(void *dp, uint32_t playerId, void *caps, uint32_t /*flags*/) {
    auto *ctx = static_cast<DpContext *>(dp);
    if (!ctx) return DP_RES_BAD;
    if (caps) {
        std::memset(caps, 0, 40);
        uint32_t rtt = dr_net_get_player_rtt_ms(static_cast<uint16_t>(playerId));
        std::memcpy(static_cast<uint8_t *>(caps) + 16, &rtt, sizeof(rtt));
    }
    return DP_RES_OK;
}

int dpEnumPlayers(void *dp, void * /*sessionDesc*/, void *callback, void *context, uint32_t /*timeout*/) {
    auto *ctx = static_cast<DpContext *>(dp);
    if (!ctx) return DP_RES_BAD;
    auto cb = reinterpret_cast<EnumPlayersCallbackFn>(callback);
    if (cb) {
        struct PlayerSnap {
            uint16_t id;
            char name[32];
            long flags;
        };
        std::vector<PlayerSnap> snaps;
        {
            std::lock_guard<std::mutex> lk(ctx->ioMu);
            for (const auto &p : ctx->peers) {
                if (p.playerId != DP_ID_NONE && (p.isLocal || p.helloDone)) {
                    PlayerSnap s{};
                    s.id = p.playerId;
                    std::snprintf(s.name, sizeof(s.name), "%s", p.name);
                    s.flags = p.isLocal ? 1 : 0;
                    snaps.push_back(s);
                }
            }
        }
        for (auto &s : snaps) {
            cb(s.id, s.name, s.flags, context);
        }
    }
    return DP_RES_OK;
}

int dpEnumSessions(void * /*dp*/, void * /*sessionDesc*/, void * /*callback*/, void * /*context*/, uint32_t /*timeout*/) {
    return DP_RES_OK;
}

int dpEnumPorts(void * /*driver*/, void * /*ports*/, int /*maxPorts*/, int *numPortsOut) {
    if (numPortsOut) *numPortsOut = 0;
    return DP_RES_OK;
}

int dpEnumServersEx(void * /*dp*/, void * /*callback*/, void * /*context*/, void * /*species*/) {
    return DP_RES_OK;
}

int dpResolveHostname(void * /*dp*/, const char *hostname, void *addrOut) {
    ensureSdlNetInit();
    if (!hostname || !addrOut) return DP_RES_BAD;
    NET_Address *addr = NET_ResolveHostname(hostname);
    if (!addr) return DP_RES_BAD;
    if (NET_WaitUntilResolved(addr, 2000) != NET_SUCCESS) {
        NET_UnrefAddress(addr);
        return DP_RES_BAD;
    }
    int nbytes = 0;
    const void *raw = NET_GetAddressBytes(addr, &nbytes);
    std::memset(addrOut, 0, 10);
    if (raw && nbytes > 0) {
        std::memcpy(addrOut, raw, std::min<size_t>(static_cast<size_t>(nbytes), 10));
    }
    NET_UnrefAddress(addr);
    return DP_RES_OK;
}

int dpSetGameServerEx(void * /*dp*/, const char * /*serverName*/, uint32_t /*sessionType*/) {
    return DP_RES_OK;
}

int dpSetActiveThread(void * /*dp*/) {
    return DP_RES_OK;
}

int dpReadyToFreeze(void * /*dp*/) {
    return DP_RES_OK;
}

int dpSetPlayerData(void * /*dp*/, uint32_t /*id*/, int /*key*/, void * /*buf*/, uint32_t /*buflen*/, uint32_t /*flags*/) {
    return DP_RES_OK;
}

int dpSendPlayerData(void * /*dp*/, uint32_t /*id*/, int /*key*/, uint32_t /*dest*/) {
    return DP_RES_OK;
}

int dpGetAppVersion(void * /*dp*/, void * /*appParam*/) {
    return DP_RES_OK;
}

int dpDownloadUpdate(void * /*dp*/, void * /*appParam*/) {
    return DP_RES_OK;
}

}  // extern "C"
