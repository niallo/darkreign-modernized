// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA 0x46880..0x4689b (27 bytes).
// Source unit: Tactics.c (queue symbol: sub_46880, adjacent to @Tactics_WriteActiveNetServer@4 at 0x46860).
// Semantic name: Tactics_DisableActiveNetScan (original symbol name unresolved).
// Caller: 0x5780b3 calls this right after Tactics_WriteActiveNetServer(serverName)
// and ignores the return value.

#include "retail_strings.h"
#include "win32_shims/windows.h"

extern "C" {
extern char g_tacticsProfilePath[256];               // RVA 0x21a680 (_g_tacticsProfilePath)
extern const char g_tacticsActiveNetScanValue[];     // RVA 0x1d6ee0 ("0")
extern const char g_tacticsActiveNetScanKey[];       // RVA 0x1d6ee4 ("ActiveNetScan")
extern const char g_tacticsActiveNetScanSection[];   // RVA 0x1d6ef4 ("MultiPlayer")
}

extern "C" void __fastcall Tactics_DisableActiveNetScan(void) {
    WritePrivateProfileStringA(
        DR_STR(g_tacticsActiveNetScanSection, "MultiPlayer"),
        DR_STR(g_tacticsActiveNetScanKey, "ActiveNetScan"),
        DR_STR(g_tacticsActiveNetScanValue, "0"),
        g_tacticsProfilePath);
}
