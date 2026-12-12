// GOG 2.1.0.46 DKREIGN.EXE [0x190310, 0x190316) (6 bytes).
// Provisional inventory label: sub_190310.
// Companion getter to NetSlot_SetLocalPlayerInfo (0x190320).
// Direct caller: 0x18eeb0 (in 0x18eea0, copies 16-byte NetSlotInfo into "IP" packet).
// Compiled under vc42-omit-frame-pointer (/Oy), matching ActivLink Net_*.c units.

struct NetSlotInfo {
    unsigned short playerId;
    unsigned char state;
    unsigned char color;
    unsigned char handicap : 6;
    unsigned char handicapReserved : 2;
    unsigned char relations[8];
    unsigned char assignment;
    unsigned char group;
    unsigned char padding;
};

extern "C" {
extern NetSlotInfo g_netLocalPlayerInfo; // .data RVA 0x313ea0 (VA 0x713ea0)

const NetSlotInfo *__fastcall NetSlot_GetLocalPlayerInfo() {
    return &g_netLocalPlayerInfo;
}
}
