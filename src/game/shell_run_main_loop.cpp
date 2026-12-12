#include "display_menu.h"
#include "state_views.h"
#include "dr_types.h"
#include <stdio.h>
#include "game_report.h"
#include "retail_strings.h"

// GOG 2.1.0.46 DKREIGN.EXE RVA [0x187140, 0x1883b9), 4729 bytes.
// Original source: D:\Dev\Projects\DarkReign\Shell\shell.c
// Semantic name: Shell_RunMainLoop (legacy placeholder: @provisional_sub_187140@0).

struct ShellSoundState {
    int sampleId;
    int playbackId;
    int volume;
    int active;
};

typedef int (__fastcall *RedWinControlProc)(void *, int, dr_iptr, dr_iptr, dr_iptr, dr_iptr);

extern "C" {
int __fastcall provisional_sub_d100(void);                                     // RVA 0xd100
void __fastcall Sound_StopState(ShellSoundState *sound);                         // RVA 0x33290
int __fastcall Sound_PlayRecord(ShellSoundState *sound, int loopCount);          // RVA 0x33a00
void __fastcall Path_JoinParts(char *out, const char *rootDir,
                               const char *dirName, const char *subDir,
                               const char *fileName, const char *ext);           // RVA 0x3f730
void __fastcall provisional_shell_c_routine_at_0x178520(void);                                  // RVA 0x178520
void __fastcall Shell_SelectMission(int startMission, int endMission);      // RVA 0x179940
void __fastcall Shell_PlayCubeTransition(void);                                  // RVA 0x186000
void __fastcall provisional_shell_c_routine_at_0x186480(void);                                 // RVA 0x186480
void __fastcall Shell_ShutdownResources(void);                                   // RVA 0x186c00
void __fastcall Optical_InitDriveFlags(void);                                    // RVA 0x1884f0
char __fastcall Optical_GetSelectedDrive(void);                                  // RVA 0x188550
int __fastcall Optical_ProbeVolumeLabel(const char *label);                      // RVA 0x1885b0
void __fastcall Redwin_RestorePalette(void);                                     // RVA 0x188960
int __fastcall Redwin_SendMessage(void *control, int msg,
                                  dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);               // RVA 0x188f80
void *__fastcall RedWin_CreateControl(int controlType, int style, void *parent,
                                      int x, int y, int width, int height,
                                      const char *name, RedWinControlProc proc,
                                      dr_iptr param1, dr_iptr param2);                   // RVA 0x18ae70
int __fastcall Redwin_RunModalLoop(void *control);                               // RVA 0x18aff0
void __fastcall RedSmk_PlayMovie(const char *path, int x, int y);                // RVA 0x18b8f0
int __fastcall RedSmk_PlayCenteredMovie(const char *path);                       // RVA 0x18b9d0

// Dialog procedures passed to RedWin_CreateControl
int __fastcall Shell_MainDialogProc(void *, int, dr_iptr, dr_iptr, dr_iptr, dr_iptr);            // RVA 0x17a840
int __fastcall Shell_SinglePlayerDialogProc(void *, int, dr_iptr, dr_iptr, dr_iptr, dr_iptr);    // RVA 0x17b1f0
int __fastcall Shell_CustomGameDialogProc(void *, int, dr_iptr, dr_iptr, dr_iptr, dr_iptr);      // RVA 0x17c140
int __fastcall Shell_LoadSaveDialogProc(void *, int, dr_iptr, dr_iptr, dr_iptr, dr_iptr);        // RVA 0x17cd60
int __fastcall Shell_StatsScreenWindowProc(void *, int, dr_iptr, dr_iptr, dr_iptr, dr_iptr);   // RVA 0x17e000
int __fastcall Shell_TransitionDialogProc(void *, int, dr_iptr, dr_iptr, dr_iptr, dr_iptr);      // RVA 0x17eba0
int __fastcall Shell_MissionsDialogProc(void *, int, dr_iptr, dr_iptr, dr_iptr, dr_iptr);        // RVA 0x17eea0
int __fastcall Shell_OptionsDialogProc(void *, int, dr_iptr, dr_iptr, dr_iptr, dr_iptr);         // RVA 0x17faa0
int __fastcall Shell_StoryDialogProc(void *, int, dr_iptr, dr_iptr, dr_iptr, dr_iptr);           // RVA 0x181100
int __fastcall Shell_TrainingDialogProc(void *, int, dr_iptr, dr_iptr, dr_iptr, dr_iptr);        // RVA 0x1814a0
int __fastcall Shell_DebriefDialogProc(void *, int, dr_iptr, dr_iptr, dr_iptr, dr_iptr);         // RVA 0x181ab0
int __fastcall Shell_BriefingDialogProc(void *, int, dr_iptr, dr_iptr, dr_iptr, dr_iptr);        // RVA 0x182630
int __fastcall Shell_ArchiveDialogProc(void *, int, dr_iptr, dr_iptr, dr_iptr, dr_iptr);         // RVA 0x1836e0
int __fastcall Shell_CreditsDialogProc(void *, int, dr_iptr, dr_iptr, dr_iptr, dr_iptr);         // RVA 0x184120
int __fastcall Shell_ExpansionMissionsDialogProc(void *, int, dr_iptr, dr_iptr, dr_iptr, dr_iptr); // RVA 0x1845b0
int __fastcall Shell_ExpansionBriefingDialogProc(void *, int, dr_iptr, dr_iptr, dr_iptr, dr_iptr); // RVA 0x185250
int __fastcall provisional_shell_c_routine_at_0x1856c0(void *, int, dr_iptr, dr_iptr, dr_iptr, dr_iptr);  // RVA 0x1856c0

// Global state
extern int g_shellCreditsAlternateMode;          // RVA 0x20bfd0
extern int data_20bfd4;          // RVA 0x20bfd4 (_data_20bfd4)
extern int data_20c174;           // RVA 0x20c174 (_data_20c174)
extern int g_tacticsLaunchDefaultsConfigured;    // RVA 0x20c214
extern int g_tacticsLaunchSelectionActive;       // RVA 0x20c218
extern int g_shellFirstEntryDone;                // RVA 0x20c21c
extern int headerSettings;                       // RVA 0x20c220 (current shell screen)

extern const char g_shellSmkExt[];               // RVA 0x20d568 (".smk")
extern const char g_shellEmptySubdir[];          // RVA 0x20d570 ("")
extern const char g_shellDirName[];
extern const char g_shellStrMoviesFmt[];
extern const char g_shellStrCdMoviesFmt[];
extern const char g_shellStrCdData2Fmt[];
extern const char g_shellStrSourcePath[];
extern const char g_shellStrNoCdFound[];
extern const char g_shellStrCdOnDrive[];
extern const char g_shellStrShadowhand[];
extern const char g_shellStrDkreign[];
extern const char g_shellStrEmissions[];
extern const char g_shellStrLoadsave[];
extern const char g_shellStrCdebrief[];
extern const char g_shellStrMissions[];
extern const char g_shellStrTraining[];
extern const char g_shellStrRsoutros[];
extern const char g_shellStrRsoutrox[];
extern const char g_shellStrCubeOut[];
extern const char g_shellStrRshello[];
extern const char g_shellStrRsintro[];
extern const char g_shellStrBriefS[];
extern const char g_shellStrBriefX[];
extern const char g_shellStrBriefI[];
extern const char g_shellStrBriefF[];
extern const char g_shellStrCredits[];
extern const char g_shellStrOptions[];
extern const char g_shellStrArchive[];
extern const char g_shellStrDebrief[];
extern const char g_shellStrReturn[];
extern const char g_shellStrSingle[];
extern const char g_shellStrCustom[];
extern const char g_shellStrBridge[];
extern const char g_shellStrHello[];
extern const char g_shellStrIntro[];
extern const char g_shellStrStory[];
extern const char g_shellStrSegue[];
extern const char g_shellStrOutro[];
extern const char g_shellStrMain[];
              // RVA 0x20d574 ("shell")

extern ShellSoundState g_shellBridgeSound;            // RVA 0x312b38
extern int g_hasExpansionCd;                          // RVA 0x34d6f8
extern int g_hasOriginalCd;                           // RVA 0x34d6fc
extern int g_hasAnyCd;                                // RVA 0x34d700
extern char g_gameDirectory[];                        // RVA 0x34d9d6
extern int g_runMode;                                 // RVA 0x34e60c
extern unsigned char g_disable16BitMovies;            // RVA 0x34f16d
extern int g_tacticsUsePrimarySession;                // RVA 0x34f294
extern ShellSoundState g_shellBridgeTransitionSound;  // RVA 0x367d40
}

static inline void Shell_PlayMovieWithCdFallback(const char *movieName) {
    char path[260];
    sprintf(path, DR_STR(g_shellStrMoviesFmt, "%s\\movies\\%s.smk"), g_gameDirectory, movieName);
    if (!RedSmk_PlayCenteredMovie(path)) {
        Optical_InitDriveFlags();
        if (g_hasOriginalCd) {
            if (Optical_ProbeVolumeLabel(DR_STR(g_shellStrDkreign, "Dkreign"))) {
                sprintf(path, DR_STR(g_shellStrCdMoviesFmt, "%c:\\install\\data\\dark\\movies\\%s.smk"),
                        (unsigned char)Optical_GetSelectedDrive(), movieName);
                RedSmk_PlayCenteredMovie(path);
            }
        } else if (g_hasExpansionCd) {
            if (Optical_ProbeVolumeLabel(DR_STR(g_shellStrShadowhand, "Shadowhand"))) {
                sprintf(path, DR_STR(g_shellStrCdData2Fmt, "%c:\\install\\data2\\%s.smk"),
                        (unsigned char)Optical_GetSelectedDrive(), movieName);
                RedSmk_PlayCenteredMovie(path);
            }
        }
    }
}

static inline void Shell_PlayShellMovie(const char *movieName) {
    char path[256];
    Path_JoinParts(path, g_gameDirectory,
                   DR_STR(g_shellDirName, "shell"),
                   DR_STR(g_shellEmptySubdir, ""),
                   movieName,
                   DR_STR(g_shellSmkExt, ".smk"));
    RedSmk_PlayMovie(path, 0, 0);
}

extern "C" void __fastcall Shell_RunMainLoop(void) {
    void *activeDialog = 0;

    if (!g_shellFirstEntryDone) {
        provisional_shell_c_routine_at_0x178520();
        Optical_InitDriveFlags();
        if (!Optical_ProbeVolumeLabel(DR_STR(g_shellStrDkreign, "Dkreign"))) {
            g_reportFile = DR_STR(g_shellStrSourcePath, "D:\\Dev\\Projects\\DarkReign\\Shell\\shell.c");
            g_reportLine = 0x17c3;
            Game_Report(0x200, DR_STR(g_shellStrNoCdFound, "Couldn't find the Dark Reign CD on first look!"));
        } else {
            g_reportFile = DR_STR(g_shellStrSourcePath, "D:\\Dev\\Projects\\DarkReign\\Shell\\shell.c");
            g_reportLine = 0x17c9;
            Game_Report(0x200, DR_STR(g_shellStrCdOnDrive, "Dark Reign CD on drive %c!"),
                        (unsigned char)Optical_GetSelectedDrive());
        }
        g_shellFirstEntryDone = 1;
    }

    provisional_shell_c_routine_at_0x186480();
    g_shellPendingTransition = 0;

    if (!g_tacticsLaunchDefaultsConfigured) {
        g_shellMode = 0xea;
        if (!g_tacticsLaunchSelectionActive) {
            headerSettings = 1;
            g_shellNextScreen = 1;
            g_tacticsLaunchSelectionActive = 1;
        } else {
            headerSettings = 3;
            g_shellNextScreen = 3;
        }
        g_shellPreviousScreen = 3;
        g_tacticsLaunchDefaultsConfigured = 1;
    }

    for (;;) {
        if (g_shellNextScreen != 5 || !g_hasAnyCd || provisional_sub_d100()) {
            g_shellPreviousScreen = headerSettings;
            headerSettings = g_shellNextScreen;
            g_shellNextScreen = 0;
        }

        switch (headerSettings) {
        case 0xf3:
            g_shellNextScreen = dr_display_shell();
            break;
        case 1:
            if (g_disable16BitMovies) {
                activeDialog = RedWin_CreateControl(
                    0x4449414c, 0, 0, 0, 0, 640, 480,
                    DR_STR(g_shellStrReturn, "return"), Shell_TransitionDialogProc, 2, 1);
            }
            g_shellNextScreen = 2;
            break;

        case 2:
            Sound_StopState(&g_shellBridgeTransitionSound);
            Sound_StopState(&g_shellBridgeSound);
            if (g_hasExpansionCd) {
                Shell_PlayMovieWithCdFallback(DR_STR(g_shellStrRshello, "rshello"));
            } else {
                Shell_PlayMovieWithCdFallback(DR_STR(g_shellStrHello, "hello"));
            }
            g_shellNextScreen = 3;
            break;

        case 3:
            Sound_PlayRecord(&g_shellBridgeTransitionSound, -1);
            activeDialog = RedWin_CreateControl(
                0x4449414c, 0, 0, 0, 0, 640, 480,
                DR_STR(g_shellStrMain, "main"), Shell_MainDialogProc, 0, 0);
            Redwin_RestorePalette();
            break;

        case 4:
            g_runMode = 6;
            g_shellNextScreen = 3;
            Shell_ShutdownResources();
            return;

        case 5:
            Sound_StopState(&g_shellBridgeTransitionSound);
            Redwin_RestorePalette();
            Sound_StopState(&g_shellBridgeSound);
            g_shellNextScreen = 7;
            g_shellMissionWonFlag = 0;
            g_runMode = 2;
            Shell_ShutdownResources();
            return;

        case 6:
            g_runMode = 5;
            g_shellNextScreen = 3;
            Shell_ShutdownResources();
            return;

        case 7:
            if (g_shellMode == 0xeb) {
                const int isExpansionSide = (g_shellSideId == 0xdd || g_shellSideId == 0xde);
                if (!isExpansionSide && g_shellLastMissionCode == 0xd8) {
                    if (g_shellMissionWonFlag) {
                        activeDialog = RedWin_CreateControl(
                            0x4449414c, 0, 0, 0, 0, 640, 480,
                            DR_STR(g_shellStrReturn, "return"), Shell_TransitionDialogProc, 37, 1);
                    } else {
                        g_shellLastMissionCode = 0;
                        activeDialog = RedWin_CreateControl(
                            0x4449414c, 0, 0, 0, 0, 640, 480,
                            DR_STR(g_shellStrReturn, "return"), Shell_TransitionDialogProc, 25, 1);
                        Sound_PlayRecord(&g_shellBridgeSound, -1);
                    }
                } else if (g_shellMissionWonFlag && isExpansionSide &&
                           g_shellSideId == 0xde &&
                           g_shellLastMissionCode == 0xd2) {
                    activeDialog = RedWin_CreateControl(
                        0x4449414c, 0, 0, 0, 0, 640, 480,
                        DR_STR(g_shellStrReturn, "return"), Shell_TransitionDialogProc, 22, 1);
                } else if (g_shellMissionWonFlag && isExpansionSide &&
                           g_shellSideId == 0xdd &&
                           g_shellLastMissionCode == 0xd2) {
                    activeDialog = RedWin_CreateControl(
                        0x4449414c, 0, 0, 0, 0, 640, 480,
                        DR_STR(g_shellStrReturn, "return"), Shell_TransitionDialogProc, 21, 1);
                } else if (g_shellLastMissionCode >= 0xc8 &&
                           g_shellLastMissionCode <= 0xc9) {
                    g_shellLastMissionCode = 0;
                    activeDialog = RedWin_CreateControl(
                        0x4449414c, 0, 0, 0, 0, 640, 480,
                        DR_STR(g_shellStrReturn, "return"), Shell_TransitionDialogProc, 29, 1);
                    Sound_PlayRecord(&g_shellBridgeSound, -1);
                } else if (g_shellLastMissionCode >= 0xca &&
                           g_shellLastMissionCode <= 0xcb) {
                    g_shellLastMissionCode = 0;
                    activeDialog = RedWin_CreateControl(
                        0x4449414c, 0, 0, 0, 0, 640, 480,
                        DR_STR(g_shellStrReturn, "return"), Shell_TransitionDialogProc, 30, 1);
                    Sound_PlayRecord(&g_shellBridgeSound, -1);
                } else if (isExpansionSide) {
                    if (g_shellSideId == 0xdd) {
                        activeDialog = RedWin_CreateControl(
                            0x4449414c, 0, 0, 0, 0, 640, 480,
                            DR_STR(g_shellStrBriefS, "brief_s"), Shell_TransitionDialogProc, 20, 1);
                    } else if (g_shellSideId == 0xde) {
                        activeDialog = RedWin_CreateControl(
                            0x4449414c, 0, 0, 0, 0, 640, 480,
                            DR_STR(g_shellStrBriefX, "brief_x"), Shell_TransitionDialogProc, 20, 1);
                    }
                    Sound_PlayRecord(&g_shellBridgeSound, -1);
                } else {
                    activeDialog = RedWin_CreateControl(
                        0x4449414c, 0, 0, 0, 0, 640, 480,
                        DR_STR(g_shellStrReturn, "return"), Shell_TransitionDialogProc, 33, 1);
                    Sound_PlayRecord(&g_shellBridgeSound, -1);
                }
            } else {
                g_shellNextScreen = 23;
            }
            break;

        case 8:
            Sound_StopState(&g_shellBridgeSound);
            g_shellMissionWonFlag = 0;
            g_shellNextScreen = 7;
            g_runMode = 7;
            Shell_ShutdownResources();
            return;

        case 10:
            g_tacticsUsePrimarySession = 0;
            activeDialog = RedWin_CreateControl(
                0x4449414c, 0, 0, 0, 0, 640, 480,
                DR_STR(g_shellStrSingle, "single"), Shell_SinglePlayerDialogProc, 0, 0);
            break;

        case 11:
            g_shellMode = 0xec;
            g_shellNextScreen = 7;
            g_runMode = 1;
            g_shellMissionWonFlag = 0;
            g_tacticsUsePrimarySession = 0;
            Shell_ShutdownResources();
            return;

        case 12:
            g_shellMode = 0xee;
            g_shellMissionWonFlag = 0;
            g_shellNextScreen = 7;
            g_tacticsUsePrimarySession = 1;
            g_runMode = 1;
            Shell_ShutdownResources();
            return;

        case 13:
            g_shellNextScreen = 3;
            break;

        case 14:
            activeDialog = RedWin_CreateControl(
                0x4449414c, 0, 0, 0, 0, 640, 480,
                DR_STR(g_shellStrCredits, "credits"), Shell_CreditsDialogProc, 0, 0);
            Redwin_RestorePalette();
            break;

        case 15:
            activeDialog = RedWin_CreateControl(
                0x4449414c, 0, 0, 0, 0, 640, 480,
                DR_STR(g_shellStrLoadsave, "loadsave"), Shell_LoadSaveDialogProc, 0, 0);
            break;

        case 16:
            g_tacticsUsePrimarySession = 0;
            g_shellMode = 0xed;
            activeDialog = RedWin_CreateControl(
                0x4449414c, 0, 0, 0, 0, 640, 480,
                DR_STR(g_shellStrCustom, "custom"), Shell_CustomGameDialogProc, 0, 0);
            break;

        case 17:
            Redwin_RestorePalette();
            activeDialog = RedWin_CreateControl(
                0x4449414c, 0, 0, 0, 0, 640, 480,
                DR_STR(g_shellStrEmissions, "emissions"), Shell_ExpansionMissionsDialogProc, 0, 0);
            break;

        case 18:
            Sound_StopState(&g_shellBridgeTransitionSound);
            Redwin_RestorePalette();
            Shell_PlayMovieWithCdFallback(DR_STR(g_shellStrRsintro, "rsintro"));
            g_shellMode = 0xeb;
            g_expansionCdMirror = 1;
            Shell_SelectMission(0xcc, 0xdb);
            g_shellMissionStatusMaskHigh = 0;
            g_shellMissionStatusMaskLow = 0;
            data_20bfd4 = 0;
            g_shellExpansionStatusMaskHigh = 0;
            g_shellExpansionStatusMaskLow = 0;
            g_shellSelectedMissionId = 0xcc;
            g_shellMaxUnlockedMissionId = 0xcc;
            if (g_hasExpansionCd && data_20c174 == 0x6376f) {
                g_shellExpansionStatusMaskHigh = 7;
                g_shellExpansionStatusMaskLow = 7;
            }
            g_shellLastMissionCode = 0;
            g_shellLastMissionSubCode = 0;
            activeDialog = RedWin_CreateControl(
                0x4449414c, 0, 0, 0, 0, 640, 480,
                DR_STR(g_shellStrEmissions, "emissions"), Shell_TransitionDialogProc, 17, 0);
            Sound_PlayRecord(&g_shellBridgeSound, -1);
            break;

        case 19:
            Redwin_RestorePalette();
            if (g_shellSideId == 0xdd) {
                activeDialog = RedWin_CreateControl(
                    0x4449414c, 0, 0, 0, 0, 640, 480,
                    DR_STR(g_shellStrBriefS, "brief_s"), Shell_ExpansionBriefingDialogProc, 0, 0);
            } else if (g_shellSideId == 0xde) {
                activeDialog = RedWin_CreateControl(
                    0x4449414c, 0, 0, 0, 0, 640, 480,
                    DR_STR(g_shellStrBriefX, "brief_x"), Shell_ExpansionBriefingDialogProc, 0, 0);
            }
            break;

        case 20:
            Redwin_RestorePalette();
            if (g_shellSideId == 0xdd) {
                activeDialog = RedWin_CreateControl(
                    0x4449414c, 0, 0, 0, 0, 640, 480,
                    DR_STR(g_shellStrBriefS, "brief_s"), provisional_shell_c_routine_at_0x1856c0, 0, 0);
            } else if (g_shellSideId == 0xde) {
                activeDialog = RedWin_CreateControl(
                    0x4449414c, 0, 0, 0, 0, 640, 480,
                    DR_STR(g_shellStrBriefX, "brief_x"), provisional_shell_c_routine_at_0x1856c0, 0, 0);
            }
            break;

        case 21:
            Shell_PlayMovieWithCdFallback(DR_STR(g_shellStrRsoutros, "rsoutros"));
            g_shellNextScreen = 14;
            g_shellCreditsAlternateMode = 1;
            break;

        case 22:
            Shell_PlayMovieWithCdFallback(DR_STR(g_shellStrRsoutrox, "rsoutrox"));
            g_shellNextScreen = 14;
            g_shellCreditsAlternateMode = 1;
            break;

        case 23:
            Sound_PlayRecord(&g_shellBridgeTransitionSound, -1);
            activeDialog = RedWin_CreateControl(
                0x4449414c, 0, 0, 0, 0, 640, 480,
                DR_STR(g_shellStrCdebrief, "cdebrief"), Shell_StatsScreenWindowProc, 0, 0);
            break;

        case 24:
            Sound_StopState(&g_shellBridgeTransitionSound);
            Redwin_RestorePalette();
            Shell_PlayMovieWithCdFallback(DR_STR(g_shellStrIntro, "intro"));
            g_shellMode = 0xeb;
            g_expansionCdMirror = 0;
            Shell_SelectMission(0xcc, 0xdb);
            g_shellMissionStatusMaskHigh = 0;
            g_shellMissionStatusMaskLow = 0;
            g_shellExpansionStatusMaskHigh = 0;
            g_shellExpansionStatusMaskLow = 0;
            data_20bfd4 = 0;
            g_shellLastMissionCode = 0;
            g_shellLastMissionSubCode = 0;
            g_shellSelectedMissionId = 0xcc;
            g_shellMaxUnlockedMissionId = 0xcc;
            activeDialog = RedWin_CreateControl(
                0x4449414c, 0, 0, 0, 0, 640, 480,
                DR_STR(g_shellStrBridge, "bridge"), Shell_TransitionDialogProc, 25, 1);
            Sound_PlayRecord(&g_shellBridgeSound, -1);
            break;

        case 25:
            Shell_PlayCubeTransition();
            activeDialog = RedWin_CreateControl(
                0x4449414c, 0, 0, 0, 0, 640, 480,
                DR_STR(g_shellStrMissions, "missions"), Shell_MissionsDialogProc, 0, 0);
            break;

        case 26:
            Shell_PlayCubeTransition();
            activeDialog = RedWin_CreateControl(
                0x4449414c, 0, 0, 0, 0, 640, 480,
                DR_STR(g_shellStrOptions, "options"), Shell_OptionsDialogProc, 0, 0);
            break;

        case 27:
            Shell_PlayCubeTransition();
            activeDialog = RedWin_CreateControl(
                0x4449414c, 0, 0, 0, 0, 640, 480,
                DR_STR(g_shellStrArchive, "archive"), Shell_ArchiveDialogProc, 0, 0);
            break;

        case 28:
            Shell_PlayCubeTransition();
            activeDialog = RedWin_CreateControl(
                0x4449414c, 0, 0, 0, 0, 640, 480,
                DR_STR(g_shellStrStory, "story"), Shell_StoryDialogProc, 0, 0);
            break;

        case 29:
            Shell_PlayCubeTransition();
            activeDialog = RedWin_CreateControl(
                0x4449414c, 0, 0, 0, 0, 640, 480,
                DR_STR(g_shellStrTraining, "training"), Shell_TrainingDialogProc, 0, 0);
            break;

        case 30:
            Shell_PlayCubeTransition();
            activeDialog = RedWin_CreateControl(
                0x4449414c, 0, 0, 0, 0, 640, 480,
                DR_STR(g_shellStrTraining, "training"), Shell_TrainingDialogProc, 0, 0);
            break;

        case 31:
            Shell_PlayCubeTransition();
            activeDialog = RedWin_CreateControl(
                0x4449414c, 0, 0, 0, 0, 640, 480,
                DR_STR(g_shellStrReturn, "return"), Shell_TransitionDialogProc, 5, 1);
            break;

        case 32:
            Shell_PlayCubeTransition();
            if (g_shellSideId == 0xdc) {
                Shell_PlayShellMovie(DR_STR(g_shellStrBriefI, "brief_i"));
                activeDialog = RedWin_CreateControl(
                    0x4449414c, 0, 0, 0, 0, 640, 480,
                    DR_STR(g_shellStrBriefI, "brief_i"), Shell_BriefingDialogProc, 0, 0);
            } else {
                Shell_PlayShellMovie(DR_STR(g_shellStrBriefF, "brief_f"));
                activeDialog = RedWin_CreateControl(
                    0x4449414c, 0, 0, 0, 0, 640, 480,
                    DR_STR(g_shellStrBriefF, "brief_f"), Shell_BriefingDialogProc, 0, 0);
            }
            break;

        case 33:
            Shell_PlayCubeTransition();
            activeDialog = RedWin_CreateControl(
                0x4449414c, 0, 0, 0, 0, 640, 480,
                DR_STR(g_shellStrDebrief, "debrief"), Shell_DebriefDialogProc, 0, 0);
            break;

        case 34:
            Shell_PlayShellMovie(DR_STR(g_shellStrCubeOut, "cube_out"));
            Sound_StopState(&g_shellBridgeSound);
            activeDialog = RedWin_CreateControl(
                0x4449414c, 0, 0, 0, 0, 640, 480,
                DR_STR(g_shellStrBridge, "bridge"), Shell_TransitionDialogProc, 3, 1);
            break;

        case 35:
            Shell_PlayShellMovie(DR_STR(g_shellStrCubeOut, "cube_out"));
            Sound_StopState(&g_shellBridgeSound);
            activeDialog = RedWin_CreateControl(
                0x4449414c, 0, 0, 0, 0, 640, 480,
                DR_STR(g_shellStrBridge, "bridge"), Shell_TransitionDialogProc, 4, 1);
            break;

        case 36:
            Sound_StopState(&g_shellBridgeSound);
            Shell_PlayMovieWithCdFallback(DR_STR(g_shellStrSegue, "segue"));
            g_shellNextScreen = 5;
            break;

        case 37:
            Shell_PlayMovieWithCdFallback(DR_STR(g_shellStrOutro, "outro"));
            g_shellNextScreen = 14;
            g_shellCreditsAlternateMode = 0;
            break;

        default:
            g_runMode = 6;
            g_shellNextScreen = 3;
            Shell_ShutdownResources();
            return;
        }

        if (activeDialog) {
            g_shellNextScreen = Redwin_RunModalLoop(activeDialog);
            Redwin_SendMessage(activeDialog, 2, 0, 0, 0, 0);
            activeDialog = 0;
        }

        if (g_shellNextScreen == 9) {
            g_shellNextScreen = g_shellPreviousScreen;
        }
    }
}
