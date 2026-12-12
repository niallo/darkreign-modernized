// GOG 2.1.0.46 DKREIGN.EXE [0x190d60, 0x190e33) (211 bytes).
// Queue symbol: @NetSession_Leave@0 (NetSession_Leave).
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c).
// Compiled under vc42-squad matching retail Net_session.c.

#include "game_report.h"
#include "retail_strings.h"

extern "C" {
extern void *net_context_20f4f0;            // 0x20f4f0
extern int g_netSessionConnected;           // 0x314114
extern const char g_netSessionSourcePath[]; // 0x210b6c

extern const char g_netSessionLeaveMsg[];         // 0x210cb0: "NET_SESSION_leave"
extern const char g_netSessionClosedCleanlyMsg[]; // 0x210c98: "Session Closed Cleanly"
extern const char g_netSessionLeaveNotInOneMsg[]; // 0x210c78: "Leaving session when not in one"

__declspec(dllimport) unsigned long __stdcall timeGetTime(); // 0x368830

void __fastcall Net_Pump();              // 0x18caa0
void __fastcall Net_EmptyPacketQueue();  // 0x18fe00
int __cdecl dpReadyToFreeze(void *dp);   // 0x19f838
int __cdecl dpClose(void *dp);           // 0x19f83e
}

extern "C" int __fastcall NetSession_Leave() {
    g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
    g_reportLine = 360;
    Game_Report(0x8000, DR_STR(g_netSessionLeaveMsg, "NET_SESSION_leave"));

    if (g_netSessionConnected) {
        g_netSessionConnected = 0;
        Net_EmptyPacketQueue();
        dpClose(net_context_20f4f0);

        unsigned long startTime = timeGetTime();
        while (timeGetTime() - startTime < 2000) {
            Net_Pump();
            if (dpReadyToFreeze(net_context_20f4f0) == 0) {
                g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
                g_reportLine = 379;
                Game_Report(0x8000, DR_STR(g_netSessionClosedCleanlyMsg, "Session Closed Cleanly"));
                break;
            }
        }
        return 1;
    }

    g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
    g_reportLine = 387;
    Game_Report(2, DR_STR(g_netSessionLeaveNotInOneMsg, "Leaving session when not in one"));
    return 1;
}
