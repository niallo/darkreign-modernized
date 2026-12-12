// GOG 2.1.0.46 DKREIGN.EXE, decoded image c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Bounded ActivLink network accessors; existing semantic bindings retained.
// No shared slot header exists: layout follows src/net_slot_set_level.cpp and
// src/net_player_flags_set.cpp. Signed narrow extraction relies on VC4.2 x86.
struct NetSlotInfo {
    unsigned short playerId;
    unsigned char stateBits;
    unsigned char colorBits;
    unsigned char handicapBits;
    unsigned char relations[8];
    signed char teamAndLowBits;
    signed char groupBits;
    unsigned char reserved;
};
struct ActivList;
extern "C" {
extern NetSlotInfo g_netSlots[8]; // RVA 0x313e18
extern NetSlotInfo g_netLocalPlayerInfo; // RVA 0x313ea0
extern ActivList g_netSessionPlayerList; // RVA 0x3140e8
extern unsigned int g_netSessionPlayerEnumStatus; // RVA 0x210b50; unsigned predicate in retail
extern int g_netSessionInfoReceived; // RVA 0x313fa4
extern unsigned short g_netSessionLocalPlayerId; // RVA 0x313fb8
extern char g_netSessionLocalPlayerName[]; // RVA 0x313fc0
void __fastcall ActivList_Clear(ActivList* list); // RVA 0x195be0

// RVA 0x190780: AL return, ECX slot, 16-byte table stride.
unsigned char __fastcall NetSlot_GetColor(unsigned int slot) {
    return g_netSlots[slot].colorBits & 15;
}
// RVA 0x190790: low six handicap bits.
unsigned char __fastcall NetSlot_GetHandicap(unsigned int slot) {
    return g_netSlots[slot].handicapBits & 63;
}
// RVA 0x1907a0: ECX slot, EDX other slot, unchecked byte lookup.
unsigned char __fastcall NetSlot_GetRelationship(unsigned int slot, unsigned int otherSlot) {
    return g_netSlots[slot].relations[otherSlot];
}
// RVA 0x1907b0: CX-only store; preserves other local record fields.
void __fastcall NetSlot_SetLocalPlayerId(unsigned short playerId) {
    g_netLocalPlayerInfo.playerId = playerId;
}
// RVA 0x1908d0: signed upper nibble, AL return.
signed char __fastcall NetSlot_GetLocalTeam() {
    return g_netLocalPlayerInfo.teamAndLowBits >> 4;
}
// RVA 0x1908e0: sign-extend low five bits in AL.
signed char __fastcall NetSlot_GetLocalGroup() {
    return (signed char)(g_netLocalPlayerInfo.groupBits << 3) >> 3;
}
// RVA 0x1910b0 (legacy provisional_sub_1910b0): tail-call list clear.
void __fastcall NetSession_Done() { ActivList_Clear(&g_netSessionPlayerList); }
// RVA 0x191790: retain existing binding spelling; unsigned >= 1, not signed > 0.
int __fastcall Anet_IsPlayerListPending_191790() { return g_netSessionPlayerEnumStatus >= 1; }
// RVA 0x191d00 (legacy enabled_191d00): return the complete flag dword.
int __fastcall NetSession_ConsoleIsHost() { return g_netSessionInfoReceived; }
// RVA 0x191d10: AX-only player ID return.
unsigned short __fastcall Net_GetLocalPlayerId() { return g_netSessionLocalPlayerId; }
// RVA 0x191d40: return the buffer address, not its contents.
char* __fastcall Net_GetPlayerName() { return g_netSessionLocalPlayerName; }
// RVA 0x192220: compare CX with the stored ID, normalized EAX boolean.
int __fastcall NetSession_IsLocalPlayer(unsigned short playerId) { return g_netSessionLocalPlayerId == playerId; }
}
