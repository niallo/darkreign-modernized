// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA 0x46780..0x4683b (187 bytes).
// Source unit: Tactics.c (queue symbol: @provisional_sub_46780@0, called by
// CloseBaseSystem at RVA 0xe270 and adjacent to Tactics_WriteActiveNetServer at 0x46860).
// Semantic name: Tactics_SaveUserPreferences (original symbol name unresolved).
// Writes GameSpeed, Brightness, ScrollSpeed, and DigitalVolume under
// [UserPreferences] in g_tacticsProfilePath using _itoa(..., 10) and
// WritePrivateProfileStringA.

#include "retail_strings.h"
#include <stdlib.h>
#include "win32_shims/windows.h"

extern "C" {
extern char g_tacticsProfilePath[256];                    // RVA 0x21a680 (_g_tacticsProfilePath)
extern signed char g_videoPaletteIntensity;               // RVA 0x34f16e (_g_videoPaletteIntensity)
extern int g_gameSpeed;                                   // RVA 0x34f28c (_g_gameSpeed)
extern int g_tacticsDigitalVolume;                        // RVA 0x34f2a8 (_g_tacticsDigitalVolume)
extern unsigned short g_tacticsScrollSpeed;               // RVA 0x34f2ac (_g_tacticsScrollSpeed)

extern const char g_tacticsSaveGameSpeedKey[];            // RVA 0x1d6e38 ("GameSpeed")
extern const char g_tacticsSaveGameSpeedSection[];        // RVA 0x1d6e44 ("UserPreferences")
extern const char g_tacticsSaveBrightnessKey[];           // RVA 0x1d6e54 ("Brightness")
extern const char g_tacticsSaveBrightnessSection[];       // RVA 0x1d6e60 ("UserPreferences")
extern const char g_tacticsSaveScrollSpeedKey[];          // RVA 0x1d6e70 ("ScrollSpeed")
extern const char g_tacticsSaveScrollSpeedSection[];      // RVA 0x1d6e7c ("UserPreferences")
extern const char g_tacticsSaveDigitalVolumeKey[];        // RVA 0x1d6e8c ("DigitalVolume")
extern const char g_tacticsSaveDigitalVolumeSection[];    // RVA 0x1d6e9c ("UserPreferences")
}

extern "C" void __fastcall Tactics_SaveUserPreferences(void) {
    char valueText[20];

    _itoa(g_gameSpeed, valueText, 10);
    WritePrivateProfileStringA(
        DR_STR(g_tacticsSaveGameSpeedSection, "UserPreferences"),
        DR_STR(g_tacticsSaveGameSpeedKey, "GameSpeed"),
        valueText,
        g_tacticsProfilePath);

    _itoa(g_videoPaletteIntensity, valueText, 10);
    WritePrivateProfileStringA(
        DR_STR(g_tacticsSaveBrightnessSection, "UserPreferences"),
        DR_STR(g_tacticsSaveBrightnessKey, "Brightness"),
        valueText,
        g_tacticsProfilePath);

    _itoa(g_tacticsScrollSpeed, valueText, 10);
    WritePrivateProfileStringA(
        DR_STR(g_tacticsSaveScrollSpeedSection, "UserPreferences"),
        DR_STR(g_tacticsSaveScrollSpeedKey, "ScrollSpeed"),
        valueText,
        g_tacticsProfilePath);

    _itoa(g_tacticsDigitalVolume, valueText, 10);
    WritePrivateProfileStringA(
        DR_STR(g_tacticsSaveDigitalVolumeSection, "UserPreferences"),
        DR_STR(g_tacticsSaveDigitalVolumeKey, "DigitalVolume"),
        valueText,
        g_tacticsProfilePath);
}
