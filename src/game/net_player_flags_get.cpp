// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// ActivLink/Net_slot.c slot bitfield getters and local-player bitfield setters.
//
// Units in this translation unit:
//   - NetSlot_GetLaunchStatus       [0x190700, 0x190714) (20 B, queue_symbol: sub_190700)
//     Reads 1-bit launchStatus (byte +2 bit 3, mask 0x08) from g_netSlots[slot] (0x313e18).
//     Caller evidence: MultiMenu/mm_chat.cpp (0x137d6f/0x137d98, "[%d] Launch indicator change : %d -> %d")
//     and ActivLink/Net_session.c (0x192398, "Slot %d : Launch Status now %d").
//   - NetSlot_GetHaveMap            [0x190730, 0x190744) (20 B, queue_symbol: sub_190730)
//     Reads 1-bit haveMap (byte +2 bit 6, mask 0x40) from g_netSlots[slot] (0x313e18).
//     Caller evidence: ActivLink/Net_session.c (0x192468, "Slot %d : HaveMap now %d")
//     and MultiMenu/mm_chat.cpp (0x137e04/0x137e19).
//   - NetSlot_SetLocalColor         [0x190880, 0x190892) (18 B, queue_symbol: sub_190880)
//     Writes 4-bit color (byte +3 bits 0..3, mask 0x0f) in g_netLocalPlayerInfo (0x313ea0).
//     Local-player counterpart of NetSlot_SetColor (0x1905a0).
//   - NetSlot_SetLocalStartLocation [0x1908a0, 0x1908b2) (18 B, queue_symbol: sub_1908a0)
//     Writes 6-bit startLocation (byte +4 bits 0..5, mask 0x3f) in g_netLocalPlayerInfo (0x313ea0).
//     Local-player counterpart of NetSlot_SetStartLocation (0x1905e0); called alongside it at 0x147ce2.
//
// Semantic names are descriptive (not recovered original link symbols).

struct NetSlotInfo {
    unsigned short playerId;           // +0x00
    unsigned char state : 3;           // +0x02 bits 0..2
    unsigned char launchStatus : 1;    // +0x02 bit 3 (0x08)
    unsigned char clearance : 2;       // +0x02 bits 4..5 (0x30)
    unsigned char haveMap : 1;         // +0x02 bit 6 (0x40)
    unsigned char reservedFlags : 1;   // +0x02 bit 7 (0x80)
    unsigned char color : 4;           // +0x03 bits 0..3 (0x0f)
    unsigned char colorReserved : 4;   // +0x03 bits 4..7
    unsigned char startLocation : 6;   // +0x04 bits 0..5 (0x3f)
    unsigned char startLocReserved : 2;// +0x04 bits 6..7
    unsigned char relations[8];        // +0x05..+0x0c
    unsigned char teamAndLowBits;      // +0x0d
    unsigned char groupBits;           // +0x0e
    unsigned char reserved;            // +0x0f
};

extern "C" {

extern NetSlotInfo g_netSlots[8];          // RVA 0x313e18 (8x16-byte slot table)
extern NetSlotInfo g_netLocalPlayerInfo;   // RVA 0x313ea0 (16-byte local player slot record)

int __fastcall NetSlot_GetLaunchStatus(int slot) {
    return g_netSlots[slot].launchStatus;
}

int __fastcall NetSlot_GetHaveMap(int slot) {
    return g_netSlots[slot].haveMap;
}

void __fastcall NetSlot_SetLocalColor(int color) {
    g_netLocalPlayerInfo.color = color;
}

void __fastcall NetSlot_SetLocalStartLocation(int startLocation) {
    g_netLocalPlayerInfo.startLocation = startLocation;
}

} // extern "C"
