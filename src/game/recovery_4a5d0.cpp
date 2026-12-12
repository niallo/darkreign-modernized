#include "retail_strings.h"

extern "C" {
extern int ownerClearStates[];
extern const char *g_reportFile;
extern int g_reportLine;
extern void *g_aibuildConstructionCounts[];
extern char ownerClearReportPath[];
extern char ownerClearMessage[];

void __fastcall Game_FreeSlot(void *slot);
void __cdecl Game_Report(int level, const char *message, ...);
}

// GOG 2.1.0.46 DKREIGN.EXE RVA [0x4a5d0, 0x4a61d), size 77 B.
// Queue symbol: provisional_sub_4a5d0. Source: D:\Dev\Projects\DarkReign\Aibuild.c.
extern "C" void __fastcall AIBuild_ConstructionDelete(int teamIndex) {
    if (ownerClearStates[teamIndex] != 1) {
        g_reportFile = DR_STR(ownerClearReportPath, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
        g_reportLine = 621;
        Game_Report(1, DR_STR(ownerClearMessage, "AIBuild_ConstructionDelete called without New\n"));
        return;
    }

    Game_FreeSlot(&g_aibuildConstructionCounts[teamIndex]);
    ownerClearStates[teamIndex] = 0;
}
