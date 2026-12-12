// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA 0x46860..0x46877 (23 bytes).
// Source unit: Tactics.c (queue symbol: sub_46860, adjacent to @Config_WritePlayerName@4 at 0x46840).
// Semantic name: Tactics_WriteActiveNetServer (original symbol name unresolved).
// Caller: 0x5780ae passes a server name string in ECX and ignores the return value.

#include "retail_strings.h"
#include "win32_shims/windows.h"

extern "C" {
extern char g_tacticsProfilePath[256];            // RVA 0x21a680 (_g_tacticsProfilePath)
extern const char g_tacticsActiveNetServerKey[];  // RVA 0x1d6ec4 ("ActiveNetServer")
extern const char g_tacticsActiveNetServerSection[]; // RVA 0x1d6ed4 ("MultiPlayer")
}

extern "C" void __fastcall Tactics_WriteActiveNetServer(const char *serverName) {
    WritePrivateProfileStringA(
        DR_STR(g_tacticsActiveNetServerSection, "MultiPlayer"),
        DR_STR(g_tacticsActiveNetServerKey, "ActiveNetServer"),
        serverName,
        g_tacticsProfilePath);
}
