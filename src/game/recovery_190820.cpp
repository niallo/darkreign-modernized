// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x190820, 0x190838) (24 bytes).
// Queue symbol: provisional_sub_190820.
// Sets the low 4-bit team field (byte +0x0d, RVA 0x313ead) of g_netLocalPlayerInfo (RVA 0x313ea0).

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

extern NetSlotInfo g_netLocalPlayerInfo; // RVA 0x313ea0 (team byte at +0x0d = 0x313ead)

void __fastcall NetSlot_SetLocalTeam(int team) {
    g_netLocalPlayerInfo.team = team;
}

}
