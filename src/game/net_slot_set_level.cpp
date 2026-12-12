// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// RVA [0x190090, 0x1901bc), size 300 bytes.
// Source path evidence: "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_slot.c" (RVA 0x2109f8),
// assert line 143 ("slot < NET_MAX_PLAYERS", RVA 0x210a28),
// assert line 144 ("level < 3", RVA 0x210a88),
// report line 148 ("Attempt to set already taken slot", RVA 0x210a40),
// report line 169 ("Invalid computer level specified", RVA 0x210a64).
// Queue symbol: provisional_sub_190090 -> @NetSlot_SetLevel@8.

#include "game_report.h"
#include "retail_strings.h"

struct NetSlotInfo {
    unsigned short playerId;         // +0x00
    unsigned char state : 3;         // +0x02 bits 0..2 (1 = human, 2/3/4 = AI levels 0/1/2)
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
extern const char g_netSlotLevelCondition[];      // RVA 0x210a88 ("level < 3")
extern const char g_netSlotAlreadyTakenMessage[]; // RVA 0x210a40 ("Attempt to set already taken slot")
extern const char g_netSlotInvalidLevelMessage[]; // RVA 0x210a64 ("Invalid computer level specified")

extern NetSlotInfo g_netSlotDefault;              // RVA 0x2109e8 (16-byte default NetSlotInfo template)
extern NetSlotInfo g_netSlots[8];                 // RVA 0x313e18 (8x16-byte NetSlotInfo table)

void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740
int __fastcall NetSlot_IsPlayer(int slot);                                      // RVA 0x18ff00

int __fastcall NetSlot_SetLevel(int slot, int level) {
    if (!(slot < 8)) {
        DR_ASSERT_FILE_AT(
            143,
            g_netSlotSourceFile,
            "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_slot.c",
            g_netSlotRangeCondition,
            "slot < NET_MAX_PLAYERS");
    }

    if (!(level < 3)) {
        DR_ASSERT_FILE_AT(
            144,
            g_netSlotSourceFile,
            "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_slot.c",
            g_netSlotLevelCondition,
            "level < 3");
    }

    if (NetSlot_IsPlayer(slot)) {
        g_reportFile = DR_STR(g_netSlotSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_slot.c");
        g_reportLine = 148;
        Game_Report(2, DR_STR(g_netSlotAlreadyTakenMessage, "Attempt to set already taken slot"));
        return 0;
    }

    g_netSlots[slot] = g_netSlotDefault;

    switch (level) {
        case 0:
            g_netSlots[slot].state = 2;
            break;
        case 1:
            g_netSlots[slot].state = 3;
            break;
        case 2:
            g_netSlots[slot].state = 4;
            break;
        default:
            g_reportFile = DR_STR(g_netSlotSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_slot.c");
            g_reportLine = 169;
            Game_Report(1, DR_STR(g_netSlotInvalidLevelMessage, "Invalid computer level specified"));
            break;
    }

    return 1;
}

} // extern "C"
