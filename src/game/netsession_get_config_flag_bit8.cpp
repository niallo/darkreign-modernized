// LP64 override for src/netsession_get_config_flag_bit8.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// GOG 2.1.0.46 DKREIGN.EXE [0x193160, 0x19316e) (14 bytes).
// Provisional symbol: sub_193160 (ActivLink Net_session.c config bitfield getter).
// Reads bit 8 (0x100) of g_netSessionConfig.flags at RVA 0x313f28 (VA 0x713f28).
// Callers in MultiMenu\mm_chat.cpp (0x136526, 0x136547, 0x13656d) invert this
// bit to track placement style ("Change in placement style detected : %d -> %d")
// and toggle "Show Available" (0x1471d0); default config at 0x210ad0 sets bit 8
// (0x1f3), corresponding to random placement enabled by default.
// Compiled under vc42-omit-frame-pointer (/Oy) matching retail Net_session.c.

typedef unsigned int U32;

struct NetSessionConfig {
    U32 flags;
    U32 words[30]; // 0x7c (124) bytes total at 0x313f28
};

extern "C" {
extern NetSessionConfig g_netSessionConfig; // 0x313f28 (_g_netSessionConfig)
}

extern "C" int __fastcall NetSession_GetRandomPlacement(void) {
    return (int)((g_netSessionConfig.flags & 0x100u) >> 8);
}
