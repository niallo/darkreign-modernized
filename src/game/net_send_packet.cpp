// LP64 override for src/net_send_packet.cpp (RVA [0x18f170, 0x18f305)).
// Fixes queued packet copy to copy `size` bytes (not sizeof(node->data)) so ASan
// never reads past caller stack buffers, and bounds-checks against 239/255 bytes.

#include <string.h>
#include "game_report.h"
#include "retail_strings.h"

struct NetQueuedPacket {
    NetQueuedPacket *next;
    unsigned short destId;
    unsigned int size;
    unsigned char data[262];
};

extern "C" {
extern const char g_netPortAssertFile[];
extern void *net_context_20f4f0;
extern unsigned char g_netSendStagingBuffer[255];
NetQueuedPacket *g_netOutgoingQueueHead = {};
NetQueuedPacket *g_netOutgoingQueueTail = {};

extern const char g_netSendInvalidIdMsg[];
extern const char g_netSendBadResultMsg[];
extern const char g_netSendBadSizeFormat[];
extern const char g_netSendQueueFullMsg[];
extern const char g_netSendOpName[];

void *__fastcall Game_Allocate(unsigned int size);
unsigned short __fastcall Net_GetLocalPlayerId(void);
int __fastcall Net_CheckResult(int result, const char *operation, const char *file, int line);
int __cdecl dpSend(void *dp, unsigned short idFrom, unsigned short idTo, int flags, void *buffer, unsigned int size);

int __fastcall Net_SendPacket(unsigned short destId, const void *packet, unsigned int size) {
    int result;

    if (destId == 0xFA01) {
        g_reportFile = g_netPortAssertFile;
        g_reportLine = 1874;
        Game_Report(2, DR_STR(g_netSendInvalidIdMsg, "Attempt to send to invalid ID"));
        return 0;
    }

    if (size > sizeof(g_netSendStagingBuffer)) {
        g_reportFile = g_netPortAssertFile;
        g_reportLine = 1896;
        Game_Report(1, DR_STR(g_netSendBadSizeFormat, "dpSend returned dp_RES_BADSIZE : size %d : maxsize %d"), size, 239);
        return 0;
    }

    memset(g_netSendStagingBuffer, 0, sizeof(g_netSendStagingBuffer));
    if (size > 0 && packet) {
        memcpy(g_netSendStagingBuffer, packet, size);
    }

    result = dpSend(net_context_20f4f0, Net_GetLocalPlayerId(), destId, 1, g_netSendStagingBuffer, size);
    if (result == 5) {
        g_reportFile = g_netPortAssertFile;
        g_reportLine = 1890;
        Game_Report(2, DR_STR(g_netSendBadResultMsg, "dpSend return dp_RES_BAD"));
        return 0;
    }

    if (result == 4) {
        g_reportFile = g_netPortAssertFile;
        g_reportLine = 1896;
        Game_Report(1, DR_STR(g_netSendBadSizeFormat, "dpSend returned dp_RES_BADSIZE : size %d : maxsize %d"), size, 239);
    }

    if (result == 3) {
        NetQueuedPacket *node;

        g_reportFile = g_netPortAssertFile;
        g_reportLine = 1904;
        Game_Report(2, DR_STR(g_netSendQueueFullMsg, "Outgoing packet buffer is full : queuing packet"));

        node = (NetQueuedPacket *)Game_Allocate(sizeof(NetQueuedPacket));
        node->destId = destId;
        node->size = size;
        memset(node->data, 0, sizeof(node->data));
        if (size > 0 && packet) {
            unsigned int copyLen = size <= sizeof(node->data) ? size : static_cast<unsigned int>(sizeof(node->data));
            memcpy(node->data, packet, copyLen);
        }
        node->next = 0;

        if (g_netOutgoingQueueTail != 0) {
            g_netOutgoingQueueTail->next = node;
        }
        g_netOutgoingQueueTail = node;
        if (g_netOutgoingQueueHead == 0) {
            g_netOutgoingQueueHead = node;
        }
        return 1;
    }

    if (Net_CheckResult(result, DR_STR(g_netSendOpName, "dpSend"), g_netPortAssertFile, 1928)) {
        return 1;
    }
    return 0;
}
}
