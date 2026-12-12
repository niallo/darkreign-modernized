/*
 * Recovery unit for GOG 2.1.0.46 DKREIGN.EXE RVA 0x18eea0 (size 128 bytes).
 * Queue symbol: provisional_sub_18eea0
 * Source clue: D:\Dev\Projects\DarkReign\ActivLink\Net.c (line 1692 / 0x69c)
 */

#include "retail_strings.h"

struct NetPlayerInfoPayload {
    unsigned int words[4];
};

#pragma pack(push, 1)
struct NetPlayerInfoPacket {
    unsigned short packetId;
    NetPlayerInfoPayload info;
    unsigned char reserved[0x108 - 2 - 16];
};
#pragma pack(pop)

extern "C" {
extern const char *g_reportFile;
extern int g_reportLine;
extern char g_netPortAssertFile[];
extern char g_netSendPlayerInfoFmt[];

NetPlayerInfoPayload *__fastcall NetSlot_GetLocalPlayerInfo(void);
unsigned short __fastcall NetSession_GetHostId(void);
void __cdecl Game_Report(unsigned int flags, const char *format, ...);
void __fastcall Net_SendPacket(unsigned short targetId, const void *packetData, int packetSize);
}

extern "C" void __cdecl Net_SendLocalPlayerInfo(void) {
    NetPlayerInfoPacket packet;
    packet.packetId = 0x5049;

    NetPlayerInfoPayload *localInfo = NetSlot_GetLocalPlayerInfo();
    packet.info = *localInfo;

    g_reportFile = DR_STR(g_netPortAssertFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c");
    g_reportLine = 0x69c;
    Game_Report(
        0x8000,
        DR_STR(g_netSendPlayerInfoFmt, "Sending Player Information to %d [%dbytes]"),
        (unsigned int)NetSession_GetHostId(),
        0x12);

    Net_SendPacket(NetSession_GetHostId(), &packet, 0x12);
}
