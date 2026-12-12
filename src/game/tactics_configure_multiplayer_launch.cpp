// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x188490, 0x1884c3) (51 bytes).
// Former queue symbol: @provisional_sub_188490@0.
// Configures default multiplayer/network launch fields in headerSettings
// (sibling of Tactics_ConfigureSinglePlayerLaunch at RVA 0x188450, which sets
// gameType = 0xee; called from Tactics_ProcessCommandLine network launch paths).

#include "header_settings.h"

extern "C" {
extern SaveHeaderSettings headerSettings;
extern int g_tacticsLaunchDefaultsConfigured;
extern int g_tacticsLaunchSelectionActive;

void __fastcall Tactics_ConfigureMultiplayerLaunch()
{
    headerSettings.gameType = 0xec;
    headerSettings.missionWon = 0;
    headerSettings.requestedScreen = 7;
    headerSettings.currentScreen = 7;
    g_tacticsLaunchDefaultsConfigured = 1;
    g_tacticsLaunchSelectionActive = 1;
}
}
