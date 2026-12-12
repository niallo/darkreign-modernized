// LP64 override for src/ai_squad_plan_reset_match_table.cpp (AiSquadPlan_ResetMatchTable).
// Uses the LP64 AiTeamPlanState offsets matching port/overrides/ai_squad_plan_update.cpp.

#include "linklist.h"
#include "squad.h"

struct SortedPointerList {
    void **entries;
    int count;
    int capacity;
};

struct AiTeamPlanState {
#ifdef DR_PORT_LP64
    unsigned char unknown00[3972];
    int matchCursor;          // +3972 (priorityTargetsReady)
    int matchPassCount;       // +3976 (matchScoresReady)
    int matchCandidateIndex;  // +3980 (matchTableReady)
    int matchSelectedCount;   // +3984 (assignmentsReady)
    int remainingAssigned;    // +3988
    unsigned char unknowncc[16];
    SortedPointerList *matchTable; // +4008
    LinkList *targetList;          // +4016
#else
    unsigned char unknown00[0xb8];
    int matchCursor;
    int matchPassCount;
    int matchCandidateIndex;
    int matchSelectedCount;
    int remainingAssigned;
    unsigned char unknowncc[0x0c];
    SortedPointerList *matchTable;
    LinkList *targetList;
#endif
};

extern "C" {
void __fastcall List_Clear(LinkList *list);
void __fastcall SortedPointerList_Destroy(SortedPointerList *list);
void *__fastcall SortedPointerList_Get(const SortedPointerList *list, int index);
}

extern "C" void __fastcall AiSquadPlan_ResetMatchTable(AiTeamPlanState *team) {
    team->matchCursor = 0;
    team->matchPassCount = 0;
    team->matchCandidateIndex = 0;
    team->matchSelectedCount = 0;
    team->remainingAssigned = 0;

    if (team->matchTable) {
        List_Clear(team->targetList);
        for (int i = 0; i < team->matchTable->count; ++i) {
            SquadMatchEntry *entry = static_cast<SquadMatchEntry *>(SortedPointerList_Get(team->matchTable, i));
            if (!entry->onSelectedList)
                SquadMatchEntry_Delete(entry);
        }
        SortedPointerList_Destroy(team->matchTable);
        team->matchTable = 0;
    }
}
