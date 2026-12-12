// Independently recovered from GOG 2.1.0.46 DKREIGN.EXE, RVA [0x85950, 0x85a3d) (237 B).
// Queue hint: @f_85950@0 (Save.c end-condition save registration, called from 0x8e862).
// Registers end-condition globals, the dead-item table, per-team unit/building/delay
// counters, and each team's win-condition and team-state trees via Save_RegisterConditionState.
#include "save.h"

struct EndCondHeader;

struct EndcondDeadItem {
    int itemId;
    int killerTeam;
};

extern "C" {
extern int g_endcondCurrentTeam;               // RVA 0x1ea3a8
extern int g_endcondTickCounter;               // RVA 0x1ea3ac
extern int g_endcondDeadItemCount;             // RVA 0x319254
extern int g_endcondCriticalDestroyCount;      // RVA 0x318b54
extern EndcondDeadItem g_endcondDeadItems[200]; // RVA 0x318b90

extern int g_endcondTeamUnitCounts[9];         // RVA 0x318b30
extern int g_endcondTeamBuildingCounts[9];     // RVA 0x318ad0
extern int g_endcondEnemyUnitCounts[9];        // RVA 0x318b00
extern int g_endcondEnemyBuildingCounts[9];    // RVA 0x318b60
extern int g_endcondTeamDelay[9];              // RVA 0x319200
extern EndCondHeader *g_endcondWinConditions[9]; // RVA 0x319230
extern EndCondHeader *g_endcondTeamStates[9];    // RVA 0x3191d0

void __fastcall Save_RegisterConditionState(EndCondHeader **headerSlot); // RVA 0x85860
}

extern "C" void __fastcall Save_RegisterEndConditions() {
    int team;

    Save_RegisterBlock(1, &g_endcondCurrentTeam, 3, sizeof(g_endcondCurrentTeam));
    Save_RegisterBlock(1, &g_endcondTickCounter, 3, sizeof(g_endcondTickCounter));
    Save_RegisterBlock(1, &g_endcondDeadItemCount, 3, sizeof(g_endcondDeadItemCount));
    Save_RegisterBlock(1, &g_endcondCriticalDestroyCount, 3, sizeof(g_endcondCriticalDestroyCount));
    Save_RegisterBlock(1, g_endcondDeadItems, 0, sizeof(g_endcondDeadItems));

    for (team = 0; team < 9; ++team) {
        Save_RegisterBlock(1, &g_endcondTeamUnitCounts[team], 3, sizeof(g_endcondTeamUnitCounts[team]));
        Save_RegisterBlock(1, &g_endcondTeamBuildingCounts[team], 3, sizeof(g_endcondTeamBuildingCounts[team]));
        Save_RegisterBlock(1, &g_endcondEnemyUnitCounts[team], 3, sizeof(g_endcondEnemyUnitCounts[team]));
        Save_RegisterBlock(1, &g_endcondEnemyBuildingCounts[team], 3, sizeof(g_endcondEnemyBuildingCounts[team]));
        Save_RegisterBlock(1, &g_endcondTeamDelay[team], 3, sizeof(g_endcondTeamDelay[team]));
        Save_RegisterConditionState(&g_endcondWinConditions[team]);
        Save_RegisterConditionState(&g_endcondTeamStates[team]);
    }
}
