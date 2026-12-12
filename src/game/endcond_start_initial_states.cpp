// GOG 2.1.0.46 DKREIGN.EXE, RVA 0x80390..0x8043a (170 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Endcond.c (between 0x802e0 and
// Endcond_LoadAIPs at 0x80440; former queue symbol @provisional_sub_80390@0).
// Semantic name: Endcond_StartInitialStates (original symbol name unresolved).
// Initializes the first state for each team's win-condition table (isFsm = 0)
// and team-state/FSM table (isFsm = 1): rewinds the state list to its first
// entry, executes that state's entry actions, clears the critical-destroy
// counter, and marks critical destroy targets on its outgoing transitions.

#include "genllist_types.h"

struct EndcondState {
    GenList *transitions;
};

struct EndcondTable {
    GenList *states;
};

typedef int (__fastcall *GenListVisitor)(int data, int index);

extern "C" {

extern EndcondTable *g_endcondWinConditions[9]; // RVA 0x319230
extern EndcondTable *g_endcondTeamStates[9];    // RVA 0x3191d0
extern int g_endcondCriticalDestroyCount;       // RVA 0x318b54

void __fastcall provisional_sub_6ac30(GenList *gll);
void *__fastcall GLL_GetCurrentReference(GenList *gll);
int __fastcall GLL_Visit(GenList *gll, GenListVisitor visit);
void __fastcall provisional_sub_7f840(EndcondState *state, int team, unsigned char isFsm);
int __fastcall Endcond_MarkTransitionCriticalDestroyTargets(int transitionData, int index);

static inline void markCriticalDestroyTargetsForState(EndcondState *state)
{
    g_endcondCriticalDestroyCount = 0;
    if (state->transitions) {
        GLL_Visit(state->transitions, Endcond_MarkTransitionCriticalDestroyTargets);
    }
}

void __fastcall Endcond_StartInitialStates(void)
{
    int team;
    EndcondState *state;

    for (team = 0; team < 9; ++team) {
        if (g_endcondWinConditions[team] && g_endcondWinConditions[team]->states) {
            provisional_sub_6ac30(g_endcondWinConditions[team]->states);
            state = (EndcondState *)GLL_GetCurrentReference(g_endcondWinConditions[team]->states);
            provisional_sub_7f840(state, team, 0);
            markCriticalDestroyTargetsForState(state);
        }

        if (g_endcondTeamStates[team] && g_endcondTeamStates[team]->states) {
            provisional_sub_6ac30(g_endcondTeamStates[team]->states);
            state = (EndcondState *)GLL_GetCurrentReference(g_endcondTeamStates[team]->states);
            provisional_sub_7f840(state, team, 1);
            markCriticalDestroyTargetsForState(state);
        }
    }
}

}
