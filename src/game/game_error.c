#include "win32_shims/windows.h"
#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game_error.h"

extern const char *g_reportFile;
extern int g_reportLine;
unsigned char __cdecl Game_Report(int category, const char *format, ...);
unsigned __fastcall Game_IsReportInitialized(void);

void __fastcall Game_ReportStack(void);
void __fastcall Sound_Shutdown(void);
void __fastcall Graph_ClearScreens(void);
void __fastcall Video_Shutdown(HWND);
void __fastcall Mouse_ShutdownEvents(void);
void __fastcall Key_ResetInput(void);
void __fastcall Input_Shutdown(HWND);
void __fastcall Path_CopyBasename(char *, const char *);
int __cdecl Game_AppendErrorNote(const char *, ...);

extern HWND g_gameWindow;
extern int g_errorNoteCount;
extern char g_errorNotes[][1024];

int g_errorActive = 0;
char g_errorTitle[1024];
char g_errorBasename[1024];
char g_errorBody[1024];
char g_errorFormatted[1024];
va_list g_errorArgs;

char g_errorOutOfMemTitle[] = "No more available memory";
char g_errorOutOfMemBody[] =
    "Your machine has run out of memory.\nClose any other running applications.";

/* Both paths terminate through exit. The legacy allocation callers preserve EAX. */
unsigned __cdecl Game_Error(int category, const char *format, ...)
{
    if (g_errorActive) {
        g_reportFile = "D:\\Dev\\Projects\\DarkReign\\Error.c";
        g_reportLine = 146;
        Game_Report(1, "ERR macro triggered twice");
        exit(1);
    }

    memcpy(g_errorTitle, "TACTICS: ", 10);
    g_errorActive = 1;

    switch (category) {
    case 0:
        strcat(g_errorTitle, "Unable to open file");
        Game_AppendErrorNote("Reason: %s", strerror(errno));
        break;
    case 1:
        strcat(g_errorTitle, "Unable to write file");
        Game_AppendErrorNote("Reason: %s", strerror(errno));
        break;
    case 2:
        strcat(g_errorTitle, "Text file parsing error");
        break;
    case 3:
        strcat(g_errorTitle, "Memory allocation error");
        break;
    case 4:
        strcat(g_errorTitle, "Fatal error");
        break;
    default:
        strcat(g_errorTitle, "Unhandled error");
        break;
    }

    va_start(g_errorArgs, format);
    vsprintf(g_errorFormatted, format, g_errorArgs);
    va_end(g_errorArgs);

    g_reportFile = g_errorFile;
    g_reportLine = g_errorLine;
    Game_Report(1, g_errorTitle);

    g_reportFile = g_errorFile;
    g_reportLine = g_errorLine;
    Game_Report(1, g_errorFormatted);

    Game_ReportStack();
    Sound_Shutdown();
    Graph_ClearScreens();
    Video_Shutdown(g_gameWindow);
    Mouse_ShutdownEvents();
    Key_ResetInput();
    Input_Shutdown(g_gameWindow);
    ShowCursor(TRUE);
    ShowWindow(g_gameWindow, SW_SHOWMINIMIZED);

    Path_CopyBasename(g_errorBasename, g_errorFile);
    sprintf(g_errorBody, "%s\n\n", g_errorFormatted);

    if (g_errorNoteCount > 0) {
        int i;
        for (i = 0; i < g_errorNoteCount; ++i) {
            strcat(g_errorBody, g_errorNotes[i]);
            strcat(g_errorBody, "\n");
            g_reportFile = "D:\\Dev\\Projects\\DarkReign\\Error.c";
            g_reportLine = 224;
            Game_Report(1, g_errorNotes[i]);
        }
        strcat(g_errorBody, "\n");
    }

    if (Game_IsReportInitialized()) {
        strcat(g_errorBody, "There may be further info in the file 'tactics.log'\n");
    }

    if (category == 3) {
        MessageBoxA(0, g_errorOutOfMemBody, g_errorOutOfMemTitle, 0x1010);
    } else {
        MessageBoxA(0, g_errorBody, g_errorTitle, 0x11030);
    }
    exit(1);
}
