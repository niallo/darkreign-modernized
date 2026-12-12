// LP64 override for src/recovery_192bf0.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x192bf0, 0x192c2c) (60 bytes).
// Provisional symbol: provisional_sub_192bf0 -> semantic name: NetSession_SetConfigFlagBit3.
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c),
// line 2021 (0x7e5), assertion 'NET_SESSION_console_ishost()' (0x210a9c).
// Asserts NetSession_ConsoleIsHost(), then updates bit 3 (mask 0x8) of g_netSessionConfig.

#include "retail_strings.h"

struct NetSessionConfig {
    unsigned int flagBit0 : 1;
    unsigned int flagBit1 : 1;
    unsigned int flagBit2 : 1;
    unsigned int flagBit3 : 1;
    unsigned int flagBit4 : 1;
    unsigned int flagBit5 : 1;
    unsigned int flagBit6 : 1;
    unsigned int flagBit7 : 1;
    unsigned int flagBit8 : 1;
    unsigned int bits9_10 : 2;
};

extern "C" {
extern NetSessionConfig g_netSessionConfig;                   // 0x313f28 (_g_netSessionConfig)
extern const char g_netSessionSourcePath[];                   // 0x210b6c
extern const char g_netSessionConsoleIsHostAssert[];          // 0x210a9c ("NET_SESSION_console_ishost()")

int __fastcall NetSession_ConsoleIsHost(void);                // 0x191d00 (@NetSession_ConsoleIsHost@0)
void __fastcall Game_Assert(int line, const char *file, const char *expr); // 0x28740 (@Game_Assert@12)

void __fastcall NetSession_SetConfigFlagBit3(unsigned int value) {
    if (!NetSession_ConsoleIsHost()) {
        DR_ASSERT_AT(
            2021,
            g_netSessionSourcePath,
            g_netSessionConsoleIsHostAssert,
            "NET_SESSION_console_ishost()");
    }
    g_netSessionConfig.flagBit3 = value;
}
}
