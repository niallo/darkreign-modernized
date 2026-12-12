// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x7d480, 0x7d53f) (191 bytes).
// Source unit: Endcond.c (queue symbol: @provisional_sub_7d480@0).
// Semantic name: Endcond_Shutdown (called during ordered shutdown at RVA 0xe66a).
// Destroys per-team win-condition and team-state tables (g_endcondWinConditions
// at 0x319230 and g_endcondTeamStates at 0x3191d0) and frees per-team endcond
// path strings (endcond_paths at 0x317a90) across all 9 teams.

#include "genllist_types.h"

struct EndcondTeamCondition {
    GenList *states;       // +0x00
    void *currentState;    // +0x04
    int elapsedTicks;      // +0x08
    int timeLimitTicks;    // +0x0c
    char *description;     // +0x10
};

extern "C" {
EndcondTeamCondition *g_endcondWinConditions[9] = {}; // RVA 0x319230
EndcondTeamCondition *g_endcondTeamStates[9] = {};    // RVA 0x3191d0
extern char *endcond_paths[9];                          // RVA 0x317a90

void __fastcall Game_FreeSlot(void *slot);              // RVA 0x262e0
void __fastcall GLL_Destroy(GenList *gll, void (__fastcall *destroy)(void *)); // RVA 0x6a2a0
void __fastcall Endcond_DestroyState(void *state);      // RVA 0x7d7f0
}

static inline void __fastcall Endcond_DestroyTeamCondition(EndcondTeamCondition *table)
{
    if (table->states) {
        GLL_Destroy(table->states, Endcond_DestroyState);
    }
    table->states = 0;
    table->currentState = 0;
    if (table->description) {
        Game_FreeSlot(&table->description);
    }
    Game_FreeSlot(&table);
}

extern "C" void __fastcall Endcond_Shutdown(void)
{
    int team;

    for (team = 0; team < 9; ++team) {
        if (g_endcondWinConditions[team]) {
            Endcond_DestroyTeamCondition(g_endcondWinConditions[team]);
        }
        if (g_endcondTeamStates[team]) {
            Endcond_DestroyTeamCondition(g_endcondTeamStates[team]);
        }
    }

    for (team = 0; team < 9; ++team) {
        if (endcond_paths[team]) {
            Game_FreeSlot(&endcond_paths[team]);
        }
    }
}
