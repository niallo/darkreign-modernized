// LP64 override for src/recovery_192e40.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// GOG 2.1.0.46 DKREIGN.EXE [0x192e40, 0x192e79) (57 bytes).
// Provisional symbol: provisional_sub_192e40 -> semantic name: NetSession_SetConfigFlagBit13.
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c), line 2121 (0x849).
// Asserts NetSession_ConsoleIsHost(), then updates bit 13 (mask 0x2000) of g_netSessionConfig.

#include "retail_strings.h"

struct NetSessionConfigBitfields {
    unsigned int lowBits : 11;
    unsigned int flagBit11 : 1;
    unsigned int flagBit12 : 1;
    unsigned int flagBit13 : 1;
    unsigned int highBits : 18;
};

extern "C" {
extern NetSessionConfigBitfields g_netSessionConfig;       // 0x313f28
extern const char g_netSessionSourcePath[];                // 0x210b6c
extern const char g_netSessionConsoleIsHostAssert[];       // 0x210a9c

int __fastcall NetSession_ConsoleIsHost(void);             // 0x191d00
void __fastcall Game_Assert(int line, const char *file, const char *expr); // 0x28740

void __fastcall NetSession_SetConfigFlagBit13(int enabled) {
    if (!NetSession_ConsoleIsHost()) {
        DR_ASSERT_AT(2121, g_netSessionSourcePath, g_netSessionConsoleIsHostAssert,
                     "NET_SESSION_console_ishost()");
    }
    g_netSessionConfig.flagBit13 = enabled;
}
}
