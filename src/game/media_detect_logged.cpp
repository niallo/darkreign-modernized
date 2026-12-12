// GOG 2.1.0.46 decoded RVA [0xd040,0xd0f2). Original name unknown.
// Address labels below reuse admitted data ownership; no new layout is inferred.
#include "game_report.h"
extern "C" {
int __fastcall Media_DetectCd();
extern char g_mcDiffFile[], g_mcDiffMsg[];
extern char g_mcOrigFile[], g_mcOrigMsg[];
extern char g_mcExpFile[], g_mcExpMsg[];
extern char g_mcUnkFile[], g_mcUnkMsg[];
int __fastcall provisional_sub_d040()
{
    int result = Media_DetectCd();
    switch (result) {
    case 0:
        g_reportFile = g_mcDiffFile;
        g_reportLine = 350;
        Game_Report(4, g_mcDiffMsg);
        return result;
    case 1:
        g_reportFile = g_mcOrigFile;
        g_reportLine = 354;
        Game_Report(4, g_mcOrigMsg);
        return result;
    case 2:
        g_reportFile = g_mcExpFile;
        g_reportLine = 358;
        Game_Report(4, g_mcExpMsg);
        return result;
    default:
        g_reportFile = g_mcUnkFile;
        g_reportLine = 362;
        Game_Report(4, g_mcUnkMsg);
        return result;
    }
}
}
