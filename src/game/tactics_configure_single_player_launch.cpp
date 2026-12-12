// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x188450, 0x188483).
// Configures default single-player launch fields in headerSettings.
#include "header_settings.h"

extern "C" {
extern SaveHeaderSettings headerSettings;
extern int g_tacticsLaunchDefaultsConfigured;
extern int g_tacticsLaunchSelectionActive;

void __fastcall Tactics_ConfigureSinglePlayerLaunch()
{
    headerSettings.gameType = 0xee;
    headerSettings.missionWon = 0;
    headerSettings.requestedScreen = 7;
    headerSettings.currentScreen = 7;
    g_tacticsLaunchDefaultsConfigured = 1;
    g_tacticsLaunchSelectionActive = 1;
}
}
