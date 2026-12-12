// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x190360, 0x190391) (49 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Source path evidence: "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_slot.c" (RVA 0x2109f8),
// assert line 331 ("NET_SESSION_console_ishost()", RVA 0x210a9c).
// Queue symbol: @NetSlot_SetPlayerId@8.
// Compiler profile: vc42-squad.

#include "retail_strings.h"

struct NetSlotInfo {
    unsigned short playerId;         // +0x00
    unsigned char state : 3;         // +0x02 bits 0..2
    unsigned char flags : 5;         // +0x02 bits 3..7
    unsigned char colorBits;         // +0x03
    unsigned char startLocationBits; // +0x04
    unsigned char relations[8];      // +0x05..+0x0c
    unsigned char teamAndLowBits;    // +0x0d
    unsigned char groupBits;         // +0x0e
    unsigned char reserved;          // +0x0f
};

extern "C" {

extern const char g_netSlotSourceFile[];             // RVA 0x2109f8
extern const char g_netSessionConsoleIsHostAssert[]; // RVA 0x210a9c
extern NetSlotInfo g_netSlots[8];                    // RVA 0x313e18

void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740
int __fastcall NetSession_ConsoleIsHost(void);                                  // RVA 0x191d00

void __fastcall NetSlot_SetPlayerId(int slot, unsigned short playerId) {
    if (!NetSession_ConsoleIsHost()) {
        DR_ASSERT_FILE_AT(
            331,
            g_netSlotSourceFile,
            "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_slot.c",
            g_netSessionConsoleIsHostAssert,
            "NET_SESSION_console_ishost()");
    }

    g_netSlots[slot].playerId = playerId;
}

} // extern "C"
