// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x7fd10, 0x80207) (1271 bytes).
// Provenance: queue symbol provisional_sub_7fd10, in D:\Dev\Projects\DarkReign\Endcond.c
// (between Endcond_ExecuteStateActions at 0x7f840 and the team tick dispatcher at 0x80210).
// Advances a team's FSM or EndCondition state table by one 36-tick step, evaluates
// outgoing transitions from the current state, logs/posts transition messages when
// g_enableFsmMessages is set, and triggers entry actions on state transitions.
// When the table or its state list is null and isFsm is false, falls back to the
// inlined all-enemies-defeated check.

#include "genllist.h"
#include "retail_strings.h"
#include "team_data.h"

struct EndcondBuildingResourceSlot {
    int capacity;
    unsigned char reserved[0x1c];
};

struct EndcondBuildingType {
#ifdef DR_PORT_LP64
    unsigned char reserved00[0x1c4];
#else
    unsigned char reserved00[0x184];
#endif
    EndcondBuildingResourceSlot resourceSlots[5];
};

struct EndcondBuilding {
    EndcondBuildingType *type;
    unsigned char reserved04[0x8c];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_144_0[68];
#endif
    int attachedUnit;
};

struct BuildTeamIterator {
    unsigned storage[16];
};

struct EndcondTransition {
    int nextState;          // +0x00
    int delayTicks;         // +0x04
    int maxElapsedTicks;    // +0x08
    int reserved0c;         // +0x0c
    void *condition;        // +0x10
    char name[1];           // +0x14 (inline NUL-terminated label)
};

struct EndcondState {
    GenList *transitions;   // +0x00
};

struct EndcondTable {
    GenList *states;        // +0x00
    int currentState;       // +0x04
    int elapsedTicks;       // +0x08
    int timeLimitTicks;     // +0x0c
};

extern "C" {
extern int g_viewTeam;                       // RVA 0x34d664
extern unsigned char g_enableFsmMessages;    // RVA 0x34f16b
extern unsigned char g_teamLockRelationships;// RVA 0x34f176
extern int g_tacticsUsePrimarySession;       // RVA 0x34f294

extern void *g_msgEndcondCompState;          // RVA 0x318308 (MSG_ENDCONDCOMPSTATE)
extern void *g_msgEndcondNowState;           // RVA 0x31830c (MSG_ENDCONDNOWSTATE)
extern void *g_msgObjectFail;                // RVA 0x318318 (MSG_OBJECTFAIL)
extern int g_endcondTeamDelay[9];            // RVA 0x319200
extern const char g_strFsmTeamTransition[];  // RVA 0x1eabe4 ("FSM Team# %d %d->%d '%s'")
extern const char g_strEndTeamTransition[];  // RVA 0x1eac00 ("End Team# %d %d->%d '%s'")

int __fastcall NetSession_IsActive(void);
int __fastcall Team_GetRelationship(int first, int second);
void __fastcall BuildTeamIterator_Start(BuildTeamIterator *iterator, int team, int relationshipMask);
EndcondBuilding *__fastcall BuildTeamIterator_Next(BuildTeamIterator *iterator);
void *__fastcall GLL_GetCurrentReference(GenList *gll);
void __fastcall provisional_sub_6ac30(GenList *gll);
void __fastcall provisional_sub_6ae90(GenList *gll);
int __fastcall Endcond_EvaluateCondition(int team, void *condition, unsigned char isFsm);
void __fastcall provisional_sub_7f840(EndcondState *state, int team, unsigned char isFsm);
void __fastcall Gamemsg_Play(void *msgDef);
void __cdecl GameMsg_PostFormatted(void *msgDef, ...);
void __cdecl Debug_Log(const char *fmt, ...);
}

static inline int teamUnitCount(int teamIndex)
{
    return *reinterpret_cast<int *>(g_teamData[teamIndex].unknownE0 + 68);
}

static inline int isAlliedVictoryEnabled(void)
{
    return (NetSession_IsActive() || g_tacticsUsePrimarySession) && g_teamLockRelationships;
}

static inline int isResourceBuilding(EndcondBuilding *building)
{
    for (int slot = 0; slot < 5; ++slot) {
        if (building->type->resourceSlots[slot].capacity > 0) {
            return 1;
        }
    }
    return 0;
}

static inline int checkAllEnemiesDefeated(int team)
{
    int alliedVictory = isAlliedVictoryEnabled();
    if (alliedVictory) {
        int allDefeated = 1;
        for (int otherTeam = 0; otherTeam < 8; ++otherTeam) {
            int exemptUnits = 0;
            if (Team_GetRelationship(otherTeam, team) == 4 &&
                Team_GetRelationship(team, otherTeam) == 4) {
                continue;
            }
            BuildTeamIterator iterator;
            BuildTeamIterator_Start(&iterator, otherTeam, 0);
            EndcondBuilding *building;
            while ((building = BuildTeamIterator_Next(&iterator)) != 0) {
                if (isResourceBuilding(building)) {
                    if (building->attachedUnit) {
                        ++exemptUnits;
                    }
                } else {
                    allDefeated = 0;
                }
            }
            if (teamUnitCount(otherTeam) > exemptUnits) {
                allDefeated = 0;
                break;
            }
        }
        return allDefeated != 0;
    } else {
        int allDefeated = 1;
        for (int otherTeam = 0; otherTeam < 8; ++otherTeam) {
            int exemptUnits = 0;
            if (team == otherTeam) {
                continue;
            }
            BuildTeamIterator iterator;
            BuildTeamIterator_Start(&iterator, otherTeam, 0);
            EndcondBuilding *building;
            while ((building = BuildTeamIterator_Next(&iterator)) != 0) {
                if (isResourceBuilding(building)) {
                    if (building->attachedUnit) {
                        ++exemptUnits;
                    }
                } else {
                    allDefeated = 0;
                }
            }
            if (teamUnitCount(otherTeam) > exemptUnits) {
                allDefeated = 0;
                break;
            }
        }
        return allDefeated != 0;
    }
}

extern "C" int __fastcall Endcond_UpdateFsm(EndcondTable *table, int team, unsigned char isFsm)
{
    int result = 2;
    int tickDelta = 36;

    if (!table) {
        if (!isFsm) {
            return checkAllEnemiesDefeated(team);
        }
        return 0;
    }

    if (g_endcondTeamDelay[team] != 0) {
        int consumed = g_endcondTeamDelay[team] < 36 ? g_endcondTeamDelay[team] : 36;
        g_endcondTeamDelay[team] -= consumed;
        tickDelta = 36 - consumed;
    }

    table->elapsedTicks += tickDelta;
    if (table->timeLimitTicks != 0 && table->elapsedTicks >= table->timeLimitTicks) {
        table->timeLimitTicks = 0;
        return 2;
    }

    if (!table->states) {
        if (!isFsm) {
            return checkAllEnemiesDefeated(team);
        }
        return 0;
    }

    GLL_SetPosition(table->states, table->currentState);
    EndcondState *state = (EndcondState *)GLL_GetCurrentReference(table->states);
    if (!state->transitions) {
        return 0;
    }

    provisional_sub_6ac30(state->transitions);
    while (!GLL_OffRight(state->transitions)) {
        EndcondTransition *trans = (EndcondTransition *)GLL_GetCurrentReference(state->transitions);
        if (!trans->maxElapsedTicks || table->elapsedTicks < trans->maxElapsedTicks) {
            int condResult = Endcond_EvaluateCondition(team, trans->condition, isFsm);
            if (condResult == 0) {
                result = 0;
            } else if (condResult == 1) {
                if (g_enableFsmMessages) {
                    if (trans->name[0] != '\0') {
                        Debug_Log(
                            isFsm
                                ? DR_STR(g_strFsmTeamTransition, "FSM Team# %d %d->%d '%s'")
                                : DR_STR(g_strEndTeamTransition, "End Team# %d %d->%d '%s'"),
                            team,
                            table->currentState,
                            trans->nextState,
                            trans->name);
                    }
                    if (!isFsm) {
                        GameMsg_PostFormatted(g_msgEndcondCompState, team, table->currentState);
                        GameMsg_PostFormatted(g_msgEndcondNowState, trans->nextState);
                    }
                }
                if (trans->nextState == 0) {
                    return 1;
                }
                table->currentState = trans->nextState;
                g_endcondTeamDelay[team] += trans->delayTicks;
                GLL_SetPosition(table->states, table->currentState);
                EndcondState *nextState = (EndcondState *)GLL_GetCurrentReference(table->states);
                provisional_sub_7f840(nextState, team, isFsm);
                return 0;
            } else if (condResult == 2) {
                if (g_viewTeam == team) {
                    Gamemsg_Play(g_msgObjectFail);
                }
                result = 2;
            }
        }
        provisional_sub_6ae90(state->transitions);
    }

    return result;
}
