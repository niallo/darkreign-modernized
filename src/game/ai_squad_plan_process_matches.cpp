// LP64 override for src/ai_squad_plan_process_matches.cpp (AiSquadPlan_ProcessMatches).
// Aligns AiTeamPlanState LP64 offsets with port/overrides/ai_squad_plan_update.cpp.

#include "linklist.h"

struct AiPlanSquad;
struct AiPlanContext;

struct AiSquadMatchEntry {
    AiPlanSquad *squad;
    unsigned char unknown04[4];
    void *partner;
    unsigned char unknown0c[0x14];
    int onSelectedList;
};

struct SortedPointerList {
    void **entries;
    int count;
    int capacity;
};

struct AiTeamPlanState {
    int number;
    int active;
#ifdef DR_PORT_LP64
    unsigned char unknown08[16];
    int pending;                    // +24
    unsigned char unknown14[3972 - 28];
    int priorityTargetsReady;       // +3972
    int matchScoresReady;           // +3976
    int matchTableReady;            // +3980
    int assignmentsReady;           // +3984
    int remainingAssigned;          // +3988
    unsigned char unknowncc[4];     // +3992
    int priorityLevel;              // +3996
    void *priorityList;             // +4000
    SortedPointerList *matchTable;  // +4008
    LinkList *targetList;           // +4016
    void *selectedMatches;          // +4024
    int matchCursor;                // +4032
    int allocatedWeight;            // +4036
#else
    unsigned char unknown08[8];
    int pending;
    unsigned char unknown14[0xa4];
    int priorityTargetsReady;
    int matchScoresReady;
    int matchTableReady;
    int assignmentsReady;
    int remainingAssigned;
    unsigned char unknowncc[4];
    int priorityLevel;
    unsigned char unknownd4[4];
    SortedPointerList *matchTable;
    LinkList *targetList;
    unsigned char unknowne0[4];
    int matchCursor;
    int allocatedWeight;
#endif
};

extern "C" {
void __fastcall SquadMatchEntry_Delete(AiSquadMatchEntry *entry);
void __fastcall SortedPointerList_Destroy(SortedPointerList *list);
void *__fastcall SortedPointerList_Get(const SortedPointerList *list, int index);
void __fastcall AiSquadPlan_SelectBestMatches(AiPlanContext *context, AiTeamPlanState *team);
int __fastcall AiSquadPlan_ResolveMatchSelection(AiPlanContext *context, AiTeamPlanState *team);
}

extern "C" int __fastcall AiSquadPlan_ProcessMatches(AiPlanContext *context, AiTeamPlanState *team) {
    if (team->assignmentsReady)
        return 0;

    AiSquadPlan_SelectBestMatches(context, team);
    if (AiSquadPlan_ResolveMatchSelection(context, team)) {
        team->assignmentsReady = 1;
        if (team->priorityLevel >= 0 && (team->pending - team->allocatedWeight) > 0) {
            team->priorityTargetsReady = 0;
            team->matchScoresReady = 0;
            team->matchTableReady = 0;
            team->assignmentsReady = 0;
            team->remainingAssigned = 0;
            if (team->matchTable != 0) {
                List_Clear(team->targetList);
                for (int i = 0; i < team->matchTable->count; ++i) {
                    AiSquadMatchEntry *entry = static_cast<AiSquadMatchEntry *>(
                        SortedPointerList_Get(team->matchTable, i));
                    if (!entry->onSelectedList)
                        SquadMatchEntry_Delete(entry);
                }
                SortedPointerList_Destroy(team->matchTable);
                team->matchTable = 0;
            }
        }
    }
    return 1;
}
