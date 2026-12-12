// LP64 override for src/ai_96800.cpp (AiSquadPlan_Cleanup).
// Aligns AiTeamPlanState LP64 offsets with src/ai_team_init_strategic_grid.cpp
// and port/overrides/ai_squad_plan_update.cpp:
// squadPlanComplete=268, remainingAssigned=280, priorityList=296,
// matchTable=304, targetList=312, selectedMatches=320.

#include "linklist.h"
#include "squad.h"

struct SortedPointerList {
    void **entries;
    int count;
    int capacity;
};

struct AiTeamPlanState {
#ifdef DR_PORT_LP64
    unsigned char unknown00[3988];
    int remainingAssigned;          // +3988
    unsigned char unknowncc[4000 - 3992];
    SortedPointerList *priorityList; // +4000
    SortedPointerList *matchTable;  // +4008
    LinkList *targetList;           // +4016
    LinkList *selectedMatches;      // +4024
    int matchCursor_pad;            // +4032
    int allocatedWeight_pad;        // +4036
    int squadPlanComplete;          // +4040
#else
    unsigned char unknown00[0xa8];
    int squadPlanComplete;
    unsigned char unknownac[0x1c];
    int remainingAssigned;
    unsigned char unknowncc[0x08];
    SortedPointerList *priorityList;
    SortedPointerList *matchTable;
    LinkList *targetList;
    LinkList *selectedMatches;
#endif
};

extern "C" {
void __fastcall List_Delete(LinkList *list);
void __fastcall SortedPointerList_Destroy(SortedPointerList *list);
void *__fastcall SortedPointerList_Get(const SortedPointerList *list, int index);
}

extern "C" void __fastcall AiSquadPlan_Cleanup(AiTeamPlanState *team) {
    if (team->priorityList) {
        SortedPointerList_Destroy(team->priorityList);
        team->priorityList = 0;
    }

    if (team->targetList) {
        List_Delete(team->targetList);
        team->targetList = 0;
    }

    if (team->matchTable) {
        for (int i = 0; i < team->matchTable->count; ++i) {
            SquadMatchEntry *entry = static_cast<SquadMatchEntry *>(SortedPointerList_Get(team->matchTable, i));
            if (!entry->onSelectedList)
                SquadMatchEntry_Delete(entry);
        }
        SortedPointerList_Destroy(team->matchTable);
        team->matchTable = 0;
    }

    if (team->selectedMatches) {
        for (int i = 0; i < team->selectedMatches->count; ++i) {
            SquadMatchEntry *entry = static_cast<SquadMatchEntry *>(List_At(team->selectedMatches, i));
            if (entry) {
                if (!team->remainingAssigned) {
                    Squad_Delete(entry->squad);
                    entry->squad = 0;
                }
                SquadMatchEntry_Delete(entry);
            }
        }
        List_Delete(team->selectedMatches);
        team->selectedMatches = 0;
    }

    team->squadPlanComplete = 1;
}
