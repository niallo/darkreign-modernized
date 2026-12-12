// GOG 2.1.0.46 DKREIGN.EXE [0x1934b0, 0x193545) (149 bytes).
// Existing binding: _NetSession_CreatePlayerCallback (0x1934b0).
// Queue provisional symbol: provisional_sub_1934b0.
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c), lines 2565 (0xa05) and 2571 (0xa0b).
// dpCreatePlayer callback: logs status, stores local player ID on success, and updates callback completion status.

#include "game_report.h"
#include "retail_strings.h"

extern "C" {
extern const char g_netSessionSourcePath[];         // 0x210b6c
extern const char g_netServerStatusOk[];            // 0x211378 ("OK")
extern const char g_netServerStatusFailed[];        // 0x211370 ("FAILED")
extern const char g_netSessionPlayerCreateCbFmt[];  // 0x21135c ("PlayerCreateCB : %s")
extern const char g_netSessionConsoleIdFmt[];       // 0x211348 ("Console ID is %d")
extern unsigned short g_netSessionLocalPlayerId;    // 0x313fb8

void __stdcall NetSession_CreatePlayerCallback(
    unsigned short playerId,
    long flags,
    void *unused,
    int *completionStatus) {
    g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
    g_reportLine = 2565;
    Game_Report(
        0x8000,
        DR_STR(g_netSessionPlayerCreateCbFmt, "PlayerCreateCB : %s"),
        (playerId != 0xfa01)
            ? DR_STR(g_netServerStatusOk, "OK")
            : DR_STR(g_netServerStatusFailed, "FAILED"));

    if (playerId != 0xfa01) {
        g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
        g_reportLine = 2571;
        g_netSessionLocalPlayerId = playerId;
        Game_Report(
            0x8000,
            DR_STR(g_netSessionConsoleIdFmt, "Console ID is %d"),
            (int)playerId);
        *completionStatus = 1;
        return;
    }

    *completionStatus = 2;
}
}
