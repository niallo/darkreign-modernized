// LP64 override for src/netsession_get_config_bits9_10.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// GOG 2.1.0.46 DKREIGN.EXE [0x193170, 0x19317e) (14 bytes).
// Provisional symbol: sub_193170 (ActivLink Net_session.c visibility getter).
// Evidence:
// - Reads bits 9..10 (mask 0x600, shift 9) of _g_netSessionConfig (0x313f28).
// - Callers in MultiMenu\mm_chat.cpp (0x13658f, 0x1365b4, 0x1365d2, 0x1365dc)
//   log "Change in visibilty detected : %d -> %d" (0x204648) when the returned
//   value changes, and caller 0x148066 invokes the companion setter at 0x192d70
//   which updates the same 0x600 bitfield in _g_netSessionConfig.
// - Compiled under vc42-omit-frame-pointer (/Oy) matching retail Net_session.c.

typedef unsigned int U32;

struct NetSessionConfig {
    U32 flags;      // 0x00: packed session configuration flags (bits 9..10 = visibility)
    U32 words[30];  // 0x04..0x7b: remaining 120 bytes of the 124-byte session config
};

extern "C" {
extern NetSessionConfig g_netSessionConfig; // 0x313f28 (_g_netSessionConfig)
}

extern "C" unsigned int __fastcall NetSession_GetVisibility(void) {
    return (g_netSessionConfig.flags & 0x600u) >> 9;
}
