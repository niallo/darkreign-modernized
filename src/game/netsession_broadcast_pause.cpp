// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x18d5a0, 0x18d668) (200 bytes).
// Queue symbol: @NetSession_BroadcastPause@4 (ActivLink/Net.c).
// Logs "Sending %s" ("PAUSE" or "UNPAUSE"), builds a packed 'CH' message packet
// (2-byte tag + 4-byte messageType (0x20 for PAUSE, 0x40 for UNPAUSE) + up to
// 256-byte text), and forwards it to Net_BroadcastPacket when packetSize <= 244.

#include <string.h>
#include "game_report.h"
#include "retail_strings.h"

#pragma pack(push, 1)
struct NetChatPacket {
    unsigned short tag;
    int messageType;
    char text[256];
};
#pragma pack(pop)

extern "C" {
extern const char g_netPortAssertFile[];
extern const char g_netPauseLabel[];
extern const char g_netUnpauseLabel[];
extern const char g_netSendingLabelFormat[];
extern const char g_netPacketTooLongMsg[];

int __fastcall Net_BroadcastPacket(const void *packet, unsigned int size);

int __fastcall NetSession_BroadcastPause(int pause) {
    NetChatPacket packet;
    const char *label;
    unsigned int packetSize;
    int result;

    g_reportFile = g_netPortAssertFile;
    g_reportLine = 1004;
    label = pause ? DR_STR(g_netPauseLabel, "PAUSE") : DR_STR(g_netUnpauseLabel, "UNPAUSE");
    Game_Report(0x8000, DR_STR(g_netSendingLabelFormat, "Sending %s"), label);

    packet.tag = 0x4843; // 'CH'
    packet.messageType = pause ? 0x20 : 0x40;
    strncpy(packet.text, label, sizeof(packet.text));

    packetSize = strlen(packet.text) + 7;
    if (packetSize > 244) {
        g_reportFile = g_netPortAssertFile;
        g_reportLine = 1017;
        Game_Report(1, DR_STR(g_netPacketTooLongMsg, "Packet too long to be sent"));
        result = 8;
    } else {
        result = Net_BroadcastPacket(&packet, packetSize);
    }

    return result == 0;
}
}
