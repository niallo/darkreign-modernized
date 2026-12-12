// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x18fe70, 0x18fecf) (95 bytes).
// Queue symbol: @NetSlot_ResetAll@0 (ActivLink\Net_slot.c).
// Resets all 8 player slots via NetSlot_Reset(0..7), initializes
// g_netLocalPlayerInfo from g_netSlotDefault, sets local state = 1, and returns 1.

enum {
    NET_MAX_PLAYERS = 8
};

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
NetSlotInfo g_netSlotDefault = {
    0, 0, 0, 0, 1, 0, 8, 0, 0, 0,
    {2, 2, 2, 2, 2, 2, 2, 2}, 255, 0, 0
};     // RVA 0x2109e8
extern NetSlotInfo g_netLocalPlayerInfo; // RVA 0x313ea0

int __fastcall NetSlot_Reset(int slot);  // RVA 0x18ff90

int __fastcall NetSlot_ResetAll(void) {
    for (int slot = 0; slot < NET_MAX_PLAYERS; ++slot) {
        NetSlot_Reset(slot);
    }

    g_netLocalPlayerInfo = g_netSlotDefault;
    g_netLocalPlayerInfo.state = 1;
    return 1;
}
}
