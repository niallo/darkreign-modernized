// LP64 override for src/aisquadplan_collect_priority_targets.cpp.
// Aligns AiTeamPlanState LP64 offsets with src/ai_team_init_strategic_grid.cpp:
// priorityTargetsReady=264, priorityIndex=288, priorityList=296,
// matchTable=304, targetList=312.

#include "linklist.h"

struct SortedPointerList {
    void **entries;             // +0x00
    int count;                  // +0x04
    int capacity;               // +0x08
};

struct AiPlanSquad {
    unsigned char unknown00[0x38];
    int flyerAttackWeight;      // +0x38
    int groundAttackWeight;     // +0x3c
    int isLocked;               // +0x40
};

struct AiGridCell {
    unsigned char unknown00[0x48];
    int assignedAirWeight;      // +0x48
    int assignedGroundWeight;   // +0x4c
    unsigned char unknown50[0x10];
    AiPlanSquad *squad;         // +0x60
};

struct AiTeamPlanState {
#ifdef DR_PORT_LP64
    unsigned char unknown00[3972];
    int priorityTargetsReady;       // +3972
    unsigned char unknownbc[20];
    int priorityIndex;              // +3996
    SortedPointerList *priorityList; // +4000
    SortedPointerList *matchTable;  // +4008
    LinkList *targetList;           // +4016
#else
    unsigned char unknown00[0xb8];
    int priorityTargetsReady;       // +0xb8
    unsigned char unknownbc[0x14];
    int priorityIndex;              // +0xd0
    SortedPointerList *priorityList; // +0xd4
    unsigned char unknownd8[0x04];
    LinkList *targetList;           // +0xdc
#endif
};

extern "C" {
ListCell *__fastcall List_Append(LinkList *list, void *value);
void *__fastcall SortedPointerList_Get(const SortedPointerList *list, int index);
}

static inline int isCellSatisfied(AiGridCell *cell) {
    if (cell->squad &&
        cell->assignedAirWeight <= cell->squad->flyerAttackWeight &&
        cell->assignedGroundWeight <= cell->squad->groundAttackWeight) {
        return 1;
    }
    return 0;
}

extern "C" void __fastcall AiSquadPlan_CollectPriorityTargets(AiTeamPlanState *team) {
    int index;
    int foundUnsatisfied = 0;
    int done = 0;

    if (team->priorityTargetsReady) {
        return;
    }

    index = team->priorityIndex;
    while (index >= 0 && !foundUnsatisfied) {
        AiGridCell *cell = static_cast<AiGridCell *>(
            SortedPointerList_Get(team->priorityList, index));
        int satisfied = isCellSatisfied(cell);
        if (satisfied) {
            cell->squad->isLocked = 1;
            --index;
        } else {
            foundUnsatisfied = 1;
        }
    }

    if (foundUnsatisfied) {
        while (index >= 0 && !done) {
            AiGridCell *cell = static_cast<AiGridCell *>(
                SortedPointerList_Get(team->priorityList, index));
            int satisfied = isCellSatisfied(cell);
            if (!satisfied) {
                List_Append(team->targetList, cell);
                --index;
            } else {
                done = 1;
            }
        }
    }

    team->priorityTargetsReady = 1;
    team->priorityIndex = index;
}
