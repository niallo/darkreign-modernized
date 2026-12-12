// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA [0x18ff90, 0x18ffe2) (82 bytes).
// Queue symbol: @NetSlot_Reset@4
// Source provenance: D:\Dev\Projects\DarkReign\ActivLink\Net_slot.c (line 112 assertion).
//
// Validates slot < NET_MAX_PLAYERS (8) and resets g_netSlots[slot] to the
// default 16-byte NetSlotInfo template g_netSlotDefault, returning 1.

#include "retail_strings.h"

enum {
    NET_MAX_PLAYERS = 8
};

struct NetSlotInfo {
    unsigned short playerId;         // +0x00
    unsigned char stateFlags;        // +0x02
    unsigned char colorBits;         // +0x03
    unsigned char startLocationBits; // +0x04
    unsigned char relations[8];      // +0x05
    unsigned char teamAndLowBits;    // +0x0d
    unsigned char groupBits;         // +0x0e
    unsigned char reserved;          // +0x0f
};

extern "C" {
extern const char g_netSlotSourceFile[];     // RVA 0x2109f8
extern const char g_netSlotRangeCondition[]; // RVA 0x210a28
extern NetSlotInfo g_netSlotDefault;         // RVA 0x2109e8
extern NetSlotInfo g_netSlots[NET_MAX_PLAYERS]; // RVA 0x313e18

void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740

int __fastcall NetSlot_Reset(int slot) {
    if (slot >= NET_MAX_PLAYERS) {
        DR_ASSERT_FILE_AT(112,
                          g_netSlotSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_slot.c",
                          g_netSlotRangeCondition, "slot < NET_MAX_PLAYERS");
    }

    g_netSlots[slot] = g_netSlotDefault;
    return 1;
}
}
