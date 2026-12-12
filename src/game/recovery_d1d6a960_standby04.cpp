// GOG 2.1.0.46 DKREIGN.EXE, ActivLink/Net_session.c accessors.
// Existing config binding owns these fields; no interior data aliases are needed.
// Settings are copied as seven DWORDs by NetSession_SetSettings (RVA 0x192250).
// No shared configuration declaration exists in include/; this local view names
// only the settings prefix and does not assert the full session object's size.
struct NetSessionSettings {
    unsigned long flags;          // +0x00, RVA 0x313f28
    char mapName[13];              // +0x04, scenario filename
    unsigned char mapNameAlignment[3];
    int startingCredits;          // +0x14, RVA 0x313f3c
    int unitLimit;                // +0x18, RVA 0x313f40
};

extern "C" {
extern NetSessionSettings g_netSessionConfig;
extern unsigned short g_netSessionHostId; // RVA 0x314118

// RVA 0x192230: CX is the 16-bit player ID; returns full-width 0 or 1.
int __fastcall NetSession_IsHostPlayer(unsigned short playerId) {
    return playerId == g_netSessionHostId;
}
// RVA 0x192240: returns the seven-DWORD settings prefix.
NetSessionSettings *__fastcall NetSession_GetSettings(void) {
    return &g_netSessionConfig;
}
// RVA 0x1930f0: retain the existing binding name; retail extracts bit 0,
// despite the legacy name's Bit2 suffix. No stronger meaning is inferred.
unsigned int __fastcall NetSession_GetConfigBit2(void) {
    return g_netSessionConfig.flags & 1u;
}
// RVA 0x193100.
unsigned int __fastcall NetSession_GetAllowTogran(void) {
    return (g_netSessionConfig.flags & 4u) >> 2;
}
// RVA 0x193110.
unsigned int __fastcall NetSession_GetUseHandicap(void) {
    return (g_netSessionConfig.flags & 8u) >> 3;
}
// RVA 0x193120.
unsigned int __fastcall NetSession_GetUseTeams(void) {
    return (g_netSessionConfig.flags & 16u) >> 4;
}
// RVA 0x193130: bit meaning remains unspecified in the existing binding.
unsigned int __fastcall NetSession_GetConfigBit5(void) {
    return (g_netSessionConfig.flags & 32u) >> 5;
}
// RVA 0x193140.
unsigned int __fastcall NetSession_GetConfigBit6(void) {
    return (g_netSessionConfig.flags & 64u) >> 6;
}
// RVA 0x193150: existing callers store this in g_mpUseThreeRigs.
unsigned int __fastcall NetSession_GetConfigBit7(void) {
    return (g_netSessionConfig.flags & 128u) >> 7;
}
// RVA 0x193190.
unsigned int __fastcall NetSession_GetUseMapCredits(void) {
    return (g_netSessionConfig.flags & 0x1000u) >> 12;
}
// RVA 0x1931c0.
int __fastcall NetSession_GetStartingCredits(void) {
    return g_netSessionConfig.startingCredits;
}
// RVA 0x1931d0.
int __fastcall NetSession_GetUnitLimit(void) {
    return g_netSessionConfig.unitLimit;
}
}
