// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x195760, 0x1957ee) (142 bytes).
// Provisional queue symbol: provisional_sub_195760 (ActivLink\Net_update.c).
// Minimizes the game window, shows the cursor, and invokes ANet dpDownloadUpdate.
// On success (dp_RES_OK == 0), logs the update collection, shuts down subsystems,
// and exits; otherwise hides the cursor, restores the window, and reports via Net_CheckResult.

#include "win32_shims/windows.h"
#include <stdlib.h>

#include "game_report.h"
#include "retail_strings.h"

extern "C" {
extern HWND g_gameWindow;                                   // RVA 0x34d66c
extern void *net_context_20f4f0;                            // RVA 0x20f4f0 (ANet dp_t* context)
extern unsigned char g_netUpdateAppParam[];                 // RVA 0x315ab8 (ANet dp_appParam_t)

extern const char g_netUpdateSourceFile[];                  // RVA 0x211b9c
extern const char g_netUpdateCollectingMsg[];               // RVA 0x211be4
extern const char g_netUpdateDownloadOpName[];              // RVA 0x211bd0

int __cdecl dpDownloadUpdate(void *dp, void *appParam);     // RVA 0x19f88c (anet2.dll!dpDownloadUpdate thunk)
void __fastcall Game_ShutdownSubsystems(void);              // RVA 0x80910
int __fastcall Net_CheckResult(int result, const char *operation, const char *file, int line); // RVA 0x18fd90

void __fastcall NetUpdate_Download(void) {
    int result;

    ShowWindow(g_gameWindow, SW_MINIMIZE);
    ShowCursor(TRUE);
    result = dpDownloadUpdate(net_context_20f4f0, g_netUpdateAppParam);
    if (result == 0) {
        g_reportFile = DR_STR(g_netUpdateSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_update.c");
        g_reportLine = 96;
        Game_Report(4, DR_STR(g_netUpdateCollectingMsg, "Collecting the update from the server"));
        Game_ShutdownSubsystems();
        exit(1);
    }
    ShowCursor(FALSE);
    ShowWindow(g_gameWindow, SW_RESTORE);
    Net_CheckResult(
        result,
        DR_STR(g_netUpdateDownloadOpName, "dpDownloadUpdate"),
        DR_STR(g_netUpdateSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_update.c"),
        104);
}
}
