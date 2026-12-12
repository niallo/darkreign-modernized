// Behavioral reconstruction candidate for decoded GOG 2.1.0.46 DKREIGN.EXE.
// Target: RVA [0xefe0, 0xf567) (1415 bytes), provisional_sub_efe0 (Tactics.c main game loop + CloseGameSpecifics).
// Profile: vc42-squad (/Gr default __fastcall).

#include <stdio.h>
#include "win32_shims/windows.h"
#include "win32_shims/mmsystem.h"

#include "game_error.h"
#include "game_report.h"
#include "packman.h"

extern "C" {

// Named string literals matching retail .data copies
extern const char g_tacticsCloseReportFile[] = "D:\\Dev\\Projects\\DarkReign\\Tactics.c";  // RVA 0x1c6228
extern const char g_tacticsCloseReportText[] = "Executing CloseGameSpecifics()";          // RVA 0x1c624c
extern const char g_tacticsCloseErrorFile[] = "D:\\Dev\\Projects\\DarkReign\\Tactics.c";   // RVA 0x1c626c
extern const char g_tacticsCloseErrorText[] = "GameSpecifics not initialised";            // RVA 0x1c6290
extern const char g_tacticsGamePlayLabel[] = "Game Play";                                 // RVA 0x1c62b0
extern const char g_tacticsUpsFormat[] = "UPS: %3d";                                      // RVA 0x1c62bc
extern const char g_tacticsLevelFormat[] = "%d";                                          // RVA 0x1c62c8
extern const char g_tacticsDisplayLabel[] = "Display";                                    // RVA 0x1c62cc
extern const char g_tacticsFpsFormat[] = "FPS: %3d";                                      // RVA 0x1c62d4
extern const char g_tacticsBlankText[] = " ";                                             // RVA 0x1c62e0

// Bound / claimed callees
void __fastcall Display_FreeTerrainBuffer();
void __fastcall Key_PollState();
void __fastcall IgiDisp_UpdateDisplay();
void __fastcall Sound_StopCd();
unsigned char __fastcall Sound_HasRedbook();
unsigned int __fastcall provisional_sub_71b40();
void __fastcall Mouse_PollEvents();
void __fastcall Packman_DetachClassArchives(PackClass *packClass);
void __fastcall Graph_ClearScreens();
void __fastcall Prereq_Close();
void __fastcall File_ShutdownRecords();
int __fastcall NetSession_IsActive();
unsigned int __fastcall Timer_GetRate();

// Unbound callees (recorded in missing_bindings for integration parent)
void __fastcall Tactics_NoOpHook();
void __fastcall provisional_sub_e6f0();
void __fastcall Tactics_PumpInputMessages();
void __fastcall Tactics_UpdatePhaseOffline();
void __fastcall IgiInit_Close();
int __fastcall Igi_IsCapturedZoneModeThree();
void __cdecl Monochrome_ReportProfile(int slot, const char *label, unsigned int delta);
void __fastcall Sound_StopAllSamples();
void __fastcall Ap_Shutdown();
void __fastcall Mlstring_Close();
void __fastcall Ai_Close();
void __fastcall AiFsm_Close();
void __fastcall IgiProgress_SetFrame(int frame);
void __fastcall IgiEvnt_ProcessEvents();
void __cdecl Monochrome_WriteAt(int x, int y, const char *text);
void __fastcall Shell_RecordMissionStats();
extern int g_netActive;
int __fastcall Net_Done();
void __fastcall Net_Pump();
void __fastcall NetSession_Done();

// Bound globals
extern int g_tacticsWindowActive;             // RVA 0x1c5484
extern int tactics_slot_1c54a0;               // RVA 0x1c54a0
extern unsigned int tactics_slot_1c54a4;      // RVA 0x1c54a4
extern unsigned int tactics_slot_1c54a8;      // RVA 0x1c54a8
extern unsigned int tactics_slot_1c54ac;      // RVA 0x1c54ac
extern int g_tacticsQuitFlag;                 // RVA 0x1c54cc
extern int g_monochromeActive;                // RVA 0x1d183c
extern unsigned int g_tacticsDisplayCycle;    // RVA 0x3275b8
extern unsigned int g_gameTick;               // RVA 0x3275bc
MSG g_tacticsMessage = {};                  // RVA 0x34d670 (+4 = .message at 0x34d674)
PackClass sounds = {};                      // RVA 0x34d6a0
PackClass soundsEx = {};                    // RVA 0x34d6a4
PackClass sprites = {};                     // RVA 0x34d6a8
PackClass spritesEx = {};                   // RVA 0x34d6ac
extern PackClass textfiles;                   // RVA 0x34d6b0
extern unsigned int g_gameTickStep;           // RVA 0x34d6c0
extern unsigned int g_gameLastTick;           // RVA 0x34d6d0
extern int g_runMode;                         // RVA 0x34e60c
extern unsigned int g_orderSkip;              // RVA 0x34f158
extern unsigned char g_tacticsSpecificsInitialized;             // RVA 0x34f165
extern unsigned char g_playBackOrders;        // RVA 0x34f169
extern unsigned char slot_34f16f;             // RVA 0x34f16f
extern int g_gameSpeed;                       // RVA 0x34f28c
extern int g_tacticsUsePrimarySession;                       // RVA 0x34f294

// Unbound globals (recorded in missing_bindings for integration parent)
extern int g_tacticsMaxUpdatesPerFrame;               // RVA 0x1c549c
extern unsigned int tactics_slot_1c54b4;      // RVA 0x1c54b4
extern int tactics_slot_1c54b8;               // RVA 0x1c54b8
extern int tactics_slot_1c54bc;               // RVA 0x1c54bc
extern unsigned int tactics_slot_1c54c0;      // RVA 0x1c54c0
extern int tactics_slot_1c54c4;               // RVA 0x1c54c4
extern int tactics_slot_1c54c8;               // RVA 0x1c54c8
extern int g_tacticsConfiguredSpeed;               // RVA 0x2158f8
extern char tactics_buf_215928[];             // RVA 0x215928
extern char tactics_buf_215938[];             // RVA 0x215938
extern char tactics_buf_2159b0[];             // RVA 0x2159b0
extern int g_tacticsTimingInterval;               // RVA 0x34d6c4
extern unsigned int g_tacticsTimingStart;      // RVA 0x34d6d4
extern unsigned int g_tacticsTimingPhase;      // RVA 0x34d6d8

static inline unsigned char shouldRunGameUpdate() {
    g_tacticsTimingInterval = 1000 / g_gameSpeed;
    int pendingUpdates = tactics_slot_1c54a0;

    if (g_playBackOrders && g_gameTick < g_orderSkip) {
        return 1;
    }

    unsigned int now = timeGetTime();
    unsigned int tickMs = (unsigned int)g_tacticsTimingInterval;
    if (now - g_gameLastTick < tickMs) {
        return 0;
    }

    if (pendingUpdates < g_tacticsMaxUpdatesPerFrame) {
        g_gameLastTick += tickMs;
        return 1;
    }

    g_gameLastTick += tickMs;
    if (now - g_gameLastTick > tickMs) {
        g_gameLastTick = now - tickMs;
    }
    return 0;
}

void __fastcall provisional_sub_efe0() {
    provisional_sub_e6f0();
    g_runMode = 3;

    while (g_runMode == 3 || g_runMode == 4) {
        if (shouldRunGameUpdate()) {
            tactics_slot_1c54a0++;
            g_tacticsTimingPhase = provisional_sub_71b40() - g_tacticsTimingStart;
            g_tacticsTimingStart = provisional_sub_71b40();

            if (slot_34f16f && NetSession_IsActive()) {
                Net_Pump();
            }

            if (g_runMode != 4 && !slot_34f16f && (NetSession_IsActive() || !Igi_IsCapturedZoneModeThree())) {
                LARGE_INTEGER startCounter;
                LARGE_INTEGER endCounter;
                QueryPerformanceCounter(&startCounter);
                Tactics_PumpInputMessages();
                QueryPerformanceCounter(&endCounter);
                Monochrome_ReportProfile(1, g_tacticsGamePlayLabel, endCounter.LowPart - startCounter.LowPart);

                if (g_monochromeActive) {
                    unsigned int now = timeGetTime();
                    tactics_slot_1c54b8++;
                    if (tactics_slot_1c54b4 == 0) {
                        tactics_slot_1c54b4 = timeGetTime();
                    }
                    if (now - tactics_slot_1c54b4 > 1000u) {
                        tactics_slot_1c54b4 += 1000u;
                        tactics_slot_1c54bc = ((tactics_slot_1c54bc * 3 + tactics_slot_1c54b8) << 6) >> 8;
                        tactics_slot_1c54b8 = 0;
                        sprintf(tactics_buf_215938, g_tacticsUpsFormat, tactics_slot_1c54bc);
                        Monochrome_WriteAt(10, 0, tactics_buf_215938);
                    }
                }
            }
        } else {
            tactics_slot_1c54ac = tactics_slot_1c54a8;
            tactics_slot_1c54a4 = (tactics_slot_1c54a4 * 240u + ((unsigned int)tactics_slot_1c54a0 << 12)) >> 8;
            unsigned int level = tactics_slot_1c54a4 >> 8;
            if (level > 2u) {
                level = 2u;
            }
            tactics_slot_1c54a8 = level;

            if (g_monochromeActive && tactics_slot_1c54ac != tactics_slot_1c54a8) {
                sprintf(tactics_buf_2159b0, g_tacticsLevelFormat, tactics_slot_1c54a8);
                Monochrome_WriteAt(79, 0, tactics_buf_2159b0);
            }
            if (tactics_slot_1c54ac != tactics_slot_1c54a8) {
                IgiProgress_SetFrame(static_cast<int>(level));
            }
            tactics_slot_1c54a0 = 0;

            LARGE_INTEGER startCounter;
            LARGE_INTEGER endCounter;
            QueryPerformanceCounter(&startCounter);
            if (!g_playBackOrders || g_gameTick >= g_orderSkip || (g_gameTick % 100u) == 0u) {
                Tactics_NoOpHook();
                g_tacticsDisplayCycle++;
                IgiDisp_UpdateDisplay();
                Tactics_UpdatePhaseOffline();
            }
            QueryPerformanceCounter(&endCounter);
            Monochrome_ReportProfile(2, g_tacticsDisplayLabel, endCounter.LowPart - startCounter.LowPart);

            if (g_monochromeActive) {
                unsigned int now = timeGetTime();
                tactics_slot_1c54c4++;
                if (tactics_slot_1c54c0 == 0) {
                    tactics_slot_1c54c0 = timeGetTime();
                }
                if (now - tactics_slot_1c54c0 > 1000u) {
                    tactics_slot_1c54c0 += 1000u;
                    tactics_slot_1c54c8 = ((tactics_slot_1c54c8 * 3 + tactics_slot_1c54c4) << 6) >> 8;
                    tactics_slot_1c54c4 = 0;
                    sprintf(tactics_buf_215928, g_tacticsFpsFormat, tactics_slot_1c54c8);
                    Monochrome_WriteAt(0, 0, tactics_buf_215928);
                }
                Monochrome_WriteAt(20, 0, g_tacticsBlankText);
            }
        }

        IgiEvnt_ProcessEvents();
        Key_PollState();
        Mouse_PollEvents();

        do {
            while (!g_tacticsQuitFlag && PeekMessageA(&g_tacticsMessage, 0, 0, 0, PM_REMOVE)) {
                if (g_tacticsMessage.message == WM_QUIT) {
                    g_tacticsQuitFlag = 1;
                } else {
                    TranslateMessage(&g_tacticsMessage);
                    DispatchMessageA(&g_tacticsMessage);
                }
            }
        } while (!g_tacticsQuitFlag && !g_tacticsWindowActive);

        if (g_tacticsQuitFlag) {
            g_runMode = 6;
        }
    }

    Shell_RecordMissionStats();
    Sound_StopAllSamples();
    Graph_ClearScreens();

    g_reportFile = g_tacticsCloseReportFile;
    g_reportLine = 1485;
    Game_Report(16, g_tacticsCloseReportText);

    if (!g_tacticsSpecificsInitialized) {
        g_errorFile = g_tacticsCloseErrorFile;
        g_errorLine = 1489;
        Game_Error(4, g_tacticsCloseErrorText);
    }

    if (g_tacticsUsePrimarySession) {
        NetSession_Done();
    } else if (g_netActive) {
        Net_Done();
    }

    Ai_Close();
    AiFsm_Close();
    Prereq_Close();
    IgiInit_Close();
    Ap_Shutdown();
    Display_FreeTerrainBuffer();
    File_ShutdownRecords();

    if (NetSession_IsActive()) {
        int speed = g_tacticsConfiguredSpeed;
        if (speed < 1) {
            speed = 1;
        }
        if (speed > 60) {
            speed = 60;
        }
        g_gameSpeed = speed;

        if ((Timer_GetRate() * (unsigned int)g_gameSpeed) / 1000u < 1u) {
            g_gameTickStep = 1u;
        } else {
            g_gameTickStep = (Timer_GetRate() * (unsigned int)g_gameSpeed) / 1000u;
        }
        g_gameLastTick = timeGetTime();
    }

    if (Sound_HasRedbook()) {
        Sound_StopCd();
    }

    Mlstring_Close();
    Packman_DetachClassArchives(&sounds);
    Packman_DetachClassArchives(&soundsEx);
    Packman_DetachClassArchives(&sprites);
    Packman_DetachClassArchives(&spritesEx);
    Packman_DetachClassArchives(&textfiles);
    g_tacticsSpecificsInitialized = 0;
}

} // extern "C"
