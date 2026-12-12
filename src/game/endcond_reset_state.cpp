#include <string.h>

extern "C" {
extern void *endcond_paths[9];           // RVA 0x317a90
extern void *g_endcondTeamStates[9];     // RVA 0x3191d0
extern void *g_endcondWinConditions[9];  // RVA 0x319230
extern int g_endcondFlags_319258[2];     // RVA 0x319258 (2 DWORDs: 0x319258, 0x31925c)
extern int g_endcondCurrentTeam;         // RVA 0x1ea3a8
extern int g_endcondTickCounter;         // RVA 0x1ea3ac
extern int g_endcondDeadItemCount;       // RVA 0x319254

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x7d430 (66 B, Endcond.c; legacy binding @provisional_sub_7d430@0).
void __fastcall Endcond_ResetState(void) {
    memset(endcond_paths, 0, sizeof(endcond_paths));
    memset(g_endcondTeamStates, 0, sizeof(g_endcondTeamStates));
    memset(g_endcondWinConditions, 0, sizeof(g_endcondWinConditions));
    g_endcondCurrentTeam = 0;
    g_endcondTickCounter = 0;
    memset(g_endcondFlags_319258, 0, sizeof(g_endcondFlags_319258));
    g_endcondDeadItemCount = 0;
}
}
