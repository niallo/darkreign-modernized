// Clean-room recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// Target span: RVA [0x194a30, 0x194a61) (49 bytes).
// Source unit: D:\Dev\Projects\DarkReign\ActivLink\Net_trans.c (line 237).
// Queue symbol: provisional_sub_194a30 -> @NetTrans_SetRequiredFlag@0.
// Caller: RVA 0x18f6fe (ActivLink/Net_trans.c / Net.c).
// Logs "Setting required flag" via Game_Report(0x1000, ...) and sets g_netTransRequiredFlag = 1.

#include "retail_strings.h"

extern "C" {
void __cdecl Game_Report(int category, const char *format, ...); // RVA 0x61c90
extern const char *g_reportFile;                                 // RVA 0x327608 (_g_reportFile)
extern int g_reportLine;                                         // RVA 0x32772c (_g_reportLine)
extern const char g_netTransSourceFile[];                        // RVA 0x2117a4 (_g_netTransSourceFile)
extern const char g_netTransSetRequiredMsg[];                    // RVA 0x2117d4 (proposed binding)
extern int g_netTransRequiredFlag;                               // RVA 0x315960 (_g_netTransRequiredFlag)
}

extern "C" void __fastcall NetTrans_SetRequiredFlag(void) {
    g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
    g_reportLine = 237;
    Game_Report(0x1000, DR_STR(g_netTransSetRequiredMsg, "Setting required flag"));
    g_netTransRequiredFlag = 1;
}
