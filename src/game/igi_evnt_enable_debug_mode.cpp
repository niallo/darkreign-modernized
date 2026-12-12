// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0xad600, 0xad657) (87 bytes).
// Queue provisional symbol: provisional_sub_ad600.
// Source file clue at 0x1f8c74: D:\Dev\Projects\DarkReign\Igievnt.c, line 1223 (0x4c7).
// Enables debug flag bit 0 in igidisp_debugFlags_347914 (RVA 0x347914), logs three
// debug-mode warning messages via Debug_Log (RVA 0x5490), and emits a Game_Report
// (RVA 0x61c90) diagnostic.

#include "game_report.h"
#include "retail_strings.h"

extern "C" {

extern unsigned char igidisp_debugFlags_347914;
extern char g_igiLogDebugModeOn[];
extern char g_igiLogDebugModeWarning[];
extern char g_igiLogDebugModeActivision[];
extern char g_igiEvntReportFileLine1223[];
extern char g_igiReportDebugNafbt[];

void __cdecl Debug_Log(const char *format, ...);

void __cdecl IgiEvnt_EnableDebugMode(void)
{
    igidisp_debugFlags_347914 |= 1;
    Debug_Log(DR_STR(g_igiLogDebugModeOn, "Debug mode is on"));
    Debug_Log(DR_STR(g_igiLogDebugModeWarning,
        "Game processing may now be incorrect - no bug reports please"));
    Debug_Log(DR_STR(g_igiLogDebugModeActivision,
        "YOU SHOULDN'T BE DOING THIS UNLESS YOU WORK AT ACTIVISION!"));
    g_reportFile = DR_STR(g_igiEvntReportFileLine1223,
        "D:\\Dev\\Projects\\DarkReign\\Igievnt.c");
    g_reportLine = 1223;
    Game_Report(1, DR_STR(g_igiReportDebugNafbt,
        "NAFBT on linear input device"));
}

}
