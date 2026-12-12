// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// RVA [0x190430, 0x190471), size 65 bytes.
// Source path evidence: "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_slot.c" (RVA 0x2109f8),
// assert line 364 ("NET_SESSION_console_ishost()", RVA 0x210a9c).
// Queue symbol: @NetSlot_SetExpansionState@8.

#include "retail_strings.h"

struct NetSlotInfo {
    unsigned short playerId;         // +0x00
    unsigned char state : 3;         // +0x02 bits 0..2
    unsigned char flagBit3 : 1;      // +0x02 bit 3
    unsigned char expansionState : 2;// +0x02 bits 4..5
    unsigned char flagBit6 : 1;      // +0x02 bit 6
    unsigned char flagBit7 : 1;      // +0x02 bit 7
    unsigned char color : 4;         // +0x03 bits 0..3
    unsigned char colorPad : 4;      // +0x03 bits 4..7
    unsigned char startLocation : 6; // +0x04 bits 0..5
    unsigned char startLocPad : 2;   // +0x04 bits 6..7
    unsigned char relations[8];      // +0x05..+0x0c
    unsigned char lowAssignment : 4; // +0x0d bits 0..3
    unsigned char highAssignment : 4;// +0x0d bits 4..7
    unsigned char group : 5;         // +0x0e bits 0..4
    unsigned char groupPad : 3;      // +0x0e bits 5..7
    unsigned char reserved;          // +0x0f
};

extern "C" {

extern const char g_netSlotSourceFile[];             // RVA 0x2109f8 ("D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_slot.c")
extern const char g_netSessionConsoleIsHostAssert[]; // RVA 0x210a9c ("NET_SESSION_console_ishost()")
extern NetSlotInfo g_netSlots[8];                    // RVA 0x313e18 (8x16-byte NetSlotInfo table)

int __fastcall NetSession_ConsoleIsHost(void);                                  // RVA 0x191d00
void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740

void __fastcall NetSlot_SetExpansionState(int slot, unsigned char expansionState) {
    if (!NetSession_ConsoleIsHost()) {
        DR_ASSERT_FILE_AT(
            364,
            g_netSlotSourceFile,
            "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_slot.c",
            g_netSessionConsoleIsHostAssert,
            "NET_SESSION_console_ishost()");
    }

    g_netSlots[slot].expansionState = expansionState;
}

} // extern "C"
