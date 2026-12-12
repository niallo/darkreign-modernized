// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// RVA [0x18fff0, 0x190090), size 160 bytes.
// Source path evidence: "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_slot.c" (RVA 0x2109f8),
// assert line 123 ("slot < NET_MAX_PLAYERS", RVA 0x210a28), report line 126
// ("Attempt to set already taken slot", RVA 0x210a40).
// Queue symbol: @NetSlot_Claim@4.
// Observed callers: 0x190acd, 0x191032, 0x191341, 0x191a4d (1 fastcall arg in ECX = slot).

#include "game_report.h"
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

extern const char g_netSlotSourceFile[];          // RVA 0x2109f8 ("D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_slot.c")
extern const char g_netSlotRangeCondition[];      // RVA 0x210a28 ("slot < NET_MAX_PLAYERS")
extern const char g_netSlotAlreadyTakenMessage[]; // RVA 0x210a40 ("Attempt to set already taken slot")

extern NetSlotInfo g_netSlotDefault;              // RVA 0x2109e8 (16-byte default NetSlotInfo template)
extern NetSlotInfo g_netSlots[8];                 // RVA 0x313e18 (8x16-byte NetSlotInfo table)

void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740
int __fastcall NetSlot_IsPlayer(int slot);                                      // RVA 0x18ff00

int __fastcall NetSlot_Claim(int slot) {
    if (!(slot < 8)) {
        DR_ASSERT_FILE_AT(
            123,
            g_netSlotSourceFile,
            "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_slot.c",
            g_netSlotRangeCondition,
            "slot < NET_MAX_PLAYERS");
    }

    if (NetSlot_IsPlayer(slot)) {
        g_reportFile = DR_STR(g_netSlotSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_slot.c");
        g_reportLine = 126;
        Game_Report(2, DR_STR(g_netSlotAlreadyTakenMessage, "Attempt to set already taken slot"));
        return 0;
    }

    g_netSlots[slot] = g_netSlotDefault;
    g_netSlots[slot].state = 1;
    return 1;
}

} // extern "C"
