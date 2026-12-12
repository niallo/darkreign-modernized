// LP64 override for src/recovery_192e80.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// GOG 2.1.0.46 DKREIGN.EXE [0x192e80, 0x192eb3) (51 bytes).
// Provisional symbol: provisional_sub_192e80 -> semantic name: NetSession_SetMapName.
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c), line 2132 (0x854).
// Asserts NetSession_ConsoleIsHost(), then copies up to 13 bytes into g_netSessionConfig.mapName (0x313f2c).

#include "retail_strings.h"

struct NetSessionConfig {
    unsigned int flags;     // +0x00 (0x313f28)
    char mapName[13];        // +0x04 (0x313f2c)
};

extern "C" {
#ifndef DR_PORT_NATIVE
__declspec(dllimport) char *__cdecl strncpy(char *dst, const char *src, unsigned int count);
#endif

extern NetSessionConfig g_netSessionConfig;                // 0x313f28
extern const char g_netSessionSourcePath[];                // 0x210b6c
extern const char g_netSessionConsoleIsHostAssert[];       // 0x210a9c

int __fastcall NetSession_ConsoleIsHost(void);             // 0x191d00
void __fastcall Game_Assert(int line, const char *file, const char *expr); // 0x28740

void __fastcall NetSession_SetMapName(const char *mapName) {
    if (!NetSession_ConsoleIsHost()) {
        DR_ASSERT_AT(2132, g_netSessionSourcePath, g_netSessionConsoleIsHostAssert,
                     "NET_SESSION_console_ishost()");
    }
    strncpy(g_netSessionConfig.mapName, mapName, 13);
}
}
