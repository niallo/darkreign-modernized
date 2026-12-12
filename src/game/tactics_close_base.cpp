// GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0xe220,0xe301).
// CloseBaseSystem is supported by its log text; original linkage and spelling
// remain unknown. No arguments are consumed; the caller ignores its result.
#include "game_report.h"
#include "game_error.h"
#include <stdio.h>
#include "win32_shims/windows.h"

extern "C" {
char closeEntryFile[] = "D:\\Dev\\Projects\\DarkReign\\Tactics.c";
char closeEntryMessage[] = "Executing CloseBaseSystem()";
char closeUninitializedFile[] = "D:\\Dev\\Projects\\DarkReign\\Tactics.c";
char closeUninitializedMessage[] = "BaseSystem not initialised";
extern volatile unsigned char slot_34f163, g_recordOrders, g_playBackOrders;
extern FILE *g_recordOrderFile, *g_playBackOrderFile;
extern HWND g_gameWindow;
void __fastcall Tactics_SaveUserPreferences();
void __fastcall Font_FreeAlternateFonts();
void __fastcall sub_64490();
void __fastcall BackBuffer_Free();
void __fastcall Mouse_ShutdownEvents();
void __fastcall Cursor_FreeAll();
void __fastcall Display_Shutdown();
void __fastcall Sound_Shutdown();
void __fastcall Packman_Shutdown();
void __fastcall Mlstring_FreeAllTables();
void __fastcall Key_ResetInput();
void __fastcall Video_Shutdown(HWND);
void __fastcall Input_Shutdown(HWND);
void __fastcall Debug_Shutdown();
}

extern "C" void __fastcall CloseBaseSystem()
{
    g_reportFile = closeEntryFile;
    g_reportLine = 997;
    Game_Report(16, closeEntryMessage);
    if (!slot_34f163) {
        g_errorFile = closeUninitializedFile;
        g_errorLine = 1001;
        Game_Error(4, closeUninitializedMessage);
    }
    Tactics_SaveUserPreferences();
    Font_FreeAlternateFonts();
    sub_64490();
    BackBuffer_Free();
    Mouse_ShutdownEvents();
    Cursor_FreeAll();
    Display_Shutdown();
    Sound_Shutdown();
    Packman_Shutdown();
    Mlstring_FreeAllTables();
    Key_ResetInput();
    Video_Shutdown(g_gameWindow);
    Input_Shutdown(g_gameWindow);
    Debug_Shutdown();
    if (g_recordOrders)
        fclose(g_recordOrderFile);
    if (g_playBackOrders)
        fclose(g_playBackOrderFile);
    slot_34f163 = 0;
}
