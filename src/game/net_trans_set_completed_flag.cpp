// Clean-room recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// Target span: RVA [0x194a70, 0x194aa1) (49 bytes).
// Source unit: D:\Dev\Projects\DarkReign\ActivLink\Net_trans.c (line 247).
// Queue symbol: provisional_sub_194a70 -> @NetTrans_SetCompletedFlag@0.
// Caller: RVA 0x18f758 (ActivLink/Net_trans.c / Net.c).
// Logs "Setting completed flag" via Game_Report(0x1000, ...) and sets g_netTransCompletedFlag = 1.

#include "retail_strings.h"

extern "C" {
void __cdecl Game_Report(int category, const char *format, ...); // RVA 0x61c90
extern const char *g_reportFile;                                 // RVA 0x327608 (_g_reportFile)
extern int g_reportLine;                                         // RVA 0x32772c (_g_reportLine)
extern const char g_netTransSourceFile[];                        // RVA 0x2117a4 (_g_netTransSourceFile)
extern const char g_netTransSetCompletedMsg[];                   // RVA 0x2117ec (proposed binding)
extern int g_netTransCompletedFlag;                              // RVA 0x315964 (_g_netTransCompletedFlag)
}

extern "C" void __fastcall NetTrans_SetCompletedFlag(void) {
    g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
    g_reportLine = 247;
    Game_Report(0x1000, DR_STR(g_netTransSetCompletedMsg, "Setting completed flag"));
    g_netTransCompletedFlag = 1;
}
