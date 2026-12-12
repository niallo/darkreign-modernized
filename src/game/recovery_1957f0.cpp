// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x1957f0, 0x195820) (48 bytes).
// Queue provenance: provisional_sub_1957f0.
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_server.c (0x211c1c),
// report at line 61 ("NET_SERVER_init", 0x211c0c).
// Logs NET_SERVER_init via Game_Report (0x61c90) and initializes g_netServerList (0x315ae0)
// via tail-call to ActivList_Init (0x195bb0).

#include "retail_strings.h"

extern "C" {
extern const char *g_reportFile;              // 0x327608 (_g_reportFile)
extern int g_reportLine;                      // 0x32772c (_g_reportLine)
extern const char g_netServerSourcePath[];    // 0x211c1c (_g_netServerSourcePath)
extern const char g_netServerInitReport[];    // 0x211c0c (proposed _g_netServerInitReport)
extern unsigned char g_netServerList[];       // 0x315ae0 (_g_netServerList)

void __cdecl Game_Report(int flags, const char *fmt, ...);
void __fastcall ActivList_Init(void *list);

void __fastcall NetServer_Init(void) {
    g_reportFile = DR_STR(g_netServerSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_server.c");
    g_reportLine = 61;
    Game_Report(0x8000, DR_STR(g_netServerInitReport, "NET_SERVER_init"));
    ActivList_Init(g_netServerList);
}
}
