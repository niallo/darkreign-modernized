// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// RVA [0x18ff40, 0x18ff86), size 70 bytes.
// Existing binding: @NetSlot_ResetLocalPlayerInfo@0 (ActivLink\Net_slot.c).
// Callers: RVAs 0x190b08, 0x190cc0, 0x19104c, 0x19137d, 0x191472.
// Resets g_netLocalPlayerInfo (RVA 0x313ea0) from g_netSlotDefault (RVA 0x2109e8),
// marks its 3-bit state field as claimed/player (1), and returns 1.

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

extern NetSlotInfo g_netSlotDefault;      // RVA 0x2109e8
extern NetSlotInfo g_netLocalPlayerInfo;  // RVA 0x313ea0

int __fastcall NetSlot_ResetLocalPlayerInfo(void) {
    g_netLocalPlayerInfo = g_netSlotDefault;
    g_netLocalPlayerInfo.state = 1;
    return 1;
}

} // extern "C"
