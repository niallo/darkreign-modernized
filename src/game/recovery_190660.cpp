// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// RVA [0x190660, 0x19067d), size 29 bytes.
// Source path evidence: ActivLink/Net_slot.c (adjacent to 0x190620).
// Queue symbol: @NetSlot_GetPlayerName@4 (legacy alias @provisional_netSlotName@4).

#include "retail_strings.h"

struct NetSlotInfo {
    unsigned short playerId;         // +0x00
    unsigned char state : 3;         // +0x02 bits 0..2
    unsigned char flagBit3 : 1;      // +0x02 bit 3
    unsigned char expansionState : 2;// +0x02 bits 4..5
    unsigned char flagBit6 : 1;      // +0x02 bit 6
    unsigned char flagBit7 : 1;      // +0x02 bit 7
    unsigned char color : 4;         // +0x03 bits 0..3
    unsigned char colorPad : 4;      // +0x03 bits 4..7
    unsigned char startLocation : 6; // +0x04 bits 0..5
    unsigned char startLocPad : 2;   // +0x04 bits 6..7
    unsigned char relations[8];      // +0x05..+0x0c
    unsigned char lowAssignment : 4; // +0x0d bits 0..3
    unsigned char highAssignment : 4;// +0x0d bits 4..7
    unsigned char group : 5;         // +0x0e bits 0..4
    unsigned char groupPad : 3;      // +0x0e bits 5..7
    unsigned char reserved;          // +0x0f
};

struct NetSessionPlayer {
    unsigned char header[8]; // +0x00..+0x07
    char name[1];            // +0x08
};

extern "C" {

extern NetSlotInfo g_netSlots[8];               // RVA 0x313e18 (8x16-byte NetSlotInfo table)
extern const char g_netSlotUnknownPlayerName[]; // RVA 0x210abc ("???")

NetSessionPlayer *__fastcall NetSession_FindPlayerById(unsigned short playerId); // RVA 0x191f90

const char *__fastcall NetSlot_GetPlayerName(int slot) {
    NetSessionPlayer *player = NetSession_FindPlayerById(g_netSlots[slot].playerId);
    if (player != 0) {
        return player->name;
    }
    return DR_STR(g_netSlotUnknownPlayerName, "???");
}

} // extern "C"
