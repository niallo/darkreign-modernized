// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x18ef20, 0x18efb8) (152 bytes).
// Queue symbol: @Net_BroadcastSlots@0 (ActivLink/Net.c).
// Packs the current 28-byte session settings and all 8 16-byte player slot
// records into an 'IS' (0x5349, 158-byte) session-update packet, logs the
// size via Game_Report, and broadcasts it with Net_BroadcastPacket.

#include "game_report.h"
#include "retail_strings.h"

#pragma pack(push, 1)
struct NetSessionSettings {
    unsigned int words[7];
};

struct NetSlotInfo {
    unsigned int words[4];
};

struct NetSessionUpdatePacket {
    unsigned short tag;
    NetSessionSettings settings;
    NetSlotInfo slots[8];
};

union NetPacketBuffer {
    NetSessionUpdatePacket sessionUpdate;
    unsigned char raw[262];
};
#pragma pack(pop)

extern "C" {
// Bound symbols in config/bindings.json:
extern const char g_netPortAssertFile[];                                 // 0x20fc48 ("D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c")
const NetSlotInfo *__fastcall NetSlot_GetSlotInfo(int slot);             // 0x190260 (@NetSlot_GetSlotInfo@4)
void __fastcall Net_BroadcastPacket(const void *data, unsigned int size); // 0x18f310 (@Net_BroadcastPacket@8)

// Unbound symbols (proposed in handoff result.json):
extern const char g_netBroadcastSlotsReportFormat[];                     // 0x2106b8 ("Sending Session Update [%dbytes]")
const NetSessionSettings *__fastcall NetSession_GetSettings(void);       // 0x192240 (@NetSession_GetSettings@0)

void __fastcall Net_BroadcastSlots(void) {
    NetPacketBuffer packet;
    NetSlotInfo *dst;
    int i;

    packet.sessionUpdate.tag = 0x5349;
    packet.sessionUpdate.settings = *NetSession_GetSettings();

    i = 0;
    dst = packet.sessionUpdate.slots;
    for (; dst < &packet.sessionUpdate.slots[8]; dst++, i++) {
        *dst = *NetSlot_GetSlotInfo(i);
    }

    g_reportFile = g_netPortAssertFile;
    g_reportLine = 1721;
    Game_Report(0x8000,
                DR_STR(g_netBroadcastSlotsReportFormat, "Sending Session Update [%dbytes]"),
                sizeof(NetSessionUpdatePacket));

    Net_BroadcastPacket(&packet, sizeof(NetSessionUpdatePacket));
}
}
