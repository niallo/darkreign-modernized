// GOG 2.1.0.46 DKREIGN.EXE [0x195820, 0x195850) (48 bytes).
// Provisional symbol: provisional_sub_195820 -> semantic name: NetServer_Done.
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_server.c (0x211c1c), line 73 (0x49).
// Logs "NET_SERVER_done" via Game_Report(0x8000, ...) and clears g_netServerList.

#include "game_report.h"
#include "retail_strings.h"

extern "C" {
extern const char g_netServerSourcePath[]; // 0x211c1c
extern const char g_netServerDoneMsg[];    // 0x211c50 ("NET_SERVER_done")
extern unsigned char g_netServerList[];    // 0x315ae0

void __fastcall ActivList_Clear(void *list); // 0x195be0

void __fastcall NetServer_Done(void) {
    g_reportFile = DR_STR(g_netServerSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_server.c");
    g_reportLine = 73;
    Game_Report(0x8000, DR_STR(g_netServerDoneMsg, "NET_SERVER_done"));
    ActivList_Clear(g_netServerList);
}
}
