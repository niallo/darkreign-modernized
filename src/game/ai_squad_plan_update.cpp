// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// RVA [0x97ce0, 0x97fc5) (741 bytes), provisional_sub_97ce0 / @routine_97ce0@8.
// Profile: vc42-squad.
// Semantic names and struct layouts are provisional except where shared headers
// or retail evidence establish them.

#include "linklist.h"

struct AiGridCell {
    unsigned char unknown00[4];
    float rawScore;
    float activeScore;
};

struct AiPlanSquad {
    unsigned char unknown00[4];
    short centerX;
    short centerY;
    LinkList members;
    int assignedCount;
    int reservedCount;
    int availableCount;
    int remainingCount;
    void *partner;
    int field30;
    int totalWeight;
    int flyerAttackWeight;
    int groundAttackWeight;
    int matchState0;
    int matchState1;
    void *owner;
};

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
    unsigned char unknown14[88 - 28];
    LinkList squads;                // +88 (40B -> 128, matches AiTeam::active_squads)
    unsigned char unknown30[144 - 128];
    double maxGridScore;            // +144
    unsigned char unknown_grids[192 - 152];
    double minGridScore;            // +192
    unsigned char unknown70[216 - 200];
    AiGridCell ***grid;             // +216
    unsigned char unknown90[3968 - 224];
#else
    unsigned char unknown08[8];
    int pending;
    unsigned char unknown14[8];
    LinkList squads;
    unsigned char unknown30[0x30];
    double maxGridScore;
    double minGridScore;
    unsigned char unknown70[0x1c];
    AiGridCell ***grid;
    unsigned char unknown90[0x24];
#endif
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
};

struct AiPlanContext {
    AiTeamPlanState *teams[9];
    int rows;
    int cols;
};

extern "C" {
extern const float g_squadMatchMinScore; // -500000000.0f at .rdata RVA 0x1b23b0
void __fastcall Squad_UpdateCenter(AiPlanSquad *squad);
void __fastcall SquadMatchEntry_Delete(AiSquadMatchEntry *entry);
SortedPointerList *__fastcall SortedPointerList_Create(int capacity);
void __fastcall SortedPointerList_Destroy(SortedPointerList *list);
void *__fastcall SortedPointerList_Get(const SortedPointerList *list, int index);
void __fastcall AiSquadPlan_Cleanup(AiTeamPlanState *team);

// Unbound direct callees in the same retail module (0x97170..0x97ac0):
void __fastcall AiSquadPlan_BuildPriorityList(AiPlanContext *context, AiTeamPlanState *team);
void __fastcall AiSquadPlan_CollectPriorityTargets(AiTeamPlanState *team);
int __fastcall SquadMatch_BuildCandidateList(AiPlanContext *context, AiTeamPlanState *team);
void __fastcall AiSquadPlan_SelectBestMatches(AiPlanContext *context, AiTeamPlanState *team);
int __fastcall AiSquadPlan_ResolveMatchSelection(AiPlanContext *context, AiTeamPlanState *team);
int __fastcall AiSquadPlan_AssignRemainingSquads(AiPlanContext *context, AiTeamPlanState *team);
}

static inline int AiSquadPlan_PrepareSquads(AiTeamPlanState *team) {
    if (team->squadsPrepared)
        return 0;

    for (int i = 0; i < team->squads.count; ++i) {
        AiPlanSquad *squad = static_cast<AiPlanSquad *>(List_At(&team->squads, i));
        Squad_UpdateCenter(squad);
        squad->assignedCount = 0;
        squad->availableCount = squad->members.count;
        squad->reservedCount = 0;
        squad->remainingCount = squad->members.count;
        squad->matchState0 = 0;
        squad->matchState1 = 0;
    }

    team->squadsPrepared = 1;
    return 1;
}

static inline int AiSquadPlan_CreateMatchTable(AiTeamPlanState *team) {
    if (team->matchTableReady)
        return 0;

    int capacity = team->targetList->count * team->squads.count;
    if (capacity == 0) {
        team->matchTable = 0;
    } else {
        team->matchTable = SortedPointerList_Create(capacity);
        team->matchCursor = 0;
    }

    team->matchTableReady = 1;
    return 1;
}

static inline int AiSquadPlan_ProcessMatches(AiPlanContext *context, AiTeamPlanState *team) {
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
                    AiSquadMatchEntry *entry = static_cast<AiSquadMatchEntry *>(SortedPointerList_Get(team->matchTable, i));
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

extern "C" void __fastcall AiSquadPlan_Update(AiPlanContext *context, AiTeamPlanState *team) {
    if (!team->active)
        return;

    AiSquadPlan_BuildPriorityList(context, team);
    if (AiSquadPlan_PrepareSquads(team) == 1)
        return;

    AiSquadPlan_CollectPriorityTargets(team);
    int created = AiSquadPlan_CreateMatchTable(team);
    if (!team->matchTable) {
        team->matchScoresReady = 1;
        team->assignmentsReady = 1;
    }
    if (created == 1)
        return;

    if (SquadMatch_BuildCandidateList(context, team) == 1)
        return;

    if (AiSquadPlan_ProcessMatches(context, team) == 1)
        return;

    if (AiSquadPlan_AssignRemainingSquads(context, team) == 1)
        return;

    AiSquadPlan_Cleanup(team);

    double minScore = 1000000000.0;
    double maxScore = -1000000000.0;
    for (int row = 0; row < context->rows; ++row) {
        for (int col = 0; col < context->cols; ++col) {
            AiGridCell *cell = team->grid[row][col];
            cell->activeScore = cell->rawScore;
            if (cell->rawScore > g_squadMatchMinScore) {
                double score = cell->activeScore;
                if (score < minScore)
                    minScore = score;
                if (score > maxScore)
                    maxScore = score;
            }
        }
    }
    team->maxGridScore = maxScore;
    team->minGridScore = minScore;
}
