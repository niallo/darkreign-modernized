// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x18caa0, 0x18d188) (1768 bytes).
// Provisional symbol: @provisional_sub_18caa0@0 (ActivLink/Net.c, NET_poll).
// Semantic symbol: @Net_Pump@0 (already bound in config/bindings.json).
// Polls ActivNet dpReceive in a loop, dispatches incoming network packets,
// handles host-timeout and session-lost callbacks, and drains the queued
// outgoing packet list once the receive queue is empty.

#include "game_report.h"
#include "retail_strings.h"

struct NetQueuedPacket {
    NetQueuedPacket *next;
    unsigned short destId;
    unsigned int size;
    unsigned char data[262];
};

#pragma pack(push, 1)
struct NetPollPacket {
    unsigned short type;
    union {
        int transferResponse;
        unsigned char raw[254];
    } payload;
};
#pragma pack(pop)

extern "C" {
extern void *net_context_20f4f0;
extern int g_netActive;
extern NetQueuedPacket *g_netOutgoingQueueHead;
extern NetQueuedPacket *g_netOutgoingQueueTail;
extern void (__fastcall *g_netHostNotRespondingCallback)(void);
extern void (__fastcall *g_netSessionLostCallback)(void);

extern const char g_netPortAssertFile[];
extern const char g_netSendOpName[];
extern const char g_netSendBadResultMsg[];

extern const char g_netPollNotInitMsg[];
extern const char g_netPollInvalidDpMsg[];
extern const char g_netReceiveOpName[];
extern const char g_netPollUnknownPacketFmt[];
extern const char g_netPollNewPlayerDataMsg[];
extern const char g_netPollSessionLostMsg[];
extern const char g_netPollCrcRespMsg[];
extern const char g_netPollCdRespMsg[];
extern const char g_netPollInfoRespMsg[];
extern const char g_netPollLaunchMsg[];
extern const char g_netPollRecvMessageMsg[];
extern const char g_netPollPingPongFmt[];
extern const char g_netPollPlayerInfoMsg[];
extern const char g_netPollCrcReqMsg[];
extern const char g_netPollCdReqMsg[];
extern const char g_netPollInfoReqMsg[];
extern const char g_netPollFileTransRespMsg[];
extern const char g_netPollSessionInfoMsg[];
extern const char g_netPollFileTransStatusMsg[];
extern const char g_netPollHostNotRespMsg[];
extern const char g_netPollRemoveQueuedMsg[];
extern const char g_netPollStillFullMsg[];

void __fastcall Game_FreeSlot(void *slotPtr);
unsigned short __fastcall Net_GetLocalPlayerId(void);
int __fastcall Net_CheckResult(int result, const char *operation, const char *file, int line);
int __cdecl dpSend(void *dp, unsigned short idFrom, unsigned short idTo, int flags, void *buffer, unsigned int size);
int __cdecl dpReceive(void *dp, unsigned short *idFrom, unsigned short *idTo, int flags, void *buffer, unsigned int *size);

void __fastcall NetSession_AddPlayer(const void *payload);
void __fastcall NetSession_RemovePlayer(const void *payload);
void __fastcall NetTrans_HandlePlayerData(unsigned short playerId, const void *payload);
void __fastcall Net_HandleChatMessage(unsigned short playerId, const void *payload);
void __fastcall NetGame_HandleRoundPacket(unsigned short playerId, const void *payload);
void __fastcall Net_HandleSessionInfo(unsigned short playerId, const void *payload);
void __fastcall Net_HandlePlayerInfo(unsigned short playerId, const void *payload);
void __fastcall NetGame_HandleLaunch(unsigned short playerId, const void *payload);
void __fastcall NetSession_RequestCrcCheck(void);
void __fastcall Net_HandleCrcResponse(unsigned short playerId, const void *payload);
void __fastcall Net_HandleFileTransferStatus(unsigned short playerId, const void *payload);
void __fastcall NetTrans_HandleTransferResponse(unsigned short playerId, int responseCode);
void __fastcall NetSlot_SendCdStatus(unsigned short playerId);
void __fastcall Net_HandleCdResponse(unsigned short playerId, const void *payload);
void __fastcall Net_SendInfoResponse(unsigned short playerId);
void __fastcall Net_HandleInfoResponse(unsigned short playerId, const void *payload);

void __fastcall Net_Pump(void) {
    unsigned short idTo;
    unsigned short idFrom;
    NetQueuedPacket *node;
    unsigned int size;
    NetPollPacket packet;

    if (!g_netActive) {
        g_reportFile = g_netPortAssertFile;
        g_reportLine = 530;
        Game_Report(2, DR_STR(g_netPollNotInitMsg, "Call to NET_poll when network is not initialized"));
        return;
    }

    if (!net_context_20f4f0) {
        g_reportFile = g_netPortAssertFile;
        g_reportLine = 537;
        Game_Report(1, DR_STR(g_netPollInvalidDpMsg, "Call to NET_poll when dp is invalid"));
        return;
    }

    while (g_netActive) {
        int result;
        int retries = 0;

        do {
            size = 255;
            result = dpReceive(net_context_20f4f0, &idFrom, &idTo, 0, &packet, &size);
        } while (result == 2 && ++retries < 7);

        if (result == 2) {
            while (g_netOutgoingQueueHead) {
                g_reportFile = g_netPortAssertFile;
                g_reportLine = 565;
                Game_Report(0x8000, DR_STR(g_netPollRemoveQueuedMsg, "Removing queued packet..."));

                node = g_netOutgoingQueueHead;
                result = dpSend(net_context_20f4f0, Net_GetLocalPlayerId(), node->destId, 1, node->data, node->size);
                if (result == 3) {
                    g_reportFile = g_netPortAssertFile;
                    g_reportLine = 576;
                    Game_Report(2, DR_STR(g_netPollStillFullMsg, "Still FULL!"));
                    return;
                }
                if (result == 5) {
                    g_reportFile = g_netPortAssertFile;
                    g_reportLine = 583;
                    Game_Report(2, DR_STR(g_netSendBadResultMsg, "dpSend return dp_RES_BAD"));
                    return;
                }
                if (!Net_CheckResult(result, DR_STR(g_netSendOpName, "dpSend"), g_netPortAssertFile, 588)) {
                    return;
                }

                g_netOutgoingQueueHead = node->next;
                Game_FreeSlot(&node);
                if (!g_netOutgoingQueueHead) {
                    g_netOutgoingQueueTail = 0;
                }
            }
            return;
        }

        if (result == 16) {
            g_reportFile = g_netPortAssertFile;
            g_reportLine = 611;
            Game_Report(2, DR_STR(g_netPollHostNotRespMsg, "Host is no longer responding"));
            if (g_netHostNotRespondingCallback) {
                g_netHostNotRespondingCallback();
            }
            return;
        }

        if (!Net_CheckResult(result, DR_STR(g_netReceiveOpName, "dpReceive"), g_netPortAssertFile, 620)) {
            return;
        }

        switch (packet.type) {
            case 0x3164:
                NetSession_AddPlayer(&packet.payload);
                break;

            case 0x3264:
                NetSession_RemovePlayer(&packet.payload);
                break;

            case 0x3764:
                break;

            case 0x3864:
                g_reportFile = g_netPortAssertFile;
                g_reportLine = 657;
                Game_Report(0x8000, DR_STR(g_netPollNewPlayerDataMsg, "New player data"));
                NetTrans_HandlePlayerData(idFrom, &packet.payload);
                break;

            case 0x3964:
                g_reportFile = g_netPortAssertFile;
                g_reportLine = 662;
                Game_Report(0x8000, DR_STR(g_netPollSessionLostMsg, "Session Lost!"));
                if (g_netSessionLostCallback) {
                    g_netSessionLostCallback();
                }
                break;

            case 0x4843:
                g_reportFile = g_netPortAssertFile;
                g_reportLine = 674;
                Game_Report(0x8000, DR_STR(g_netPollRecvMessageMsg, "Received Message"));
                Net_HandleChatMessage(idFrom, &packet.payload);
                break;

            case 0x4f52:
                NetGame_HandleRoundPacket(idFrom, &packet.payload);
                break;

            case 0x5349:
                g_reportFile = g_netPortAssertFile;
                g_reportLine = 684;
                Game_Report(0x8000, DR_STR(g_netPollSessionInfoMsg, "Session Information"));
                Net_HandleSessionInfo(idFrom, &packet.payload);
                break;

            case 0x5049:
                g_reportFile = g_netPortAssertFile;
                g_reportLine = 689;
                Game_Report(0x8000, DR_STR(g_netPollPlayerInfoMsg, "Player Information"));
                Net_HandlePlayerInfo(idFrom, &packet.payload);
                break;

            case 0x4950:
                g_reportFile = g_netPortAssertFile;
                g_reportLine = 694;
                Game_Report(0x8000, DR_STR(g_netPollPingPongFmt, "[%d] PING PONG !!"), idFrom);
                break;

            case 0x414c:
                g_reportFile = g_netPortAssertFile;
                g_reportLine = 698;
                Game_Report(0x8000, DR_STR(g_netPollLaunchMsg, "Launch!!"));
                NetGame_HandleLaunch(idFrom, &packet.payload);
                break;

            case 0x5143:
                g_reportFile = g_netPortAssertFile;
                g_reportLine = 703;
                Game_Report(0x8000, DR_STR(g_netPollCrcReqMsg, "Check CRC Req"));
                NetSession_RequestCrcCheck();
                break;

            case 0x4143:
                g_reportFile = g_netPortAssertFile;
                g_reportLine = 708;
                Game_Report(0x8000, DR_STR(g_netPollCrcRespMsg, "Check CRC Resp"));
                Net_HandleCrcResponse(idFrom, &packet.payload);
                break;

            case 0x5354:
                g_reportFile = g_netPortAssertFile;
                g_reportLine = 713;
                Game_Report(0x8000, DR_STR(g_netPollFileTransStatusMsg, "File Transfer Status"));
                Net_HandleFileTransferStatus(idFrom, &packet.payload);
                break;

            case 0x5254:
                g_reportFile = g_netPortAssertFile;
                g_reportLine = 718;
                Game_Report(0x8000, DR_STR(g_netPollFileTransRespMsg, "File Transfer Response"));
                NetTrans_HandleTransferResponse(idFrom, packet.payload.transferResponse);
                break;

            case 0x5144:
                g_reportFile = g_netPortAssertFile;
                g_reportLine = 723;
                Game_Report(0x8000, DR_STR(g_netPollCdReqMsg, "Compact Disc Req"));
                NetSlot_SendCdStatus(idFrom);
                break;

            case 0x4144:
                g_reportFile = g_netPortAssertFile;
                g_reportLine = 728;
                Game_Report(0x8000, DR_STR(g_netPollCdRespMsg, "Compact Disc Resp"));
                Net_HandleCdResponse(idFrom, &packet.payload);
                break;

            case 0x5149:
                g_reportFile = g_netPortAssertFile;
                g_reportLine = 733;
                Game_Report(0x8000, DR_STR(g_netPollInfoReqMsg, "Information Request"));
                Net_SendInfoResponse(idFrom);
                break;

            case 0x4149:
                g_reportFile = g_netPortAssertFile;
                g_reportLine = 738;
                Game_Report(0x8000, DR_STR(g_netPollInfoRespMsg, "Information Response"));
                Net_HandleInfoResponse(idFrom, &packet.payload);
                break;

            default:
                g_reportFile = g_netPortAssertFile;
                g_reportLine = 743;
                Game_Report(
                    2,
                    DR_STR(g_netPollUnknownPacketFmt, "Received unknown packet : Type %d [%c%c] Size [%dbytes]"),
                    packet.type,
                    packet.type & 0x0f,
                    (unsigned short)(packet.type & 0x0f00) >> 8,
                    size);
                break;
        }
    }
}
}
