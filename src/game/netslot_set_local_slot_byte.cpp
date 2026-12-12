// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// RVA 0x1908c0, size 7 bytes, span [0x1908c0, 0x1908c7) (provisional sub_1908c0).
// Net_slot.c local-player counterpart of NetSlot_SetRelation (0x190620).
//
// Retail disassembly:
//   5908c0: 88 91 a5 3e 71 00   mov BYTE PTR [ecx+0x713ea5], dl
//   5908c6: c3                  ret
//
// Caller evidence (MultiMenu/mm_chat.cpp, RVA 0x148da7):
//   Iterates peerSlot = 0..7 over g_multiMenuPlayerSlots, maps each slot's
//   relationship state (0 -> 1, 1 -> 2, 2 -> 4), passes ECX = peerSlot and
//   EDX = relation value to 0x1908c0, then calls NetSlot_BroadcastLocalPlayerInfo (0x190340).
//
// Data target:
//   g_netLocalPlayerInfo at RVA 0x313ea0 (16-byte local player NetSlotInfo record,
//   mirroring the 8x16-byte slot table at 0x313e18). Byte +5..+12 (RVA 0x313ea5..0x313eac)
//   stores the 8-byte per-peer relationship array, mirroring 0x313e1d + slot*16 + peer
//   written by NetSlot_SetRelation (0x190620).
//
// Descriptive semantic names (not recovered original spellings).

struct NetSlotInfo {
    unsigned short playerId;         // +0x00 (0x313ea0)
    unsigned char stateFlags;        // +0x02 (0x313ea2)
    unsigned char colorBits;         // +0x03 (0x313ea3)
    unsigned char startLocationBits; // +0x04 (0x313ea4)
    unsigned char relations[8];      // +0x05 (0x313ea5)
    unsigned char teamAndLowBits;    // +0x0d (0x313ead)
    unsigned char groupBits;         // +0x0e (0x313eae)
    unsigned char reserved;          // +0x0f (0x313eaf)
};

extern "C" {

extern NetSlotInfo g_netLocalPlayerInfo; // RVA 0x313ea0 (relations[0] at +5 = 0x313ea5)

void __fastcall NetSlot_SetLocalRelation(int peerSlot, unsigned char relation) {
    g_netLocalPlayerInfo.relations[peerSlot] = relation;
}

} // extern "C"
