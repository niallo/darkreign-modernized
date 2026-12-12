// GOG 2.1.0.46 DKREIGN.EXE RVA 0xee10; former provisional_sub_ee10.
// CloseGameSpecifics name is independently present in the entry report.
#include "retail_strings.h"
#include "game_error.h"
#include "game_report.h"
#include "packman.h"
extern "C" {
extern const char g_tacticsCloseReportFile[], g_tacticsCloseReportText[];
extern const char g_tacticsCloseErrorFile[], g_tacticsCloseErrorText[];
extern unsigned char g_tacticsSpecificsInitialized;
extern int g_tacticsUsePrimarySession, g_tacticsConfiguredSpeed, g_gameSpeed;
extern unsigned g_gameTickStep, g_gameLastTick;
extern PackClass sounds, soundsEx, sprites, spritesEx, textfiles;
// Role names below describe call-site use, not recovered original names.
void __fastcall NetSession_Done(); // RVA 0x1910b0
extern int g_netActive;
int __fastcall Net_Done(); // RVA 0x18c9a0
void __fastcall Ai_Close(); // RVA 0x88bc0
void __fastcall AiFsm_Close(); // RVA 0x8b720
void __fastcall Prereq_Close(); // RVA 0xc1d60
void __fastcall IgiInit_Close(); // RVA 0x16d80
void __fastcall Ap_Shutdown();
void __fastcall Display_FreeTerrainBuffer();
void __fastcall File_ShutdownRecords();
int __fastcall NetSession_IsActive(); // RVA 0x18d400, full EAX
unsigned __fastcall Timer_GetRate();
unsigned char __fastcall Sound_HasRedbook();
void __fastcall Sound_StopCd();
void __fastcall Mlstring_Close(); // RVA 0x40d10
void __fastcall Packman_DetachClassArchives(PackClass *archiveClass);
__declspec(dllimport) unsigned long __stdcall timeGetTime();
}
extern "C" void __fastcall Tactics_CloseGameSpecifics() {
    g_reportFile = DR_STR(g_tacticsCloseReportFile, "D:\\Dev\\Projects\\DarkReign\\Tactics.c");
    g_reportLine = 1485;
    Game_Report(16, DR_STR(g_tacticsCloseReportText, "Executing CloseGameSpecifics()"));
    if (!g_tacticsSpecificsInitialized) {
        g_errorFile = DR_STR(g_tacticsCloseErrorFile, "D:\\Dev\\Projects\\DarkReign\\Tactics.c");
        g_errorLine = 1489;
        Game_Error(4, DR_STR(g_tacticsCloseErrorText, "GameSpecifics not initialised"));
    }
    if (g_tacticsUsePrimarySession) NetSession_Done();
    else if (g_netActive) Net_Done();
    Ai_Close();
    AiFsm_Close();
    Prereq_Close();
    IgiInit_Close();
    Ap_Shutdown();
    Display_FreeTerrainBuffer();
    File_ShutdownRecords();
    if (NetSession_IsActive()) {
        int speed = g_tacticsConfiguredSpeed;
        if (speed <= 1) speed = 1;
        if (speed >= 60) speed = 60;
        g_gameSpeed = speed;
        // Match the shared Tactics_SetGameSpeed contract: reload after calls,
        // unsigned 32-bit wrapping multiplication, and two distinct rate calls.
        if (Timer_GetRate() * *(volatile int *)&g_gameSpeed / 1000 < 1)
            g_gameTickStep = 1;
        else
            g_gameTickStep = Timer_GetRate() * *(volatile int *)&g_gameSpeed / 1000;
        g_gameLastTick = timeGetTime();
    }
    if (Sound_HasRedbook()) Sound_StopCd();
    Mlstring_Close();
    Packman_DetachClassArchives(&sounds);
    Packman_DetachClassArchives(&soundsEx);
    Packman_DetachClassArchives(&sprites);
    Packman_DetachClassArchives(&spritesEx);
    Packman_DetachClassArchives(&textfiles);
    g_tacticsSpecificsInitialized = 0;
}
