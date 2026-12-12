// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x18d4c0, 0x18d583) (195 bytes).
// Queue symbol: @Net_SendMessage@12 (ActivLink/Net.c).
// Logs "Sending Message to ID %d", builds a packed 'CH' message packet
// (2-byte tag + 4-byte messageType + up to 256-byte message text), and
// forwards it to Net_SendPacket when the packet length is <= 244 bytes.
//
// Compiler/UB note (VC 4.2, vc42-omit-frame-pointer):
// In retail Net.c, `result` is assigned 8 on the packet-too-long path but is
// left uninitialized on the Net_SendPacket path before `return result == 0;`,
// causing VC 4.2 to allocate a 4-byte stack slot at [esp+0x8] and reload it
// after the call. We preserve this exact source structure so the emitted code
// and stack frame match retail under vc42-omit-frame-pointer.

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
extern const char g_netSendMessageFormat[];
extern const char g_netPacketTooLongMsg[];

int __fastcall Net_SendPacket(unsigned short destId, const void *packet, unsigned int size);

int __fastcall Net_SendMessage(unsigned short destId, int messageType, const char *message) {
    NetChatPacket packet;
    unsigned int packetSize;
    int result;

    g_reportFile = g_netPortAssertFile;
    g_reportLine = 962;
    Game_Report(0x8000, DR_STR(g_netSendMessageFormat, "Sending Message to ID %d"), destId);

    packet.tag = 0x4843; // 'CH'
    packet.messageType = messageType;
    strncpy(packet.text, message, sizeof(packet.text));

    packetSize = strlen(message) + 7;
    if (packetSize > 244) {
        g_reportFile = g_netPortAssertFile;
        g_reportLine = 975;
        Game_Report(1, DR_STR(g_netPacketTooLongMsg, "Packet too long to be sent"));
        result = 8;
    } else {
        Net_SendPacket(destId, &packet, packetSize);
    }

    return result == 0;
}
}
