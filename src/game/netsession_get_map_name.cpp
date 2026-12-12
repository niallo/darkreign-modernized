// LP64 override for src/netsession_get_map_name.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// GOG 2.1.0.46 DKREIGN.EXE [0x1931b0, 0x1931b6) (6 bytes).
// Provisional symbol: sub_1931b0 (ActivLink\Net_session.c routine at 0x1931b0).
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c).
// Caller evidence: MultiMenu\mm_chat.cpp (0x134ac3, 0x134b0e, 0x134b3d) compares
// the returned string against g_scenarioBaseName (0x34e718), logs
// "Change in scenario name detected : %s -> %s", and passes it to
// Tactics_SetScenarioPaths (0x102c0).
// Compiled under vc42-omit-frame-pointer (/Oy) matching retail Net_session.c.

struct NetSessionConfig {
    unsigned int flags;      // +0x00 (0x313f28)
    char mapName[13];         // +0x04 (0x313f2c): 8.3 scenario/map filename + NUL
    unsigned char rest[0x6b]; // +0x11..+0x7b (total 0x7c = 124 bytes)
};

extern "C" {
extern NetSessionConfig g_netSessionConfig; // 0x313f28 (_g_netSessionConfig)

char *__fastcall NetSession_GetMapName(void) {
    return g_netSessionConfig.mapName;
}
}
