// GOG 2.1.0.46 DKREIGN.EXE RVA [0xd1c0,0xd2e5).
// Provisional no-argument entry; return value is not established by callers.
// Reuse the source-supported logged media detection helper, also inlined in
// the adjacent admitted media checker and mode-transition routine.

#include "game_report.h"

extern "C" {
int __fastcall Media_DetectCd();
extern char g_mcDiffFile[];
extern char g_mcDiffMsg[];
extern char g_mcOrigFile[];
extern char g_mcOrigMsg[];
extern char g_mcExpFile[];
extern char g_mcExpMsg[];
extern char g_mcUnkFile[];
extern char g_mcUnkMsg[];

static inline int detectMediaLogged() {
    int media = Media_DetectCd();
    switch (media) {
    case 0:
        g_reportFile = g_mcDiffFile;
        g_reportLine = 350;
        Game_Report(4, g_mcDiffMsg);
        break;
    case 1:
        g_reportFile = g_mcOrigFile;
        g_reportLine = 354;
        Game_Report(4, g_mcOrigMsg);
        break;
    case 2:
        g_reportFile = g_mcExpFile;
        g_reportLine = 358;
        Game_Report(4, g_mcExpMsg);
        break;
    default:
        g_reportFile = g_mcUnkFile;
        g_reportLine = 362;
        Game_Report(4, g_mcUnkMsg);
        break;
    }
    return media;
}
}

#include "game_error.h"
extern "C" {
extern int g_hasOriginalCd, g_hasExpansionCd;
extern char g_mode2SuccessFile[], g_mode2SuccessMessage[];
extern char g_mode2UnavailableFile[], g_mode2UnavailableMessage[];
extern char g_mode2ErrorFile[], g_mode2ErrorMessage[];
static inline int checkLaunchMedia() {
    int media = detectMediaLogged();
    if (media == 1 && g_hasOriginalCd)
        return 1;
    if (media == 2 && g_hasExpansionCd)
        return 1;
    return 0;
}
void __fastcall provisional_Tactics_c_routine_at_0xd1c0() {
    if (checkLaunchMedia()) {
        g_reportFile = g_mode2SuccessFile;
        g_reportLine = 410;
        Game_Report(4, g_mode2SuccessMessage);
    } else {
        g_reportFile = g_mode2UnavailableFile;
        g_reportLine = 414;
        Game_Report(4, g_mode2UnavailableMessage);
        g_errorFile = g_mode2ErrorFile;
        g_errorLine = 415;
        Game_Error(4, g_mode2ErrorMessage);
    }
}
}
