// Clean-room reconstruction of _Tactics_Run from GOG 2.1.0.46 DKREIGN.EXE
// RVA [0xfaf0, 0xffd9), size 1257 bytes, compiler profile vc42-squad.
// Source file clue: D:\Dev\Projects\DarkReign\Tactics.c (lines 410, 414, 415, 2186).

#include "game_error.h"
#include "header_settings.h"
#include "game_report.h"
#include "retail_strings.h"
#include <string.h>

extern "C" {
extern SaveHeader g_saveHeader;
void dr_restore_skirmish(const SaveHeader *header);

// Existing claimed callees (reusing canonical names from config/claims.json).
int __fastcall provisional_sub_d040();                        // RVA 0xd040 (Media_DetectCdLogged)
void __fastcall InitBaseSystem();                             // RVA 0xdeb0
void __fastcall CloseBaseSystem();                            // RVA 0xe220
void __fastcall Tactics_InitCommonGameSystems();              // RVA 0xe450
void __fastcall Tactics_ShutdownGame();                       // RVA 0xe5b0
void __fastcall provisional_Tactics_c_routine_at_0xef60();    // RVA 0xef60
void __fastcall provisional_sub_efe0();                       // RVA 0xefe0
void __fastcall Tactics_SetScenarioPaths(const char *name);   // RVA 0x102c0
unsigned __fastcall Sound_GetCdTrackCount();                  // RVA 0x33e00
unsigned __fastcall Sound_PlayCdTrack(unsigned track);        // RVA 0x33e90
unsigned char __fastcall Sound_HasRedbook();                  // RVA 0x345d0
void __fastcall Path_JoinParts(char *destination, const char *root, const char *first,
                               const char *second, const char *name, const char *extension); // RVA 0x3f730
unsigned __fastcall Pcx_ShowFullscreen(const char *root, const char *name); // RVA 0x71d10
unsigned __fastcall Mouse_SetCursorVisible(unsigned visible); // RVA 0x86db0
int __fastcall Save_LoadGame(const char *path, int flags);   // RVA 0x8f960
int __fastcall Save_GetHeaderDirectory();                     // RVA 0x90170
const char *__fastcall Save_GetHeaderName();                  // RVA 0x90180
int __fastcall Save_GetDeferredLoadMask();                    // RVA 0x90190
const char *__fastcall Save_GetLastPath();                    // RVA 0x901a0
unsigned __fastcall Random_NextClockSeeded(unsigned limit);   // RVA 0x946d0
void __fastcall MapEditor_Run();                              // RVA 0xdcd00
void __fastcall MultiMenu_Run();                              // RVA 0x124f10
void __fastcall Tactics_ClearLaunchDefaultsConfigured();      // RVA 0x186e30
void __fastcall Shell_RunMainLoop();                          // RVA 0x187140
int __fastcall NetSession_IsActive();                         // RVA 0x18d400

// Existing bound globals (reusing canonical names from config/bindings.json).
extern const char g_scenarioKindNames[4][13];                 // RVA 0x1b20c8
extern char g_scenarioNoKindExtension[];                      // RVA 0x1c54f4
extern char g_scenarioNoKindName[];                           // RVA 0x1c54f8
extern char g_scenarioNoKindSecond[];                         // RVA 0x1c54fc
extern char g_mode2SuccessFile[];                             // RVA 0x1c56d4
extern char g_mode2SuccessMessage[];                          // RVA 0x1c56f8
extern char g_mode2UnavailableFile[];                         // RVA 0x1c5714
extern char g_mode2UnavailableMessage[];                      // RVA 0x1c5738
extern char g_mode2ErrorFile[];                               // RVA 0x1c575c
extern char g_mode2ErrorMessage[];                            // RVA 0x1c5780
extern char g_runLoadingPcx[];                                // RVA 0x1c63e4
extern char g_runExitFile[];                                  // RVA 0x1c63f4
extern char g_runExitMessage[];                               // RVA 0x1c6418
extern char g_scenarioNoDirectoryExtension[];                 // RVA 0x1c6624
extern char g_scenarioNoDirectoryName[];                      // RVA 0x1c6628
extern char g_scenarioNoDirectorySecond[];                    // RVA 0x1c662c
extern char g_scenarioDescriptorExtension[];                  // RVA 0x1c6630
extern char g_scenarioNoDescriptorSecond[];                   // RVA 0x1c6638
extern char g_scenarioNoDescriptorFirst[];                    // RVA 0x1c663c
extern char g_scenarioMapExtension[];                         // RVA 0x1c6640
extern char g_scenarioNoMapSecond[];                          // RVA 0x1c6648
extern char g_scenarioNoMapFirst[];                           // RVA 0x1c664c
extern char g_scenarioMinimapExtension[];                     // RVA 0x1c6650
extern char g_scenarioMinimapName[];                          // RVA 0x1c6654
extern char g_scenarioNoMinimapSecond[];                      // RVA 0x1c665c
extern char g_scenarioNoMinimapFirst[];                       // RVA 0x1c6660

extern int g_hasExpansionCd;                                  // RVA 0x34d6f8
extern int g_hasOriginalCd;                                   // RVA 0x34d6fc
extern int g_runFlag;                                         // RVA 0x34d714
extern char g_scenarioTypeDirectory[260];                     // RVA 0x34e0f8
extern char g_scenarioRoot[260];                              // RVA 0x34e1fc
extern char g_runLoadingRoot[260];                        // RVA 0x34e404
extern int g_runMode;                                         // RVA 0x34e60c
extern int g_scenarioDirectoryKind;                           // RVA 0x34e714
extern char g_scenarioBaseName[260];                          // RVA 0x34e718
extern char g_scenarioDirectory[260];                         // RVA 0x34e81c
extern char g_scenarioDescriptorPath[260];                    // RVA 0x34e920
extern char g_scenarioMapPath[260];                           // RVA 0x34ea24
extern char g_scenarioMinimapPath[260];                       // RVA 0x34eb28
extern unsigned char g_runSkipFrontend0;                      // RVA 0x34f160

static inline void showLoadingScreenIfNeeded() {
    Mouse_SetCursorVisible(0);
    if (g_runMode == 2 || g_runMode == 7) {
        if (Sound_HasRedbook()) {
            Sound_PlayCdTrack(Random_NextClockSeeded(Sound_GetCdTrackCount()) + 2);
        }
        Pcx_ShowFullscreen(g_runLoadingRoot, DR_STR(g_runLoadingPcx, "loadgame.pcx"));
    }
}

static inline int checkLaunchMedia() {
    int media = provisional_sub_d040();
    if (media == 1 && g_hasOriginalCd) {
        return 1;
    }
    if (media == 2 && g_hasExpansionCd) {
        return 1;
    }
    return 0;
}

static inline void enforceLaunchCd() {
    if (checkLaunchMedia()) {
        g_reportFile = DR_STR(g_mode2SuccessFile, "D:\\Dev\\Projects\\DarkReign\\Tactics.c");
        g_reportLine = 410;
        Game_Report(4, DR_STR(g_mode2SuccessMessage, "ENFORCE: Launch CD found"));
    } else {
        g_reportFile = DR_STR(g_mode2UnavailableFile, "D:\\Dev\\Projects\\DarkReign\\Tactics.c");
        g_reportLine = 414;
        Game_Report(4, DR_STR(g_mode2UnavailableMessage, "ENFORCE: Launch CD **NOT** found"));
        g_errorFile = DR_STR(g_mode2ErrorFile, "D:\\Dev\\Projects\\DarkReign\\Tactics.c");
        g_errorLine = 415;
        Game_Error(4, DR_STR(g_mode2ErrorMessage, "Please insert the original launch cd"));
    }
}

static inline void setScenarioDirectoryKindInline(int kind) {
    char saved[260];

    g_scenarioDirectoryKind = kind;
    strcpy(saved, g_scenarioBaseName);
    Path_JoinParts(g_scenarioTypeDirectory, g_scenarioRoot, g_scenarioKindNames[kind],
                   g_scenarioNoKindSecond, g_scenarioNoKindName, g_scenarioNoKindExtension);
    Tactics_SetScenarioPaths(saved);
}

static inline void setScenarioPathsInline(const char *scenarioName) {
    strcpy(g_scenarioBaseName, scenarioName);
    Path_JoinParts(g_scenarioDirectory, g_scenarioTypeDirectory, g_scenarioBaseName,
                   g_scenarioNoDirectorySecond, g_scenarioNoDirectoryName, g_scenarioNoDirectoryExtension);
    Path_JoinParts(g_scenarioDescriptorPath, g_scenarioDirectory, g_scenarioNoDescriptorFirst,
                   g_scenarioNoDescriptorSecond, g_scenarioBaseName,
                   DR_STR(g_scenarioDescriptorExtension, ".scn"));
    Path_JoinParts(g_scenarioMapPath, g_scenarioDirectory, g_scenarioNoMapFirst,
                   g_scenarioNoMapSecond, g_scenarioBaseName,
                   DR_STR(g_scenarioMapExtension, ".map"));
    Path_JoinParts(g_scenarioMinimapPath, g_scenarioDirectory, g_scenarioNoMinimapFirst,
                   g_scenarioNoMinimapSecond, DR_STR(g_scenarioMinimapName, "tactics"),
                   DR_STR(g_scenarioMinimapExtension, ".mm"));
}

int __cdecl Tactics_Run() {
    InitBaseSystem();
    showLoadingScreenIfNeeded();
    provisional_Tactics_c_routine_at_0xef60();

    while (g_runMode != 6) {
        switch (g_runMode) {
        case 0:
            g_runFlag = 1;
            if (!g_runSkipFrontend0) {
                provisional_Tactics_c_routine_at_0xef60();
                Shell_RunMainLoop();
            } else {
                g_runMode = 6;
            }
            showLoadingScreenIfNeeded();
            break;

        case 1:
            g_runFlag = 0;
            provisional_Tactics_c_routine_at_0xef60();
            MultiMenu_Run();
            showLoadingScreenIfNeeded();
            if (g_runMode == 0) {
                Tactics_ClearLaunchDefaultsConfigured();
            }
            break;

        case 2:
            if (!NetSession_IsActive()) {
                enforceLaunchCd();
            }
            Tactics_InitCommonGameSystems();
            provisional_sub_efe0();
            showLoadingScreenIfNeeded();
            Tactics_ShutdownGame();
            break;

        case 5:
            g_runFlag = 1;
            enforceLaunchCd();
            provisional_Tactics_c_routine_at_0xef60();
            Tactics_InitCommonGameSystems();
            MapEditor_Run();
            showLoadingScreenIfNeeded();
            Tactics_ShutdownGame();
            break;

        case 7:
            g_runFlag = 1;
            if (!Save_GetDeferredLoadMask() && Save_LoadGame(Save_GetLastPath(), 0) != 2) {
                g_runMode = 0;
                break;
            }
            // Common initialization selects the original or expansion tech tree
            // from the scenario name, which may still refer to the previous game.
            setScenarioDirectoryKindInline(Save_GetHeaderDirectory());
            setScenarioPathsInline(Save_GetHeaderName());
            Tactics_InitCommonGameSystems();
            dr_restore_skirmish(&g_saveHeader);
            provisional_sub_efe0();
            showLoadingScreenIfNeeded();
            Tactics_ShutdownGame();
            break;
        }
    }

    CloseBaseSystem();
    g_reportFile = DR_STR(g_runExitFile, "D:\\Dev\\Projects\\DarkReign\\Tactics.c");
    g_reportLine = 2186;
    Game_Report(4, DR_STR(g_runExitMessage, "Standard exit point"));
    return 0;
}

} // extern "C"
