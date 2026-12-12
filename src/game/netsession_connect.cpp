// GOG 2.1.0.46 DKREIGN.EXE [0x193200, 0x19338f) (399 bytes).
// Provisional symbol: provisional_sub_193200 (Net_session.c routine at 0x193200).
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c).
// Compiled under vc42-omit-frame-pointer (/Oy) matching retail Net_session.c.

#include "game_report.h"
#include "retail_strings.h"

extern "C" {
extern void *net_context_20f4f0;
extern char g_tacticsActiveNetServer[64];
extern const char g_netSessionSourcePath[];
__declspec(dllimport) unsigned long __stdcall timeGetTime();

extern int g_netSessionConnected; // 0x314114
extern int g_netSkipGameServer;   // 0x367d50

extern const char g_netSessionConnectingMsg[];          // 0x2112d0: "Connecting to session"
extern const char g_netSessionDpOpenFailedFmt[];        // 0x2112b4: "dpOpen failed: error [%d]"
extern const char g_netSessionDpOpenTimeoutMsg[];       // 0x21128c: "dpOpen timeout"
extern const char g_netSessionDpOpenManualTimeoutMsg[]; // 0x21129c: "dpOpen manual timeout"
extern const char g_netSessionConnectionSucceededMsg[]; // 0x211274: "Connection succeeded"

void __fastcall Net_Pump();                                // 0x18caa0
void __fastcall Net_EmptyPacketQueue();                    // 0x18fe00
int __fastcall NetSession_CreateLocalPlayer();             // 0x193390
int __cdecl NetSession_JoinCallback(void *sessionDesc, long *timeout, long flags, void *context); // 0x193600
int __cdecl dpSetGameServerEx(void *dp, const char *serverName, unsigned short sessionType);      // 0x19f802
int __cdecl dpClose(void *dp);                                                                    // 0x19f83e
int __cdecl dpOpen(void *dp, void *sessionDesc, int (__cdecl *callback)(void *, long *, long, void *), void *context); // 0x19f86e
}

extern "C" int __fastcall NetSession_Connect(void *sessionDesc) {
    g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
    g_reportLine = 2456;
    Game_Report(0x8000, DR_STR(g_netSessionConnectingMsg, "Connecting to session"));

    g_netSessionConnected = 0;
    Net_EmptyPacketQueue();

    if (!g_netSkipGameServer) {
        if (dpSetGameServerEx(net_context_20f4f0, g_tacticsActiveNetServer, 0x29d) != 0) {
            return 0;
        }
    }

    int joinStatus = 0;
    int err = dpOpen(net_context_20f4f0, sessionDesc, NetSession_JoinCallback, &joinStatus);
    if (err != 0) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 2480;
        Game_Report(1, DR_STR(g_netSessionDpOpenFailedFmt, "dpOpen failed: error [%d]"), err);
        return 0;
    }

    unsigned long startTime = timeGetTime();
    while (joinStatus == 0) {
        if (timeGetTime() - startTime > 40000) {
            g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
            g_reportLine = 2491;
            Game_Report(2, DR_STR(g_netSessionDpOpenManualTimeoutMsg, "dpOpen manual timeout"));
            dpClose(net_context_20f4f0);
            return 0;
        }
        Net_Pump();
    }

    if (joinStatus == 2) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 2501;
        Game_Report(2, DR_STR(g_netSessionDpOpenTimeoutMsg, "dpOpen timeout"));
        return 0;
    }

    g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
    g_reportLine = 2505;
    Game_Report(0x8000, DR_STR(g_netSessionConnectionSucceededMsg, "Connection succeeded"));
    g_netSessionConnected = 1;
    return NetSession_CreateLocalPlayer();
}
