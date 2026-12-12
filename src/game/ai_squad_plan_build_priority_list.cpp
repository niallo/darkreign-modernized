// LP64 override for src/ai_squad_plan_build_priority_list.cpp (AiSquadPlan_BuildPriorityList).
// Aligns AiTeamPlanState LP64 offsets with src/ai_team_init_strategic_grid.cpp:
// grid=216, squadsPrepared=260, priorityIndex=288, priorityList=296,
// matchTable=304, targetList=312, selectedMatches=320.

#include "linklist.h"

struct SortedPointerList {
    void **entries;
    int count;
    int capacity;
};

struct AiGridCell {
    float priority;                 // +0x00
    float rawPriority;              // +0x04
    unsigned char unknown08[0x5c];
    int closed;                     // +0x64
    int goalCategory;               // +0x68
};

struct AiTeamPlanState {
#ifdef DR_PORT_LP64
    unsigned char unknown00[144];
    double maxMatchScore;           // +144 (free 8B slot after ai_player @ 136)
    unsigned char unknown_grids[192 - 152]; // 152..191 holds grassfire grids
    double minMatchScore;           // +192 (free 8B slot before maximum @ 200)
    unsigned char unknown60[216 - 200];
    AiGridCell ***grid;             // +216
    unsigned char unknown90[3968 - 224];
    int squadsPrepared;             // +3968
    unsigned char unknownb8[24];
    int priorityIndex;              // +3996
    SortedPointerList *priorityList; // +4000
    SortedPointerList *matchTable;  // +4008
    LinkList *targetList;           // +4016
    LinkList *selectedMatches;      // +4024
#else
    unsigned char unknown00[0x50];
    int maxMatchScore;              // +0x50
    unsigned char unknown54[0x04];
    double minMatchScore;           // +0x58
    unsigned char unknown60[0x2c];
    AiGridCell ***grid;             // +0x8c
    unsigned char unknown90[0x24];
    int squadsPrepared;             // +0xb4
    unsigned char unknownb8[0x18];
    int priorityIndex;              // +0xd0
    SortedPointerList *priorityList; // +0xd4
    SortedPointerList *matchTable;  // +0xd8
    LinkList *targetList;           // +0xdc
    LinkList *selectedMatches;      // +0xe0
#endif
};

struct AiPlanContext {
    AiTeamPlanState *teams[9];      // +0x00
    int rows;                       // +0x24 (LP64: +72)
    int cols;                       // +0x28 (LP64: +76)
};

extern "C" {
LinkList *__fastcall List_Create(void);
SortedPointerList *__fastcall SortedPointerList_Create(int capacity);
int __fastcall SortedPointerList_Insert(SortedPointerList *list, void *value, double score);
void __fastcall SquadMatch_EvaluateCellWeights(
    AiPlanContext *context, AiTeamPlanState *team, AiGridCell *cell, int row, int col);
void __fastcall AiSquadPlan_ComputeMatch(
    AiPlanContext *context, AiTeamPlanState *team, AiGridCell *cell, int row, int col);
double __fastcall AiSquadPlan_ScoreMatrix(
    AiPlanContext *context, AiTeamPlanState *team, AiGridCell *cell, int row, int col);
}

extern "C" int __fastcall AiSquadPlan_BuildPriorityList(
    AiPlanContext *context, AiTeamPlanState *team) {
    if (team->squadsPrepared)
        return 0;

    team->minMatchScore = 1000000000.0;
    team->maxMatchScore = -1000000000;
    team->priorityList = SortedPointerList_Create(context->rows * context->cols);

    for (int row = 0; row < context->rows; ++row) {
        for (int col = 0; col < context->cols; ++col) {
            AiGridCell *cell = team->grid[row][col];
            AiSquadPlan_ComputeMatch(context, team, cell, row, col);
            cell->rawPriority = 0.0f;
            if (cell->goalCategory != 0) {
                double score = AiSquadPlan_ScoreMatrix(context, team, cell, row, col);
                if (cell->goalCategory != 0) {
                    cell->priority = -1000000000.0f;
                    SquadMatch_EvaluateCellWeights(context, team, cell, row, col);
                    SortedPointerList_Insert(team->priorityList, cell, score);
                }
            }
            cell->closed = 0;
        }
    }

    team->priorityIndex = team->priorityList->count - 1;
    team->selectedMatches = List_Create();
    team->targetList = List_Create();
    return 0;
}
