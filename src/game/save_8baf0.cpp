// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// RVA [0x8baf0, 0x8bd3c) (588 bytes), queue symbol @Save_RegisterTeamGoalState@4.
// Source unit clues: Ai.c (adjacent to Save_RegisterAiTeamMapGrid at 0x8ba10 and
// Save_RegisterAiSquadGrid at 0x8bd80; called from 0x8bf10, 0x8c0f3, 0x8c8a0
// with &team->goalState at team+0x50).
// Registers an AI team's goal-state sub-structures for save-game serialization:
//   - team map grid (via Save_RegisterAiTeamMapGrid)
//   - VALIDGOALSCLLHEADER (0x78) / VALIDGOALSCLLNODE (0x77) list
//   - GOODMATCHESCLLHEADER (0x7a) / GOODMATCHESCLLNODE (0x79) / squad_matching (0x86) list
//   - four 2D ULONG (0x03) score grids dimensioned by aibuildWeightCreditTeams->rows x cols
//   - TEAM_MAPGRIDSORTLISTHEADER (0x72/0x73) and SQUAD_MATCHINGSORTLISTHEADER (0x74/0x75)

#include "linklist.h"
#include "save.h"

struct ListCell {
    void *data;
    ListCell *next;
    ListCell *prev;
};

struct TeamMapGrid;
struct TeamMapGridSortListHeader;
struct SquadMatchingSortListHeader;

struct AiSquadMatching {
    unsigned char raw[0x24];
};

struct AiMapContext {
    void *teams[9];
    int rows;
    int cols;
};

struct AiTeamGoalState {
    unsigned char prefix[0x3c];
    TeamMapGrid ***teamMapGrid;                         // +0x3c
    unsigned long **scoreGridA;                         // +0x40
    unsigned long **scoreGridB;                         // +0x44
    unsigned long reservedSlot;                         // +0x48
    unsigned long **scoreGridC;                         // +0x4c
    unsigned long **scoreGridD;                         // +0x50
    unsigned char middlePadding[0x30];                  // +0x54..+0x83
    TeamMapGridSortListHeader *teamMapGridSortList;     // +0x84
    SquadMatchingSortListHeader *squadMatchingSortList; // +0x88
    LinkList *validGoalsList;                           // +0x8c
    LinkList *goodMatchesList;                          // +0x90
};

extern "C" {
// Bound .data global at RVA 0x1eb7e8 (AI map context holding teams[9], rows, cols).
extern AiMapContext *creditTeams;

// Already-claimed callees:
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag); // RVA 0x8e250
void __fastcall Save_RegisterAiTeamMapGrid(TeamMapGrid ***grid);              // RVA 0x8ba10

// Semantic aliases for existing Save.c dispatch-table pointer-registration handlers:
void __fastcall Save_RegisterValidGoalsCllNode(ListCell *node);       // RVA 0x812c0 (alias @provisional_812c0@4, tag 0x77)
void __fastcall Save_RegisterValidGoalsCllHeader(LinkList *list);     // RVA 0x812f0 (alias @provisional_812f0@4, tag 0x78)
void __fastcall Save_RegisterGoodMatchesCllNode(ListCell *node);      // RVA 0x81320 (alias @provisional_81320@4, tag 0x79)
void __fastcall Save_RegisterGoodMatchesCllHeader(LinkList *list);    // RVA 0x81350 (alias @provisional_81350@4, tag 0x7a)
void __fastcall Save_RegisterSquadMatching(AiSquadMatching *match);   // RVA 0x80e40 (alias @provisional_80e40@4, tag 0x86)

// Unbound callees (pending binding review):
void __fastcall Save_RegisterTeamMapGridSortList(TeamMapGridSortListHeader *sortList);       // RVA 0x8b850 (tags 0x72/0x73)
void __fastcall Save_RegisterSquadMatchingSortList(SquadMatchingSortListHeader *sortList);   // RVA 0x8b8e0 (tags 0x74/0x75)
}

static inline void RegisterUlongGrid(unsigned long **grid, int rows, int cols) {
    if (grid != 0) {
        for (int row = 0; row < rows; ++row) {
            Save_RegisterPointer(&grid[row], grid[row], 0x01);
            Save_RegisterBlock(0, grid[row], 0x03, cols * sizeof(unsigned long));
        }
        Save_RegisterBlock(0, grid, 0x01, rows * sizeof(unsigned long *));
    }
}

extern "C" void __fastcall Save_RegisterTeamGoalState(AiTeamGoalState *goalState) {
    Save_RegisterAiTeamMapGrid(goalState->teamMapGrid);

    if (goalState->validGoalsList != 0) {
        Save_RegisterValidGoalsCllHeader(goalState->validGoalsList);
        Save_RegisterBlock(0, goalState->validGoalsList, 0x78, sizeof(LinkList));
        for (ListCell *node = goalState->validGoalsList->head; node != 0; node = node->next) {
            Save_RegisterValidGoalsCllNode(node);
            Save_RegisterBlock(0, node, 0x77, sizeof(ListCell));
        }
    }

    if (goalState->goodMatchesList != 0) {
        Save_RegisterGoodMatchesCllHeader(goalState->goodMatchesList);
        Save_RegisterBlock(0, goalState->goodMatchesList, 0x7a, sizeof(LinkList));
        for (ListCell *node = goalState->goodMatchesList->head; node != 0; node = node->next) {
            Save_RegisterGoodMatchesCllNode(node);
            Save_RegisterBlock(0, node, 0x79, sizeof(ListCell));
            AiSquadMatching *match = reinterpret_cast<AiSquadMatching *>(node->data);
            if (match != 0) {
                Save_RegisterSquadMatching(match);
                Save_RegisterBlock(0, match, 0x86, sizeof(AiSquadMatching));
            }
        }
    }

    int cols = creditTeams->cols;
    int rows = creditTeams->rows;
    RegisterUlongGrid(goalState->scoreGridA, rows, cols);
    RegisterUlongGrid(goalState->scoreGridB, rows, cols);
    RegisterUlongGrid(goalState->scoreGridC, rows, cols);
    RegisterUlongGrid(goalState->scoreGridD, rows, cols);

    Save_RegisterTeamMapGridSortList(goalState->teamMapGridSortList);
    Save_RegisterSquadMatchingSortList(goalState->squadMatchingSortList);
}
