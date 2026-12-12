// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// RVA [0x18ff00, 0x18ff3b), size 59 bytes.
// Source path evidence: "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_slot.c" (RVA 0x2109f8),
// assert line 91 ("slot < NET_MAX_PLAYERS", RVA 0x210a28).
// Queue symbol: @NetSlot_IsPlayer@4 (legacy alias: @provisional_netSlotIsPlayer@4).
// Observed callers: 66 call sites including NetSlot_Claim (0x190010), Orders_HandleTeamLeave (0xd00be).

#include "retail_strings.h"

struct NetSlotInfo {
    unsigned short playerId;         // +0x00
    unsigned char state : 3;         // +0x02 bits 0..2 (1 = claimed/player)
    unsigned char flags : 5;         // +0x02 bits 3..7
    unsigned char colorBits;         // +0x03
    unsigned char startLocationBits; // +0x04
    unsigned char relations[8];      // +0x05..+0x0c
    unsigned char teamAndLowBits;    // +0x0d
    unsigned char groupBits;         // +0x0e
    unsigned char reserved;          // +0x0f
};

extern "C" {

extern const char g_netSlotSourceFile[];     // RVA 0x2109f8 ("D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_slot.c")
extern const char g_netSlotRangeCondition[]; // RVA 0x210a28 ("slot < NET_MAX_PLAYERS")
extern NetSlotInfo g_netSlots[8];            // RVA 0x313e18 (8x16-byte NetSlotInfo table)

void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740

int __fastcall NetSlot_IsPlayer(int slot) {
    if (!(slot < 8)) {
        DR_ASSERT_FILE_AT(
            91,
            g_netSlotSourceFile,
            "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_slot.c",
            g_netSlotRangeCondition,
            "slot < NET_MAX_PLAYERS");
    }

    if (slot == -1) {
        return 0;
    }

    return g_netSlots[slot].state == 1;
}

} // extern "C"
