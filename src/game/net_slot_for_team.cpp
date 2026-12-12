// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// Retail span: [0x1901f0, 0x190219) (41 bytes)
// Symbol: @NetSlot_ForTeam@4 (legacy alias: @provisional_netSlotForTeam@4)
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Scans the 8-entry NetSlotInfo table g_netSlots (RVA 0x313e18, stride 16 bytes)
// for the first slot whose signed high nibble at byte +0x0d matches team,
// returning the slot index [0..7] or -1 if not found.

struct NetSlotInfo {
    unsigned short playerId;         // +0x00
    unsigned char state : 3;         // +0x02 bits 0..2
    unsigned char flags : 5;         // +0x02 bits 3..7
    unsigned char colorBits;         // +0x03
    unsigned char startLocationBits; // +0x04
    unsigned char relations[8];      // +0x05..+0x0c
    signed char lowBits : 4;         // +0x0d bits 0..3
    signed char team : 4;            // +0x0d bits 4..7
    unsigned char groupBits;         // +0x0e
    unsigned char reserved;          // +0x0f
};

extern "C" {
extern NetSlotInfo g_netSlots[8]; // RVA 0x313e18 (_g_netSlots)

int __fastcall NetSlot_ForTeam(int team) {
    for (int slot = 0; slot < 8; ++slot) {
        if (g_netSlots[slot].team == team) {
            return slot;
        }
    }
    return -1;
}
}
