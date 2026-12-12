#include "win32_shims/windows.h"
#include "win32_shims/io.h"
#include "win32_shims/mmsystem.h"
#include <string.h>

#include "game_report.h"
#include "game_report_lifecycle.h"

extern "C" {
unsigned char g_reportInitialized = 0;
CRITICAL_SECTION g_reportCriticalSection = {};

void __fastcall Game_CloseReport() {
    if (g_reportInitialized) {
        DeleteCriticalSection(&g_reportCriticalSection);
        g_reportInitialized = 0;
    }
}

unsigned __fastcall Game_IsReportInitialized() {
    return g_reportInitialized;
}
}

extern "C" {
char g_reportPath[MAX_PATH];
const char *g_reportFile;
int g_reportLine;
volatile unsigned char g_reportResetFile;
unsigned char g_reportMonochrome;
int g_reportMonochromeRow;
extern int g_monochromeActive;
DWORD g_reportStartTick;
extern const char g_reportPathPart1[] = "";
extern const char g_reportPathPart2[] = "";
extern const char g_reportPathPart4[] = "";

void __fastcall Path_JoinParts(char *, const char *, const char *, const char *, const char *, const char *);
void __cdecl Monochrome_SetOffset(int offset);
void __cdecl Monochrome_Clear();

void __fastcall Game_OpenReport(const char *directory) {
    if (!g_reportInitialized) {
        char path[MAX_PATH];
        g_reportFile = 0;
        g_reportLine = 0;
        Path_JoinParts(path, directory, g_reportPathPart1, g_reportPathPart2, g_reportPath, g_reportPathPart4);
        strcpy(g_reportPath, path);
        if (g_reportResetFile)
            _unlink(g_reportPath);
        if (g_reportMonochrome) {
#ifndef DR_PORT_NATIVE
            memset(reinterpret_cast<void *>(0xb0000), 0, 0x4000);
#endif
            g_monochromeActive = 1;
            Monochrome_SetOffset(g_reportMonochromeRow * 160);
            Monochrome_Clear();
        }
        g_reportStartTick = timeGetTime();
        InitializeCriticalSection(&g_reportCriticalSection);
        g_reportInitialized = 1;
    }
}

volatile unsigned g_reportCategoryMask;
unsigned char g_reportToStdOut, g_reportToFile, g_reportToDebugger;
int g_reportMonochromeColumns;
unsigned g_reportOptions;
}
