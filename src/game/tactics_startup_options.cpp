// GOG 2.1.0.46 DKREIGN.EXE RVA 0x45c60 (1915 bytes): @Tactics_ReadStartupOptions@0
// Independent reconstruction from decoded retail control flow under vc42-squad.
#include "win32_shims/windows.h"
#include "win32_shims/direct.h"
#include <string.h>
#include "game_error.h"

extern "C" {
extern char g_tacticsProfilePath[256];
extern const char g_tacticsProfileEmpty[];

extern int g_tacticsSoundCache;
extern char g_igiDirectory[13];

extern unsigned char g_recordOrders;
extern char g_recordOrderPath[260];
extern void *g_recordOrderFile;

extern unsigned char g_playBackOrders;
extern char g_playBackOrderPath[260];
extern void *g_playBackOrderFile;
extern unsigned g_playBackOrderWord;

extern int g_orderSkip;
extern unsigned char g_enableDigitalAudio;
extern unsigned char g_enableCdAudio;
extern unsigned char g_enableFsmMessages;

extern int g_debugCdOverride;
extern int g_hasExpansionCd;
extern int g_hasOriginalCd;
extern int g_hasAnyCd;

extern char g_homeDirectory[260];
extern char g_gameDirectory[260];
extern char g_graphicsPath[260];
extern char g_scenarioRoot[260];
extern char g_aiDirectory[260];
extern char g_tacticsWorkingDirectory[260];
extern char g_saveDirectory[260];
extern char g_runLoadingRoot[260];
extern char g_localDirectory[260];
extern char g_originalTextPath[260];
extern char g_expansionFilePath[260];
extern const char *g_defaultTextDirectory;
extern char g_soundEffectsDirectory[260];
extern char g_tempDirectory[260];

extern char g_animationFile[13];
extern char g_buildFile[13];
extern char g_damageFile[13];
extern char g_terrainEffectsFile[13];
extern char g_overlayFile[13];
extern char g_overlayEffectsFile[13];
extern char g_unitsFile[13];
extern char g_weaponFile[13];
extern char g_generalFile[13];
extern char g_stringFile[13];
extern char g_expansionStringFile[13];

char *__fastcall String_CopyBounded(char *, const char *, unsigned);
void *__fastcall Game_FOpen(const char *, const char *);
unsigned __fastcall File_ReadDword(void *);
void __fastcall Path_JoinParts(char *, const char *, const char *, const char *, const char *, const char *);
void __fastcall Scenario_SetDirectoryKind(int);
void __fastcall Tactics_SetScenarioPaths(const char *);
}

extern "C" const char startupDefaultGame[] = "tactics";
extern "C" const char startupGameKey[] = "GameName";
extern "C" const char startupGameSection[] = "EngineSetup";

extern "C" const char startupDefaultHome[] = ".";
extern "C" const char startupHomeKey[] = "HomeDir";
extern "C" const char startupHomeSection[] = "EngineSetup";

extern "C" const char startupSoundKey[] = "SoundCache";
extern "C" const char startupSoundSection[] = "EngineSetup";

extern "C" const char startupDefaultScenario[] = "default";
extern "C" const char startupScenarioKey[] = "Scenario";
extern "C" const char startupScenarioSection[] = "EngineSetup";

extern "C" const char startupDefaultIgi[] = "igi";
extern "C" const char startupIgiKey[] = "IGIDir";
extern "C" const char startupIgiSection[] = "EngineSetup";

extern "C" const char startupRecordFlagKey[] = "EnableOrderRecording";
extern "C" const char startupRecordFlagSection[] = "EngineSetup";
extern "C" const char startupDefaultRecordFile[] = "orders.rec";
extern "C" const char startupRecordFileKey[] = "OrderRecording";
extern "C" const char startupRecordFileSection[] = "EngineSetup";
extern "C" const char startupRecordMode[] = "wb";

extern "C" const char startupPlaybackFlagKey[] = "EnableOrderPlayBack";
extern "C" const char startupPlaybackFlagSection[] = "EngineSetup";
extern "C" const char startupDefaultPlaybackFile[] = "orders.rec";
extern "C" const char startupPlaybackFileKey[] = "OrderPlayBack";
extern "C" const char startupPlaybackFileSection[] = "EngineSetup";
extern "C" const char startupPlaybackMode[] = "rb";

extern "C" const char startupOrderSkipKey[] = "OrderSkip";
extern "C" const char startupOrderSkipSection[] = "EngineSetup";

extern "C" const char startupDigAudioKey[] = "EnableDigAudio";
extern "C" const char startupDigAudioSection[] = "EngineSetup";

extern "C" const char startupCdAudioKey[] = "EnableCDAudio";
extern "C" const char startupCdAudioSection[] = "EngineSetup";

extern "C" const char startupFsmMessagesKey[] = "EnableFSMMessages";
extern "C" const char startupFsmMessagesSection[] = "EngineSetup";

extern "C" const char startupDefaultDebugCd[] = "Expansion";
extern "C" const char startupDebugCdKey[] = "DebugCD";
extern "C" const char startupDebugCdSection[] = "EngineSetup";
extern "C" const char startupDebugCdExpansion[] = "Expansion";
extern "C" const char startupDebugCdOriginal[] = "Origional";
extern "C" const char startupDebugCdNone[] = "None";
extern "C" const char startupDebugCdCheck[] = "Check";
extern "C" const char startupDebugCdErrorFile[] = "D:\\Dev\\Projects\\DarkReign\\Tftact.c";
extern "C" const char startupDebugCdError[] = "Invalid CD Check [%s] : Expected Expansion, Origional, None, Check";

extern "C" const char startupHomeExt[] = "";
extern "C" const char startupHomeName[] = "";
extern "C" const char startupHomeSecond[] = "";
extern "C" const char startupHomeFirst[] = "";

extern "C" const char startupGameExt[] = "";
extern "C" const char startupGameFile[] = "";
extern "C" const char startupGameSecond[] = "";

extern "C" const char startupGraphicsExt[] = "";
extern "C" const char startupGraphicsName[] = "";
extern "C" const char startupGraphicsSecond[] = "graphics";

extern "C" const char startupScenarioExt[] = "";
extern "C" const char startupScenarioName[] = "";
extern "C" const char startupScenarioSecond[] = "";
extern "C" const char startupScenarioFirst[] = "scenario";

extern "C" const char startupAiExt[] = "";
extern "C" const char startupAiName[] = "";
extern "C" const char startupAiSecond[] = "";
extern "C" const char startupAiFirst[] = "aip";

extern "C" const char startupSaveExt[] = "";
extern "C" const char startupSaveName[] = "";
extern "C" const char startupSaveSecond[] = "";
extern "C" const char startupSaveFirst[] = "save";

extern "C" const char startupInterfaceExt[] = "";
extern "C" const char startupInterfaceName[] = "";
extern "C" const char startupInterfaceSecond[] = "";
extern "C" const char startupInterfaceFirst[] = "intface";

extern "C" const char startupLocalExt[] = "";
extern "C" const char startupLocalName[] = "";
extern "C" const char startupLocalSecond[] = "";
extern "C" const char startupLocalFirst[] = "local";

// Note: binding names for the default-text Path_JoinParts arguments reflect
// config/bindings.json (startupDefaultTextExt holds "deftxt", passed as first).
extern "C" const char startupDefaultTextFirst[] = "";
extern "C" const char startupDefaultTextSecond[] = "";
extern "C" const char startupDefaultTextName[] = "";
extern "C" const char startupDefaultTextExt[] = "deftxt";

extern "C" const char startupExpansionTextExt[] = "";
extern "C" const char startupExpansionTextName[] = "";
extern "C" const char startupExpansionTextSecond[] = "";
extern "C" const char startupExpansionTextFirst[] = "deftxtEx";

extern "C" const char startupSoundEffectsExt[] = "";
extern "C" const char startupSoundEffectsName[] = "";
extern "C" const char startupSoundEffectsSecond[] = "";
extern "C" const char startupSoundEffectsFirst[] = "sndfx";

extern "C" const char startupTempExt[] = "";
extern "C" const char startupTempName[] = "";
extern "C" const char startupTempSecond[] = "";
extern "C" const char startupTempFirst[] = "temp";

extern "C" const char startupDefaultAnimationFile[] = "animate.txt";
extern "C" const char startupDefaultBuildFile[] = "build.txt";
extern "C" const char startupDefaultDamageFile[] = "damage.txt";
extern "C" const char startupDefaultTerrainEffectsFile[] = "trneff.txt";
extern "C" const char startupDefaultOverlayFile[] = "overlay.txt";
extern "C" const char startupDefaultOverlayEffectsFile[] = "ovleff.txt";
extern "C" const char startupDefaultUnitsFile[] = "units.txt";
extern "C" const char startupDefaultWeaponFile[] = "weapon.txt";
extern "C" const char startupDefaultGeneralFile[] = "general.txt";
extern "C" const char startupDefaultStringFile[] = "mlstring.cfg";
extern "C" const char startupDefaultExpansionStringFile[] = "mlstrnex.cfg";

static inline void readStartupString(const char *section, const char *key,
                                     const char *fallback, char *destination,
                                     unsigned capacity) {
    if (!GetPrivateProfileStringA(section, key, g_tacticsProfileEmpty,
                                  destination, capacity, g_tacticsProfilePath)) {
        String_CopyBounded(destination, fallback, capacity);
    }
}

static inline int readStartupInt(const char *section, const char *key,
                                 int fallback, int low, int high) {
    int value = GetPrivateProfileIntA(section, key, fallback, g_tacticsProfilePath);
    if (value < low)
        return low;
    if (value <= high)
        high = value;
    return high;
}

extern "C" void __fastcall Tactics_ReadStartupOptions() {
    char debugCd[80];
    char gameName[64];
    char scenario[64];
    char homeDir[64];

    readStartupString(startupGameSection, startupGameKey, startupDefaultGame,
                      gameName, sizeof(gameName));
    readStartupString(startupHomeSection, startupHomeKey, startupDefaultHome,
                      homeDir, sizeof(homeDir));
    g_tacticsSoundCache = readStartupInt(startupSoundSection, startupSoundKey,
                                         256, 0, 0x7fffffff);
    readStartupString(startupScenarioSection, startupScenarioKey, startupDefaultScenario,
                      scenario, sizeof(scenario));
    readStartupString(startupIgiSection, startupIgiKey, startupDefaultIgi,
                      g_igiDirectory, sizeof(g_igiDirectory));

    g_recordOrders = (unsigned char)readStartupInt(startupRecordFlagSection,
                                                   startupRecordFlagKey, 0, 0, 1);
    if (g_recordOrders) {
        readStartupString(startupRecordFileSection, startupRecordFileKey,
                          startupDefaultRecordFile, g_recordOrderPath,
                          sizeof(g_recordOrderPath));
        g_recordOrderFile = Game_FOpen(g_recordOrderPath, startupRecordMode);
        if (!g_recordOrderFile) {
            g_recordOrders = 0;
        }
    }

    g_playBackOrders = (unsigned char)readStartupInt(startupPlaybackFlagSection,
                                                     startupPlaybackFlagKey, 0, 0, 1);
    if (g_playBackOrders) {
        readStartupString(startupPlaybackFileSection, startupPlaybackFileKey,
                          startupDefaultPlaybackFile, g_playBackOrderPath,
                          sizeof(g_playBackOrderPath));
        g_playBackOrderFile = Game_FOpen(g_playBackOrderPath, startupPlaybackMode);
        if (!g_playBackOrderFile) {
            g_playBackOrders = 0;
            g_playBackOrderWord = File_ReadDword(g_playBackOrderFile);
        }
    }

    g_orderSkip = readStartupInt(startupOrderSkipSection, startupOrderSkipKey,
                                 0, 0, 0x7fffffff);
    g_enableDigitalAudio = (unsigned char)readStartupInt(startupDigAudioSection,
                                                         startupDigAudioKey, 1, 0, 1);
    g_enableCdAudio = (unsigned char)readStartupInt(startupCdAudioSection,
                                                    startupCdAudioKey, 1, 0, 1);
    g_enableFsmMessages = (unsigned char)readStartupInt(startupFsmMessagesSection,
                                                        startupFsmMessagesKey, 0, 0, 1);

    readStartupString(startupDebugCdSection, startupDebugCdKey, startupDefaultDebugCd,
                      debugCd, sizeof(debugCd));
    if (!memcmp(startupDebugCdExpansion, debugCd, sizeof(startupDebugCdExpansion))) {
        g_hasOriginalCd = 0;
        g_debugCdOverride = 1;
        g_hasExpansionCd = 1;
        g_hasAnyCd = 1;
    } else if (!memcmp(startupDebugCdOriginal, debugCd, sizeof(startupDebugCdOriginal))) {
        g_hasExpansionCd = 0;
        g_debugCdOverride = 1;
        g_hasOriginalCd = 1;
        g_hasAnyCd = 1;
    } else if (!memcmp(startupDebugCdNone, debugCd, sizeof(startupDebugCdNone))) {
        g_debugCdOverride = 1;
        g_hasExpansionCd = 0;
        g_hasOriginalCd = 0;
        g_hasAnyCd = 0;
    } else if (!memcmp(startupDebugCdCheck, debugCd, sizeof(startupDebugCdCheck))) {
        g_debugCdOverride = 0;
        g_hasExpansionCd = 0;
        g_hasOriginalCd = 0;
        g_hasAnyCd = 0;
    } else {
        g_errorFile = startupDebugCdErrorFile;
        g_errorLine = 483;
        Game_Error(2, startupDebugCdError, debugCd);
    }

    Path_JoinParts(g_homeDirectory, homeDir, startupHomeFirst, startupHomeSecond,
                   startupHomeName, startupHomeExt);
    Path_JoinParts(g_gameDirectory, g_homeDirectory, gameName, startupGameSecond,
                   startupGameFile, startupGameExt);
    Path_JoinParts(g_graphicsPath, g_homeDirectory, gameName, startupGraphicsSecond,
                   startupGraphicsName, startupGraphicsExt);
    Path_JoinParts(g_scenarioRoot, g_gameDirectory, startupScenarioFirst,
                   startupScenarioSecond, startupScenarioName, startupScenarioExt);
    Path_JoinParts(g_aiDirectory, g_gameDirectory, startupAiFirst, startupAiSecond,
                   startupAiName, startupAiExt);
    Path_JoinParts(g_saveDirectory, g_tacticsWorkingDirectory, startupSaveFirst,
                   startupSaveSecond, startupSaveName, startupSaveExt);
    Path_JoinParts(g_runLoadingRoot, g_graphicsPath, startupInterfaceFirst,
                   startupInterfaceSecond, startupInterfaceName, startupInterfaceExt);
    Path_JoinParts(g_localDirectory, g_gameDirectory, startupLocalFirst,
                   startupLocalSecond, startupLocalName, startupLocalExt);
    Path_JoinParts(g_originalTextPath, g_gameDirectory, startupDefaultTextExt,
                   startupDefaultTextName, startupDefaultTextSecond, startupDefaultTextFirst);
    Path_JoinParts(g_expansionFilePath, g_gameDirectory, startupExpansionTextFirst,
                   startupExpansionTextSecond, startupExpansionTextName, startupExpansionTextExt);
    g_defaultTextDirectory = 0;
    Path_JoinParts(g_soundEffectsDirectory, g_gameDirectory, startupSoundEffectsFirst,
                   startupSoundEffectsSecond, startupSoundEffectsName, startupSoundEffectsExt);
    Path_JoinParts(g_tempDirectory, g_gameDirectory, startupTempFirst, startupTempSecond,
                   startupTempName, startupTempExt);

    _mkdir(g_saveDirectory);
    Scenario_SetDirectoryKind(1);
    Tactics_SetScenarioPaths(scenario);

    memcpy(g_animationFile, startupDefaultAnimationFile, sizeof(startupDefaultAnimationFile));
    memcpy(g_buildFile, startupDefaultBuildFile, sizeof(startupDefaultBuildFile));
    memcpy(g_damageFile, startupDefaultDamageFile, sizeof(startupDefaultDamageFile));
    memcpy(g_terrainEffectsFile, startupDefaultTerrainEffectsFile, sizeof(startupDefaultTerrainEffectsFile));
    memcpy(g_overlayFile, startupDefaultOverlayFile, sizeof(startupDefaultOverlayFile));
    memcpy(g_overlayEffectsFile, startupDefaultOverlayEffectsFile, sizeof(startupDefaultOverlayEffectsFile));
    memcpy(g_unitsFile, startupDefaultUnitsFile, sizeof(startupDefaultUnitsFile));
    memcpy(g_weaponFile, startupDefaultWeaponFile, sizeof(startupDefaultWeaponFile));
    memcpy(g_generalFile, startupDefaultGeneralFile, sizeof(startupDefaultGeneralFile));
    memcpy(g_stringFile, startupDefaultStringFile, sizeof(startupDefaultStringFile));
    memcpy(g_expansionStringFile, startupDefaultExpansionStringFile, sizeof(startupDefaultExpansionStringFile));
}
