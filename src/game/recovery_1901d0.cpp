// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x1901d0, 0x1901ee) (30 bytes).
// Existing binding: @NetSlot_FindPlayerSlot@4.
// Scans g_netSlots[0..7] (RVA 0x313e18, 8x16-byte NetSlotInfo entries) for a matching
// playerId and returns its slot index, or -1 if not found.

struct NetSlotInfo {
    unsigned short playerId;
    unsigned char state : 3;
    unsigned char launchStatus : 1;
    unsigned char clearance : 2;
    unsigned char haveMap : 1;
    unsigned char reservedFlags : 1;
    unsigned char color : 4;
    unsigned char colorReserved : 4;
    unsigned char startLocation : 6;
    unsigned char startLocReserved : 2;
    unsigned char relations[8];
    unsigned char team : 4;
    unsigned char teamReserved : 4;
    unsigned char groupBits;
    unsigned char reserved;
};

extern "C" {

extern NetSlotInfo g_netSlots[8]; // RVA 0x313e18

int __fastcall NetSlot_FindPlayerSlot(unsigned short playerId) {
    for (int slot = 0; slot < 8; ++slot) {
        if (g_netSlots[slot].playerId == playerId) {
            return slot;
        }
    }
    return -1;
}

}
