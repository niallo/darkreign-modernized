#pragma once

#include <system_error>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <winsock2.h>
#include <ws2tcpip.h>
using Socket = SOCKET;
constexpr Socket invalidSocket = INVALID_SOCKET;
inline void closeSocket(Socket fd) { closesocket(fd); }
inline bool setNonblocking(Socket fd) {
    u_long enabled = 1;
    return ioctlsocket(fd, FIONBIO, &enabled) == 0;
}
inline bool wouldBlock() { return WSAGetLastError() == WSAEWOULDBLOCK; }
inline bool interrupted() { return WSAGetLastError() == WSAEINTR; }
inline bool connectPending() { return wouldBlock() || WSAGetLastError() == WSAEINPROGRESS; }
inline int pollSockets(pollfd *fds, size_t count, int ms) {
    return WSAPoll(fds, static_cast<ULONG>(count), ms);
}
inline std::string socketErrorText() { return std::system_category().message(WSAGetLastError()); }
#else
#include <arpa/inet.h>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <poll.h>
#include <sys/socket.h>
#include <unistd.h>
using Socket = int;
constexpr Socket invalidSocket = -1;
inline void closeSocket(Socket fd) { close(fd); }
inline bool setNonblocking(Socket fd) {
    int flags = fcntl(fd, F_GETFL, 0);
    return flags >= 0 && fcntl(fd, F_SETFL, flags | O_NONBLOCK) == 0;
}
inline bool wouldBlock() { return errno == EAGAIN || errno == EWOULDBLOCK; }
inline bool interrupted() { return errno == EINTR; }
inline bool connectPending() { return errno == EINPROGRESS; }
inline int pollSockets(pollfd *fds, size_t count, int ms) { return poll(fds, count, ms); }
inline std::string socketErrorText() { return std::system_category().message(errno); }
#endif

#ifdef MSG_NOSIGNAL
constexpr int sendFlags = MSG_NOSIGNAL;
#else
constexpr int sendFlags = 0;
#endif

// A loopback datagram wakes both poll and WSAPoll. If unavailable, the
// network worker still wakes on its normal bounded poll timeout.
inline void openWakeSockets(Socket (&pair)[2]) {
    sockaddr_in endpoint{};
    endpoint.sin_family = AF_INET;
    endpoint.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    auto *addr = reinterpret_cast<sockaddr *>(&endpoint);
    socklen_t size = sizeof(endpoint);
    Socket reader = socket(AF_INET, SOCK_DGRAM, 0);
    if (reader == invalidSocket) return;
    Socket writer = socket(AF_INET, SOCK_DGRAM, 0);
    if (writer != invalidSocket && setNonblocking(reader) && setNonblocking(writer) &&
        bind(reader, addr, size) == 0 && getsockname(reader, addr, &size) == 0 &&
        connect(writer, addr, size) == 0) {
        pair[0] = reader;
        pair[1] = writer;
    } else {
        closeSocket(reader);
        if (writer != invalidSocket) closeSocket(writer);
    }
}
