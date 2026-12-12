// LP64 override for src/netsession_get_config_flag_bit13.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// GOG 2.1.0.46 DKREIGN.EXE [0x1931a0, 0x1931ae) (14 bytes).
// Provisional symbol: sub_1931a0 (Net_session.c routine at 0x1931a0).
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c).
// Caller evidence: MultiMenu\mm_chat.cpp (0x1355d2, 0x1355f3, 0x13562d) logs
// "Change in map variety : %s -> %s" with "RANDOM" (non-zero) / "NORMAL" (zero).
// Compiled under vc42-omit-frame-pointer (/Oy) matching retail Net_session.c.

struct NetSessionConfig {
    unsigned int reservedFlags0 : 2;  // bits 0..1
    unsigned int allowTogran : 1;     // bit 2  (0x0004, NetSession_GetAllowTogran at 0x193100)
    unsigned int reservedFlags3 : 10; // bits 3..12
    unsigned int mapVariety : 1;      // bit 13 (0x2000, 0 = NORMAL, 1 = RANDOM)
    unsigned int reservedFlags14 : 18;
    unsigned int words[30];           // remaining 120 bytes of 124-byte (0x7c) config
};

extern "C" {
extern NetSessionConfig g_netSessionConfig; // 0x313f28 (_g_netSessionConfig)
}

extern "C" int __fastcall NetSession_GetMapVariety(void) {
    return g_netSessionConfig.mapVariety;
}
