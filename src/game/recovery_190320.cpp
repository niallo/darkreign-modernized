// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x190320, 0x190340) (32 bytes).
// Existing binding: @NetSlot_SetLocalPlayerInfo@4.
// Copies a 16-byte NetSlotInfo record into g_netLocalPlayerInfo (RVA 0x313ea0).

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

extern NetSlotInfo g_netLocalPlayerInfo; // RVA 0x313ea0

void __fastcall NetSlot_SetLocalPlayerInfo(const NetSlotInfo *info) {
    g_netLocalPlayerInfo = *info;
}

}
