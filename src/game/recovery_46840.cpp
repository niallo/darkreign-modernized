// Retail RVA: 0x46840 (23 B, [0x46840, 0x46857))
// Profile: vc42-squad
// Binding: @Config_WritePlayerName@4

#include "retail_strings.h"

extern "C" {
extern char g_tacticsProfilePath[];
extern char g_configKeyPlayerName[];
extern char g_configSectionMultiPlayer[];

__declspec(dllimport) int __stdcall WritePrivateProfileStringA(
    const char *appName,
    const char *keyName,
    const char *value,
    const char *fileName);

int __fastcall Config_WritePlayerName(const char *playerName) {
    return WritePrivateProfileStringA(
        DR_STR(g_configSectionMultiPlayer, "MultiPlayer"),
        DR_STR(g_configKeyPlayerName, "PlayerName"),
        playerName,
        g_tacticsProfilePath);
}
}
