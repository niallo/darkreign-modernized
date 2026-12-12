// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// ActivLink/Net_session.c: NetSession_Shutdown [0x190960, 0x1909c0) (96 B)
// Profile: vc42-squad

#include "retail_strings.h"

struct ActivList;

extern "C" {

extern const char *g_reportFile;              // RVA 0x327608 (.data)
extern int g_reportLine;                      // RVA 0x32772c (.data)
extern char g_netSessionSourcePath[];         // RVA 0x210b6c ("D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c")
extern char g_netSessionDoneMsg[];            // RVA 0x210ba0 ("NET_SESSION_done")

extern ActivList g_netSessionPlayerList;      // RVA 0x3140e8 (.data)
extern ActivList g_netSessionEnumPlayerList;  // RVA 0x314108 (.data)
extern ActivList g_netSessionEnumList;        // RVA 0x313f10 (.data)
extern ActivList g_netSessionPendingEnumList; // RVA 0x3140f8 (.data)
extern int g_netSessionConnected;             // RVA 0x314114 (.data)
extern int g_netSessionLocked;                // RVA 0x314104 (.data)
extern void *g_netSessionCallback;            // RVA 0x314124 (.data)

void __cdecl Game_Report(int flags, const char *fmt, ...); // RVA 0x61c90
void __fastcall ActivList_Clear(ActivList *list);          // RVA 0x195be0

void __fastcall NetSession_Shutdown(void) {
    g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
    g_reportLine = 168;
    Game_Report(0x8000, DR_STR(g_netSessionDoneMsg, "NET_SESSION_done"));

    ActivList_Clear(&g_netSessionPlayerList);
    ActivList_Clear(&g_netSessionEnumPlayerList);
    ActivList_Clear(&g_netSessionEnumList);
    ActivList_Clear(&g_netSessionPendingEnumList);

    g_netSessionConnected = 0;
    g_netSessionLocked = 0;
    g_netSessionCallback = 0;
}

}
