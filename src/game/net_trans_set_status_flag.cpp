// Clean-room recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// Target span: RVA [0x194ab0, 0x194ae1) (49 bytes).
// Source unit: D:\Dev\Projects\DarkReign\ActivLink\Net_trans.c (line 257).
// Queue symbol: provisional_sub_194ab0 -> @NetTrans_SetStatusFlag@0.
// Caller: RVA 0x18f72b (ActivLink/Net_trans.c / Net.c).
// Logs "Setting status flag" via Game_Report(0x1000, ...) and sets g_netTransStatusFlag = 1.

#include "retail_strings.h"

extern "C" {
void __cdecl Game_Report(int category, const char *format, ...); // RVA 0x61c90
extern const char *g_reportFile;                                 // RVA 0x327608 (_g_reportFile)
extern int g_reportLine;                                         // RVA 0x32772c (_g_reportLine)
extern const char g_netTransSourceFile[];                        // RVA 0x2117a4 (_g_netTransSourceFile)
extern const char g_netTransSetStatusMsg[];                      // RVA 0x211804 (proposed binding)
extern int g_netTransStatusFlag;                                 // RVA 0x315930 (_g_netTransStatusFlag)
}

extern "C" void __fastcall NetTrans_SetStatusFlag(void) {
    g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
    g_reportLine = 257;
    Game_Report(0x1000, DR_STR(g_netTransSetStatusMsg, "Setting status flag"));
    g_netTransStatusFlag = 1;
}
