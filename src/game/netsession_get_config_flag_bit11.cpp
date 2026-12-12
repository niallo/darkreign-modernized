// LP64 override for src/netsession_get_config_flag_bit11.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// GOG 2.1.0.46 DKREIGN.EXE [0x193180, 0x19318e) (14 bytes).
// Provisional symbol: sub_193180 (ActivLink Net_session.c routine at 0x193180).
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c).
// Caller evidence: mm_chat.cpp (0x13666b) compares the return value against
// *(uint8_t*)(g_mmMinimapWidget + 0x90) and logs "Mini-map now visible" (0x2046a0)
// when they differ. Companion setter at 0x192db0 writes bit 11 (0x800) of
// g_netSessionConfig (0x313f28).
// Compiled under vc42-omit-frame-pointer (/Oy) matching retail Net_session.c.

struct NetSessionConfig {
    unsigned int lowFlags : 11;
    unsigned int minimapVisible : 1;
    unsigned int highFlags : 20;
    unsigned int reserved[30]; // 0x7c (124) bytes total at 0x313f28
};

extern "C" {
extern NetSessionConfig g_netSessionConfig; // 0x313f28 (_g_netSessionConfig)
}

extern "C" unsigned int __fastcall NetSession_GetMinimapVisible(void) {
    return g_netSessionConfig.minimapVisible;
}
