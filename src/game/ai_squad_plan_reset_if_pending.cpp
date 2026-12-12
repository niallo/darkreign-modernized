// LP64 override for src/ai_squad_plan_reset_if_pending.cpp (AiSquadPlan_ResetIfPending).
// Uses the LP64 AiTeamPlanState offsets matching port/overrides/ai_squad_plan_update.cpp.

#include "linklist.h"

struct AiPlanSquad;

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
    int pending;
    unsigned char unknown14[3968 - 28];
    int squadsPrepared;
    int priorityTargetsReady;
    int matchScoresReady;
    int matchTableReady;
    int assignmentsReady;
    int remainingAssigned;
    unsigned char unknowncc[4];
    int priorityLevel;
    void *priorityList;
    SortedPointerList *matchTable;
    LinkList *targetList;
    void *selectedMatches;
    int matchCursor;
    int allocatedWeight;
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
}

extern "C" void __fastcall AiSquadPlan_ResetIfPending(AiTeamPlanState *team) {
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
