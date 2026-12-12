// GOG 2.1.0.46 decoded DKREIGN.EXE; vc42-squad.
// Callback setters use ECX, plain RET, and one DWORD store. Callback signatures
// are deliberately opaque: these routines copy addresses without invoking them.
// Existing semantic bindings are retained even where their names are misleading.
// Local NetSlotInfo declaration follows src/net_player_flags_get.cpp; shared
// header promotion is outside this worker's permitted file scope.
struct NetSlotInfo {
    unsigned short playerId;
    unsigned char state : 3;
    unsigned char launchStatus : 1;
    unsigned char clearance : 2;
    unsigned char haveMap : 1;
    unsigned char reservedFlags : 1;
    unsigned char colorBits;
    unsigned char startLocationBits;
    unsigned char relations[8];
    signed char side : 4;
    signed char team : 4;
    unsigned char groupBits;
    unsigned char reserved;
};
typedef char NetSlotInfoSizeCheck[sizeof(NetSlotInfo) == 16 ? 1 : -1];
extern "C" {
extern void *g_netChatMessageCallback;       // RVA 0x3130b4
extern void *g_netSessionLostCallback;       // RVA 0x313e10
extern void *g_netHostNotRespondingCallback; // RVA 0x312fa4
extern void *g_netEventCallback;             // RVA 0x313e08
extern void *g_netChatSpecialCallback;       // RVA 0x313e0c
extern int g_netConsoleSlot;                // proposed: RVA 0x313e98
extern NetSlotInfo g_netSlots[8];            // RVA 0x313e18
// RVA 0x192270 consumes CX as player ID and EDX as player information;
// host assertion and slot updates identify a session player-info handler.
void __fastcall NetSession_HandlePlayerInfo(unsigned short playerId, const void *info);
// RVA 0x18d410, legacy @provisional_sub_18d410@4.
void __fastcall Net_SetChatMessageCallback(void *callback) { g_netChatMessageCallback = callback; }
// RVAs 0x18d420, 0x18d430, 0x18d440: retain existing bound names.
void __fastcall NetSlot_SetReadyFlag(void *callback) { g_netSessionLostCallback = callback; }
void __fastcall NetSlot_SetSyncFlag(void *callback) { g_netHostNotRespondingCallback = callback; }
void __fastcall NetSlot_SetLaunchState(void *callback) { g_netEventCallback = callback; }
// RVA 0x18d450, legacy @provisional_sub_18d450@4.
void __fastcall Net_SetChatSpecialCallback(void *callback) { g_netChatSpecialCallback = callback; }
// RVA 0x18f570: forward unchanged register arguments through the retail tail jump.
void __fastcall Net_HandlePlayerInfo(unsigned short playerId, const void *info) {
    NetSession_HandlePlayerInfo(playerId, info);
}
// RVAs 0x1902f0 and 0x190300: paired store/load of the same DWORD.
void __fastcall NetSlot_SetConsoleSlot(int slot) { g_netConsoleSlot = slot; }
int __fastcall NetSlot_GetConsoleSlot() { return g_netConsoleSlot; }
// RVA 0x1906e0, legacy @slot_id_1906e0@4. AX return, no range check.
unsigned short __fastcall NetSlot_ReadPlayerId(int slot) { return g_netSlots[slot].playerId; }
// RVAs 0x1906f0, 0x190720, 0x190760. Preserve EAX versus AL return widths.
int __fastcall NetSlot_GetState(int slot) { return g_netSlots[slot].state; }
unsigned char __fastcall Net_GetSlotClearance(int slot) { return g_netSlots[slot].clearance; }
signed char __fastcall NetSlot_GetTeam(int slot) { return g_netSlots[slot].team; }
}
