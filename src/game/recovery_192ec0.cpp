// LP64 override for src/recovery_192ec0.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// GOG 2.1.0.46 DKREIGN.EXE [0x192ec0, 0x192ee8) (40 bytes).
// Provisional symbol: provisional_sub_192ec0 -> semantic name: NetSession_SetConfigField14.
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c), line 2143 (0x85f).
// Asserts NetSession_ConsoleIsHost(), then stores value into g_netSessionConfig.field14 (0x313f3c).

#include "retail_strings.h"

struct NetSessionConfig {
    unsigned int flags;     // +0x00 (0x313f28)
    char mapName[16];        // +0x04..+0x13 (0x313f2c)
    unsigned int field14;   // +0x14 (0x313f3c)
    unsigned int field18;   // +0x18 (0x313f40)
};

extern "C" {
extern NetSessionConfig g_netSessionConfig;                // 0x313f28
extern const char g_netSessionSourcePath[];                // 0x210b6c
extern const char g_netSessionConsoleIsHostAssert[];       // 0x210a9c

int __fastcall NetSession_ConsoleIsHost(void);             // 0x191d00
void __fastcall Game_Assert(int line, const char *file, const char *expr); // 0x28740

void __fastcall NetSession_SetConfigField14(unsigned int value) {
    if (!NetSession_ConsoleIsHost()) {
        DR_ASSERT_AT(2143, g_netSessionSourcePath, g_netSessionConsoleIsHostAssert,
                     "NET_SESSION_console_ishost()");
    }
    g_netSessionConfig.field14 = value;
}
}
