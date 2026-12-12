// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// Bounded recovery TU for four ActivLink network flag/state routines:
//   - 0x18ed40..0x18ed5c (28 B): NetGame_ConsumeIllegalHandicapChange (provisional sub_18ed40)
//   - 0x18d3e0..0x18d3f5 (21 B): Net_DeactivateSession (provisional sub_18d3e0)
//   - 0x1907c0..0x1907d5 (21 B): NetSlot_SetLocalTilesetReady (provisional sub_1907c0)
//   - 0x190800..0x190815 (21 B): NetSlot_SetLocalMapReady (provisional sub_190800)
//
// Semantic names are descriptive reconstructions (not recovered original spellings).

struct NetSlotInfo {
    unsigned short playerId;           // +0x00 (0x313ea0)
    unsigned char stateReservedLow : 3;// +0x02 bits 0..2
    unsigned char tilesetReady : 1;    // +0x02 bit 3 (mask 0x08, set by 0x1907c0)
    unsigned char expansionStatus : 2; // +0x02 bits 4..5 (mask 0x30, set by 0x1907e0)
    unsigned char mapReady : 1;        // +0x02 bit 6 (mask 0x40, set by 0x190800)
    unsigned char stateReservedHigh : 1; // +0x02 bit 7
    unsigned char color;               // +0x03 (0x313ea3)
    unsigned char handicap : 6;        // +0x04 bits 0..5
    unsigned char handicapReserved : 2;// +0x04 bits 6..7
    unsigned char relations[8];        // +0x05 (0x313ea5)
    unsigned char assignment;          // +0x0d (0x313ead)
    unsigned char group;               // +0x0e (0x313eae)
    unsigned char padding;             // +0x0f (0x313eaf)
};

extern "C" {

// RVA 0x20fb18 (.data): set to 1 by NetGame_HandleLaunch (0x18f580) on illegal handicap change.
extern int g_netIllegalHandicapChange;

// RVA 0x3130b0 (.data): set to 1 by Net_DeactivateSession (0x18d3e0).
extern int g_netSessionDeactivated;

// RVA 0x20f4f4 (.data): network active flag, read by NetSession_IsActive (0x18d400).
extern int g_netActive;

// RVA 0x313ea0 (.data): 16-byte local player NetSlotInfo record (+0x02 at RVA 0x313ea2).
extern NetSlotInfo g_netLocalPlayerInfo;

// RVA [0x18ed40, 0x18ed5c) (28 B), provisional sub_18ed40.
// Direct caller: 0x1342b5 (tests EAX; clears g_netIllegalHandicapChange when non-zero).
int __fastcall NetGame_ConsumeIllegalHandicapChange(void) {
    if (g_netIllegalHandicapChange) {
        g_netIllegalHandicapChange = 0;
        return 1;
    }
    return 0;
}

// RVA [0x18d3e0, 0x18d3f5) (21 B), provisional sub_18d3e0.
// Direct caller: 0x16cd22 (when screen state edi == 0x18).
// Marks network session deactivated (0x3130b0 = 1) and clears active flag (0x20f4f4 = 0).
void __fastcall Net_DeactivateSession(void) {
    g_netSessionDeactivated = 1;
    g_netActive = 0;
}

// RVA [0x1907c0, 0x1907d5) (21 B), provisional sub_1907c0.
// Direct caller: 0x13f3c4 (passes ecx=1 when tileset check succeeds, then broadcasts local slot info).
void __fastcall NetSlot_SetLocalTilesetReady(int ready) {
    g_netLocalPlayerInfo.tilesetReady = (unsigned char)ready;
}

// RVA [0x190800, 0x190815) (21 B), provisional sub_190800.
// Direct callers: 0x134bf1 (passes ecx=0 before waiting for host mini-map) and 0x135166 (passes ecx=1).
void __fastcall NetSlot_SetLocalMapReady(int ready) {
    g_netLocalPlayerInfo.mapReady = (unsigned char)ready;
}

} // extern "C"
