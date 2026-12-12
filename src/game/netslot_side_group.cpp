// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// NetSlot_GetSide RVA [0x190750, 0x190760) (16 B), NetSlot_GetGroup RVA [0x190770, 0x190780) (16 B).
// Source path evidence: "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_slot.c" (RVA 0x2109f8).
// Table g_netSlots at RVA 0x313e18 (8 x 16-byte NetSlotInfo entries).
// Side = signed 4-bit field at entry+0x0d bits 0..3; Group = signed 5-bit field at entry+0x0e bits 0..4.

struct NetSlotInfo {
    unsigned short playerId;         // +0x00
    unsigned char state : 3;         // +0x02 bits 0..2
    unsigned char flags : 5;         // +0x02 bits 3..7
    unsigned char colorBits;         // +0x03
    unsigned char startLocationBits; // +0x04
    unsigned char relations[8];      // +0x05..+0x0c
    signed char side : 4;            // +0x0d bits 0..3
    signed char sideHigh : 4;        // +0x0d bits 4..7
    signed char group : 5;           // +0x0e bits 0..4
    signed char groupHigh : 3;       // +0x0e bits 5..7
    unsigned char reserved;          // +0x0f
};

extern "C" {

extern NetSlotInfo g_netSlots[8]; // RVA 0x313e18

signed char __fastcall NetSlot_GetSide(int slot) {
    return g_netSlots[slot].side;
}

signed char __fastcall NetSlot_GetGroup(int slot) {
    return g_netSlots[slot].group;
}

} // extern "C"
