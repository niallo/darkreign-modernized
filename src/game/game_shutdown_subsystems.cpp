#include "win32_shims/windows.h"

extern "C" {
extern HWND g_gameWindow; // RVA 0x34d66c

void __fastcall Sound_Shutdown(void);        // RVA 0x34b00
void __fastcall Graph_ClearScreens(void);    // RVA 0xa0cd0
void __fastcall Video_Shutdown(HWND window); // RVA 0x13e70
void __fastcall Mouse_ShutdownEvents(void);  // RVA 0x85ee0
void __fastcall Key_ResetInput(void);        // RVA 0x25170
void __fastcall Input_Shutdown(HWND window); // RVA 0x45580

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x80910 (67 B; existing binding @Game_ShutdownSubsystems@0).
void __fastcall Game_ShutdownSubsystems(void) {
    Sound_Shutdown();
    Graph_ClearScreens();
    Video_Shutdown(g_gameWindow);
    Mouse_ShutdownEvents();
    Key_ResetInput();
    Input_Shutdown(g_gameWindow);
    ShowCursor(TRUE);
    ShowWindow(g_gameWindow, SW_SHOWMINIMIZED);
}
}
