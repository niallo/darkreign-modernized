/*
 * Recovery of 0x468a0 (27 B, [0x468a0, 0x468bb))
 * Queue symbol: _Tactics_SaveActiveNetScan
 */

#include "retail_strings.h"

extern "C" {
    extern const char g_tacticsProfilePath[];
    extern const char g_strMultiPlayer[];
    extern const char g_strActiveNetScan[];
    extern const char g_strOne[];
    __declspec(dllimport) int __stdcall WritePrivateProfileStringA(
        const char *lpAppName,
        const char *lpKeyName,
        const char *lpString,
        const char *lpFileName);
}

extern "C" void __cdecl Tactics_SaveActiveNetScan(void) {
    WritePrivateProfileStringA(
        DR_STR(g_strMultiPlayer, "MultiPlayer"),
        DR_STR(g_strActiveNetScan, "ActiveNetScan"),
        DR_STR(g_strOne, "1"),
        g_tacticsProfilePath);
}
