// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// RVA [0x8be80, 0x8bff6) (374 bytes), queue symbol provisional_sub_8be80.
// Semantic name: Save_RegisterAiTeam (@Save_RegisterAiTeam@4).
// Registers an AI team record (0x1028 bytes, save tag 0x89) and its owned
// sub-structures for save-game serialization:
//   - team pointer fields (Save_RegisterTeam) and team block (tag 0x89)
//   - unit CLL list at +0x14
//   - squad CLL node list at +0x28 (tag 0x7b)
//   - squad CLL node list at +0x3c (tag 0x7b), each squad block (0x4c, tag 0x29),
//     and each squad's unit CLL list (+0x14)
//   - team goal state at +0x50 (Save_RegisterTeamGoalState)
//   - three unit CLL lists at +0x294, +0x2a8, +0x2bc
//   - two data CLL lists at +0x2d0 and +0x2e4
//   - 2D squad pointer grid at +0x1020 (rows x cols from aibuildWeightCreditTeams)

#include "aibuild_team_lp64.h"
#include "linklist.h"
#include <stddef.h>

struct ListCell {
    void *data;
    ListCell *next;
    ListCell *prev;
};

struct AiSquad {
    unsigned char prefix[0x14];
    ListCell *unitListHead;
    unsigned char suffix[0x34];
};

struct AiTeamGoalState {
    unsigned char raw[AITEAM_LP64_UNASSIGNED_CCS - 152];
};

struct AiTeam {
    int number;
    int active;
    LinkList unitList;               // LP64: 8..47
    LinkList squadRefList;           // LP64: 48..87
    LinkList ownedSquadList;         // LP64: 88..127
    unsigned char preGoalState[152 - 128];
    AiTeamGoalState goalState;       // LP64: 152..647
    LinkList extraUnitListA;         // LP64: 648
    LinkList extraUnitListB;         // LP64: 688
    LinkList extraUnitListC;         // LP64: 728
    LinkList dataLists[2];           // LP64: 768, 808
    unsigned char tail[AITEAM_LP64_SQUAD_GRID - AITEAM_LP64_PROVISIONAL_AMOUNT];
    AiSquad ***squadGrid;            // LP64: 4552
    unsigned int tailWord;           // LP64: 4560
};
#ifdef DR_PORT_LP64
static_assert(offsetof(AiTeam, extraUnitListA) == AITEAM_LP64_UNASSIGNED_CCS, "LP64 extraUnitListA");
static_assert(offsetof(AiTeam, extraUnitListB) == AITEAM_LP64_UNASSIGNED_TRANSPORTS, "LP64 extraUnitListB");
static_assert(offsetof(AiTeam, extraUnitListC) == AITEAM_LP64_ASSIGNED_TRANSPORTS, "LP64 extraUnitListC");
static_assert(offsetof(AiTeam, dataLists) == AITEAM_LP64_RESOURCE_BUILDINGS_0, "LP64 dataLists");
static_assert(offsetof(AiTeam, squadGrid) == AITEAM_LP64_SQUAD_GRID, "LP64 squadGrid");
static_assert(sizeof(AiTeam) == AITEAM_LP64_SIZE, "LP64 sizeof(AiTeam)");
#endif

struct AiMapContext {
    void *teams[9];
    int rows;
    int cols;
};

extern "C" {
extern AiMapContext *creditTeams;

void __fastcall Save_RegisterTeam(AiTeam *team);
void __fastcall Save_RegisterSquadCllNode(ListCell *node);
void __fastcall Save_RegisterSquad(AiSquad *squad);
void __fastcall Save_RegisterUnitCllNodes(ListCell *head);
void __fastcall Save_RegisterDataCllNodes(ListCell *head);
void __fastcall Save_RegisterTeamGoalState(AiTeamGoalState *goalState);
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);
void __fastcall Save_RegisterBlock(int mode, void *data, int tag, unsigned size);
}

extern "C" void __fastcall Save_RegisterAiTeam(AiTeam *team) {
    ListCell *node;
    AiSquad *squad;

    Save_RegisterTeam(team);
    Save_RegisterBlock(0, team, 0x89, sizeof(AiTeam));

    Save_RegisterUnitCllNodes(team->unitList.head);

    for (node = team->squadRefList.head; node != 0; node = node->next) {
        Save_RegisterSquadCllNode(node);
        Save_RegisterBlock(0, node, 0x7b, sizeof(ListCell));
    }

    for (node = team->ownedSquadList.head; node != 0; node = node->next) {
        Save_RegisterSquadCllNode(node);
        Save_RegisterBlock(0, node, 0x7b, sizeof(ListCell));
        squad = reinterpret_cast<AiSquad *>(node->data);
        Save_RegisterSquad(squad);
        Save_RegisterBlock(0, squad, 0x29, sizeof(AiSquad));
        Save_RegisterUnitCllNodes(squad->unitListHead);
    }

    Save_RegisterTeamGoalState(&team->goalState);

    Save_RegisterUnitCllNodes(team->extraUnitListA.head);
    Save_RegisterUnitCllNodes(team->extraUnitListB.head);
    Save_RegisterUnitCllNodes(team->extraUnitListC.head);

    for (int i = 0; i < 2; ++i) {
        Save_RegisterDataCllNodes(team->dataLists[i].head);
    }

    AiSquad ***squadGrid = team->squadGrid;
    if (squadGrid != 0) {
        for (int row = 0; row < creditTeams->rows; ++row) {
            Save_RegisterPointer(&squadGrid[row], squadGrid[row], 0x01);
            for (int col = 0; col < creditTeams->cols; ++col) {
                Save_RegisterPointer(&squadGrid[row][col], squadGrid[row][col], 0x29);
            }
            Save_RegisterBlock(0, squadGrid[row], 0x01, creditTeams->cols * sizeof(AiSquad *));
        }
        Save_RegisterBlock(0, squadGrid, 0x01, creditTeams->rows * sizeof(AiSquad **));
    }
}
