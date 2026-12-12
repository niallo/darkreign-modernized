// GOG 2.1.0.46 DKREIGN.EXE [0x193390, 0x1934ac) (284 bytes).
// Queue symbol: @NetSession_CreateLocalPlayer@0 (ActivLink\Net_session.c).
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c).
// Compiled under vc42-omit-frame-pointer (/Oy) matching retail Net_session.c.

#include "game_report.h"
#include "retail_strings.h"

extern "C" {
extern void *net_context_20f4f0;            // 0x20f4f0
extern const char g_netSessionSourcePath[]; // 0x210b6c
extern char g_netSessionLocalPlayerName[];  // 0x313fc0
__declspec(dllimport) unsigned long __stdcall timeGetTime();

extern const char g_netSessionCreatingPlayerMsg[];         // 0x211338: "Creating Player"
extern const char g_netSessionDpCreatePlayerFailedFmt[];   // 0x21131c: "dpCreatePlayer failed [%d]"
extern const char g_netSessionDpCreatePlayerTimeoutMsg[];  // 0x211304: "dpCreatePlayer timeout"
extern const char g_netSessionPlayerCreatedMsg[];          // 0x2112e8: "Player created successfully"

void __fastcall Net_Pump();         // 0x18caa0
void __fastcall NetSession_Leave(); // 0x190d60
void __cdecl NetSession_CreatePlayerCallback(
    unsigned short playerId,
    char *playerName,
    long flags,
    void *context);                 // 0x1934b0
int __cdecl dpCreatePlayer(
    void *dp,
    void (__cdecl *callback)(unsigned short, char *, long, void *),
    void *context,
    char *playerName);              // 0x19f874
}

extern "C" int __fastcall NetSession_CreateLocalPlayer() {
    int createStatus = 0;

    g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
    g_reportLine = 2527;
    Game_Report(0x8000, DR_STR(g_netSessionCreatingPlayerMsg, "Creating Player"));

    int err = dpCreatePlayer(
        net_context_20f4f0,
        NetSession_CreatePlayerCallback,
        &createStatus,
        g_netSessionLocalPlayerName);
    if (err != 0) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 2532;
        Game_Report(1, DR_STR(g_netSessionDpCreatePlayerFailedFmt, "dpCreatePlayer failed [%d]"), err);
        return 0;
    }

    unsigned long startTime = timeGetTime();
    while (createStatus == 0) {
        Net_Pump();
        if (timeGetTime() - startTime > 20000) {
            createStatus = 2;
        }
    }

    if (createStatus == 2) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 2549;
        Game_Report(1, DR_STR(g_netSessionDpCreatePlayerTimeoutMsg, "dpCreatePlayer timeout"));
        NetSession_Leave();
        return 0;
    }

    g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
    g_reportLine = 2554;
    Game_Report(0x8000, DR_STR(g_netSessionPlayerCreatedMsg, "Player created successfully"));
    return 1;
}
