// LP64 override for src/ai_team_init_strategic_grid.cpp (AiTeam_InitStrategicGrid).
// Places AiSquadPlan lists at LP64 offsets 4000..4024 (avoiding aibuild at 236..2000).

#include "dr_types.h"
#include <stddef.h>
#include <string.h>

struct Squad;
struct SortedPointerList;
struct LinkList;

struct AiStrategicCell {
    unsigned char unknown00[0x14];
    int dangerBits;             // +0x14
    unsigned char unknown18[0x34 - 0x18];
    int friendlyWeightBits;     // +0x34
    int strategicWeight;        // +0x38
    int strategicMetricA;       // +0x3c
    int strategicMetricB;       // +0x40
    short x;                    // +0x44
    short y;                    // +0x46
    unsigned char unknown48[0x60 - 0x48];
    Squad *squad;               // +0x60
    unsigned char unknown64[0x6c - 0x64];
    int state;                  // +0x6c
    unsigned char direction;    // +0x70
    unsigned char padding71[3]; // +0x71..+0x73
};

struct AiTeam {
#ifdef DR_PORT_LP64
    unsigned char unknown00[208];
    int grid_rows;                      // +208
    int grid_cols;                      // +212
    AiStrategicCell ***cells;           // +216
    unsigned char unknown90[3968 - 224];
    int squadPlanFlags[8];              // +3968..+3999
    SortedPointerList *priorityList;    // +4000
    SortedPointerList *matchTable;      // +4008
    LinkList *targetList;               // +4016
    LinkList *selectedMatches;          // +4024
    int matchCursor;                    // +4032
    int allocatedWeight;                // +4036
    int squadPlanComplete;              // +4040
#else
    unsigned char unknown00[0x84];
    int grid_rows;                      // +0x84
    int grid_cols;                      // +0x88
    AiStrategicCell ***cells;           // +0x8c
    unsigned char unknown90[0xd4 - 0x90];
    SortedPointerList *priorityList;    // +0xd4
    SortedPointerList *matchTable;      // +0xd8
    LinkList *targetList;               // +0xdc
    LinkList *selectedMatches;          // +0xe0
#endif
};

extern "C" {
void *__fastcall Game_Allocate(unsigned int size);
void ***__fastcall NR_Ptr_Matrix(int firstRow, int lastRow, int firstCol, int lastCol);
void __fastcall AiSquadPlan_ResetState(AiTeam *team);
}

extern "C" void __fastcall AiTeam_InitStrategicGrid(AiTeam *team, int cols, int rows) {
    int row;
    int col;

    team->grid_cols = cols;
    team->grid_rows = rows;
    AiSquadPlan_ResetState(team);
#ifdef DR_PORT_LP64
    memset(team->squadPlanFlags, 0, sizeof(team->squadPlanFlags));
    team->matchCursor = 0;
    team->allocatedWeight = 0;
    team->squadPlanComplete = 0;
#endif

    team->cells = (AiStrategicCell ***)NR_Ptr_Matrix(0, team->grid_rows - 1, 0, team->grid_cols - 1);

    for (row = 0; row < team->grid_rows; ++row) {
        for (col = 0; col < team->grid_cols; ++col) {
            AiStrategicCell *cell = (AiStrategicCell *)Game_Allocate(sizeof(AiStrategicCell));
            memset(cell, 0, sizeof(AiStrategicCell));
            cell->x = (short)col;
            cell->y = (short)row;
            team->cells[row][col] = cell;
        }
    }

    team->matchTable = 0;
    team->selectedMatches = 0;
    team->targetList = 0;
    team->priorityList = 0;
}
