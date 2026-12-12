// LP64 override for src/multiplayer_reset_configuration.cpp:
// Clears startLists[6], g_mpEquivCounts[200], mpSlots[200][6], mpEnd[200], and
// mpDefinitionNames[200][6] using their true LP64 sizes instead of comparing
// addresses across separate global variables (which violates ASan redzones).

#include <string.h>

extern "C" {
extern void *startLists[6];
extern unsigned g_mpEquivCounts[200];
extern unsigned mpPending;
extern unsigned mpNamesPending;
extern void *mpSlots[200][6];
extern unsigned mpEnd[200];
extern char *mpDefinitionNames[200][6];
extern unsigned char teamsConfigured;

void __fastcall Multiplayer_ResetConfiguration()
{
    memset(startLists, 0, sizeof(startLists));
    mpPending = 1;
    mpNamesPending = 1;
    memset(g_mpEquivCounts, 0, sizeof(g_mpEquivCounts));
    memset(mpSlots, 0, sizeof(mpSlots));
    memset(mpEnd, 0, sizeof(mpEnd));
    memset(mpDefinitionNames, 0, sizeof(mpDefinitionNames));
    teamsConfigured = 1;
}
}
