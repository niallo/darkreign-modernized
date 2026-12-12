// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// ActivLink/Net_slot.c: NetSlot_SetLocalTeam [0x190840, 0x190854) (20 B)
// Queue symbol: provisional_sub_190840
// Profile: vc42-squad

struct NetSlotInfo {
    unsigned short playerId;           // +0x00
    unsigned char state : 3;           // +0x02 bits 0..2
    unsigned char launchStatus : 1;    // +0x02 bit 3 (0x08)
    unsigned char expansionStatus : 2; // +0x02 bits 4..5 (0x30)
    unsigned char haveMap : 1;         // +0x02 bit 6 (0x40)
    unsigned char reservedFlags : 1;   // +0x02 bit 7 (0x80)
    unsigned char color : 4;           // +0x03 bits 0..3
    unsigned char colorReserved : 4;   // +0x03 bits 4..7
    unsigned char startLocation : 6;   // +0x04 bits 0..5
    unsigned char startLocReserved : 2;// +0x04 bits 6..7
    unsigned char relations[8];        // +0x05..+0x0c
    unsigned char teamLow : 4;         // +0x0d bits 0..3
    unsigned char team : 4;            // +0x0d bits 4..7 (0xf0)
    unsigned char group : 5;           // +0x0e bits 0..4
    unsigned char groupReserved : 3;   // +0x0e bits 5..7
    unsigned char reserved;            // +0x0f
};

extern "C" {

extern NetSlotInfo g_netLocalPlayerInfo; // RVA 0x313ea0 (.data, +0x0d = 0x313ead)

void __fastcall NetSlot_SetLocalHighAssignment(unsigned char team) {
    g_netLocalPlayerInfo.team = team;
}

}
