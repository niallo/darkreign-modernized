// Retail RVA 0x17a630 (506 B), GOG 2.1.0.46 DKREIGN.EXE (Shell\shell.c).
// Queue provisional symbol: provisional_sub_17a630.
// Draws the CD-enforcement overlay box and localized error message for the given enforcement mode.
#include "retail_strings.h"

extern "C" {
extern int data_20c064;
extern int data_20c068;
extern int data_20c06c;
extern int data_20c070;
extern int data_20c074;
extern int data_20c078;

extern char *g_shellTextCursor;
extern char g_shellTextBufferA[];
extern char g_shellTextBufferB[];

extern unsigned char g_paletteRemaps[];

extern const char retail_source_path_0020d610[];
extern const char g_strShellCdEnforceError[];
extern const char g_strShellNoCdAny[];
extern const char g_strShellNoCdAnyFmt[];
extern const char g_strShellNoCdOriginal[];
extern const char g_strShellNoCdOriginalFmt[];
extern const char g_strShellNoCdExpansion[];
extern const char g_strShellNoCdExpansionFmt[];
extern const char g_strShellNoCdInsertOriginal[];
extern const char g_strShellNoCdInsertOriginalFmt[];
extern const char g_strShellNoCdInsertExpansion[];
extern const char g_strShellNoCdInsertExpansionFmt[];

void *__fastcall Graph_GetDrawBitmap(void);
void __fastcall Graph_FillBitmapRect(
    void *bitmap,
    int color,
    int flags,
    int left,
    int top,
    int right,
    int bottom,
    int clip);
unsigned __fastcall provisional_sub_40dd0(const char *key, char *destination, int capacity, int reportMissing);
void __fastcall provisional_sub_5a900(
    int x,
    int y,
    const char *text,
    int arg4,
    int arg5,
    void *paletteRemap,
    int arg7,
    int arg8);

__declspec(dllimport) int __cdecl sprintf(char *buffer, const char *format, ...);
}

extern const char *g_errorFile;
extern int g_errorLine;
extern "C" void __cdecl Game_Error(int level, const char *format, ...);

static __inline char *__fastcall Shell_LookupText(const char *key) {
    g_shellTextCursor = (g_shellTextCursor == g_shellTextBufferA) ? g_shellTextBufferB : g_shellTextBufferA;
    g_shellTextCursor[0] = '\0';
    provisional_sub_40dd0(key, g_shellTextCursor, 255, 1);
    return g_shellTextCursor;
}

extern "C" void __fastcall Shell_DrawCdEnforceMessage(int cdEnforceMode) {
    char messageBuffer[400];

    Graph_FillBitmapRect(
        Graph_GetDrawBitmap(),
        0,
        0,
        data_20c064,
        data_20c068,
        data_20c06c,
        data_20c070,
        0);

    switch (cdEnforceMode) {
    case 1:
        sprintf(
            messageBuffer,
            DR_STR(g_strShellNoCdAnyFmt, "%s"),
            Shell_LookupText(DR_STR(g_strShellNoCdAny, "SS_NO_CD_EX_ANY")));
        break;
    case 2:
        sprintf(
            messageBuffer,
            DR_STR(g_strShellNoCdOriginalFmt, "%s"),
            Shell_LookupText(DR_STR(g_strShellNoCdOriginal, "SS_NO_CD_EX_ORIGIONAL")));
        break;
    case 3:
        sprintf(
            messageBuffer,
            DR_STR(g_strShellNoCdExpansionFmt, "%s"),
            Shell_LookupText(DR_STR(g_strShellNoCdExpansion, "SS_NO_CD_EX_EXPANSION")));
        break;
    case 4:
        sprintf(
            messageBuffer,
            DR_STR(g_strShellNoCdInsertOriginalFmt, "%s"),
            Shell_LookupText(DR_STR(g_strShellNoCdInsertOriginal, "SS_NO_CD_EX_INSERT_ORIGIONAL")));
        break;
    case 5:
        sprintf(
            messageBuffer,
            DR_STR(g_strShellNoCdInsertExpansionFmt, "%s"),
            Shell_LookupText(DR_STR(g_strShellNoCdInsertExpansion, "SS_NO_CD_EX_INSERT_EXPANSION")));
        break;
    default:
        g_errorFile = DR_STR(retail_source_path_0020d610, "D:\\Dev\\Projects\\DarkReign\\Shell\\shell.c");
        g_errorLine = 1456;
        Game_Error(4, DR_STR(g_strShellCdEnforceError, "Shell CD Enforce!!"));
        break;
    }

    provisional_sub_5a900(
        data_20c074,
        data_20c078,
        messageBuffer,
        0,
        0,
        g_paletteRemaps,
        0,
        0);
}
