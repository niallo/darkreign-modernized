// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x1908f0, 0x1908f7) (7 bytes).
// Provisional symbol: sub_1908f0 (ActivLink/Net_slot.c).
// Returns the 16-bit local player ID stored at offset +0x00 of the 16-byte
// local player NetSlotInfo record at .data RVA 0x313ea0 (0x313ea0..0x313eaf).
// Counterpart to @NetSlot_SetLocalPlayerId@4 (0x1907b0), which writes cx to
// WORD PTR ds:0x713ea0, and @NetSlot_SetLocalPlayerInfo@4 (0x190320), which
// copies the full 16-byte NetSlotInfo record into 0x313ea0.
// Observed direct caller: 0x190349 inside @NetSlot_BroadcastLocalPlayerInfo@0
// (0x190340), which passes the returned 16-bit ID in ecx (consumed as bx=cx
// by callee 0x192270) alongside edx=0x713ea0.

typedef unsigned short NetPlayerId;

struct NetSlotInfo {
    NetPlayerId playerId;
    unsigned char reserved[14];
};

extern "C" {
extern NetSlotInfo g_netLocalPlayerInfo; // 0x313ea0 (.data, 16-byte local player slot record)

NetPlayerId __fastcall NetSlot_GetLocalPlayerId(void) {
    return g_netLocalPlayerInfo.playerId;
}
}
