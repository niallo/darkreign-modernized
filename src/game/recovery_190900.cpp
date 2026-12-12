// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x190900, 0x190956) (86 bytes).
// Existing binding: @NetSession_Init@0 (queue symbol: provisional_sub_190900).
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c), line 147 (0x93).
// Logs "NET_SESSION_init", initializes the three ActivList session lists, and clears session state globals.

#include "retail_strings.h"

struct ActivList;

extern "C" {

extern const char *g_reportFile;              // RVA 0x327608
extern int g_reportLine;                      // RVA 0x32772c
extern const char g_netSessionSourcePath[];   // RVA 0x210b6c
extern const char g_netSessionInitLog[];      // RVA 0x210b58

extern ActivList g_netSessionPlayerList;      // RVA 0x3140e8
extern ActivList g_netSessionEnumList;        // RVA 0x313f10
extern ActivList g_netSessionPendingEnumList; // RVA 0x3140f8
extern int g_netSessionConnected;             // RVA 0x314114
extern int g_netSessionLocked;                // RVA 0x314104
extern void *g_netSessionCallback;            // RVA 0x314124

void __cdecl Game_Report(int flags, const char *fmt, ...); // RVA 0x61c90
void __fastcall ActivList_Init(ActivList *list);           // RVA 0x195bb0

void __fastcall NetSession_Init(void) {
    g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
    g_reportLine = 147;
    Game_Report(0x8000, DR_STR(g_netSessionInitLog, "NET_SESSION_init"));

    ActivList_Init(&g_netSessionPlayerList);
    ActivList_Init(&g_netSessionEnumList);
    ActivList_Init(&g_netSessionPendingEnumList);

    g_netSessionConnected = 0;
    g_netSessionLocked = 0;
    g_netSessionCallback = 0;
}

}
