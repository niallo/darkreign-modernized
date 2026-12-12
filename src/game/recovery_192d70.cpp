// LP64 override for src/recovery_192d70.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x192d70, 0x192da9) (57 bytes).
// Provisional symbol: provisional_sub_192d70 -> semantic name: NetSession_SetConfigBits9_10.
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c),
// line 2087 (0x827), assertion 'NET_SESSION_console_ishost()' (0x210a9c).
// Asserts NetSession_ConsoleIsHost(), then updates bits 9..10 (mask 0x600) of g_netSessionConfig.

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

void __fastcall NetSession_SetConfigBits9_10(unsigned int value) {
    if (!NetSession_ConsoleIsHost()) {
        DR_ASSERT_AT(
            2087,
            g_netSessionSourcePath,
            g_netSessionConsoleIsHostAssert,
            "NET_SESSION_console_ishost()");
    }
    g_netSessionConfig.bits9_10 = value;
}
}
