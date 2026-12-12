#include "dr_types.h"
// Reconstruction of Aibuild_EvaluatePlan (provisional_sub_4b790)
// Retail target: GOG 2.1.0.46 DKREIGN.EXE (decoded build/game.pe)
// RVA [0x4b790, 0x4baab) (795 bytes), profile vc42-squad.
// Source clues: D:\Dev\Projects\DarkReign\Aibuild.c (lines 1624, 1898, 1899, 1900, 3790).

#include <stddef.h>
#include "aibuild_team_lp64.h"
#include "game_report.h"
#include "retail_strings.h"

struct PriorityNode {
    unsigned short prerequisite;
    unsigned short padding02;
    int divisor;
    int quantity;
};

struct BuildQueueEntry {
    int quantity;
    int prerequisite;
    int account;
    int kind;
    PriorityNode *entries;
    int nodeIndex;
};

struct BuildSearchState {
    int radius;
    int cooldown;
    int inProgress;
};

struct AiBuildState {
    int team;
#ifdef DR_PORT_LP64
    unsigned char gap04[0xec - 4];
    int prespent;                // LP64: 236 (avoids 8B accounts ptr at 240..247)
    void *accounts;              // LP64: 240..247
    int credit[32];
    unsigned char gap178[AITEAM_LP64_REQUEST_COUNT - 376];
#else
    unsigned char gap04[0xf4 - 4];
    int prespent;
    int credit[32];
    unsigned char gap178[0x2f4 - 0x178];
#endif
    int queueCount;
    int orderIssued;
    BuildQueueEntry queue[40];
#ifdef DR_PORT_LP64
    unsigned char pad_squadplan[AITEAM_LP64_SEARCH_STATE - (AITEAM_LP64_REQUESTS + 40 * sizeof(BuildQueueEntry))];
#endif
    BuildSearchState searchState[1];
};
#ifdef DR_PORT_LP64
static_assert(offsetof(AiBuildState, credit) == AITEAM_LP64_CREDIT, "LP64 credit");
static_assert(offsetof(AiBuildState, queueCount) == AITEAM_LP64_REQUEST_COUNT, "LP64 queueCount");
static_assert(offsetof(AiBuildState, orderIssued) == AITEAM_LP64_NEXT_REQUEST_INDEX, "LP64 orderIssued");
static_assert(offsetof(AiBuildState, queue) == AITEAM_LP64_REQUESTS, "LP64 queue");
static_assert(offsetof(AiBuildState, searchState) == AITEAM_LP64_SEARCH_STATE, "LP64 searchState");
#endif

struct AiBuildBuildingType {
    int index;
#ifdef DR_PORT_LP64
    unsigned char gap04[388 - 4];
    int cost;                    // arm64: 388
    unsigned char gap14c[744 - 392];
    AiBuildBuildingType *upgradeFrom; // arm64: 744
#else
    unsigned char gap04[0x148 - 4];
    int cost;
    unsigned char gap14c[0x29c - 0x14c];
    AiBuildBuildingType *upgradeFrom;
#endif
};

struct AiBuildUnitType {
#ifdef DR_PORT_LP64
    unsigned char gap00[440];    // arm64: cost at 440
#else
    unsigned char gap00[0x1a8];
#endif
    unsigned short cost;
};

DR_I386_SIZE_CHECK(PriorityNodeSizeCheck, sizeof(PriorityNode) == 0xc);
DR_I386_SIZE_CHECK(BuildQueueEntrySizeCheck, sizeof(BuildQueueEntry) == 0x18);
DR_I386_SIZE_CHECK(BuildSearchStateSizeCheck, sizeof(BuildSearchState) == 0xc);
DR_I386_SIZE_CHECK(AiBuildPrespentOffsetCheck, offsetof(AiBuildState, prespent) == 0xf4);
DR_I386_SIZE_CHECK(AiBuildCreditOffsetCheck, offsetof(AiBuildState, credit) == 0xf8);
DR_I386_SIZE_CHECK(AiBuildQueueCountOffsetCheck, offsetof(AiBuildState, queueCount) == 0x2f4);
DR_I386_SIZE_CHECK(AiBuildOrderIssuedOffsetCheck, offsetof(AiBuildState, orderIssued) == 0x2f8);
DR_I386_SIZE_CHECK(AiBuildQueueOffsetCheck, offsetof(AiBuildState, queue) == 0x2fc);
DR_I386_SIZE_CHECK(AiBuildSearchStateOffsetCheck, offsetof(AiBuildState, searchState) == 0x6bc);
DR_I386_SIZE_CHECK(BuildingCostOffsetCheck, offsetof(AiBuildBuildingType, cost) == 0x148);
DR_I386_SIZE_CHECK(BuildingUpgradeFromOffsetCheck, offsetof(AiBuildBuildingType, upgradeFrom) == 0x29c);
DR_I386_SIZE_CHECK(UnitCostOffsetCheck, offsetof(AiBuildUnitType, cost) == 0x1a8);

extern "C" {
extern int g_prereqRecordCount;
extern int *g_aibuildConstructionCounts[];
extern int proposed_counts[];

extern const char g_aibuildNodeReportFile[];
extern const char g_aibuildNodeCountFormat[];
extern const char g_aibuildNodeNonNegativeExpr[];
extern const char g_aibuildNodeNonNegativeFile[];
extern const char g_aibuildNodeInRangeExpr[];
extern const char g_aibuildNodeInRangeFile[];
extern const char g_aibuildCostReportFile[];
extern const char aibuildUnknownCost[];
extern const char g_aibuildFindFacilityFile[];
extern const char g_aibuildFindFacilityFormat[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall Random_NextLevelSeeded(int limit);
unsigned char __fastcall Building_CanProduceUnitType(int producerPrereq, int targetPrereq, int team);
unsigned char __fastcall Prereq_IsBuilding(int prereq);
unsigned char __fastcall Prereq_IsUnitType(int prereq);
AiBuildBuildingType *__fastcall Prereq_GetBuildingType(int prereq);
AiBuildUnitType *__fastcall Prereq_GetUnitType(int prereq);
int __fastcall provisional_sub_4d5c0(AiBuildState *state, int buildingPrereq, int *outX, int *outY);
void __fastcall Aibuild_SpendAccountFunds(int team, int account, int cost);
}

static inline int AIBuild_CostOfObject(int prereq)
{
    if (Prereq_IsUnitType(prereq)) {
        return Prereq_GetUnitType(prereq)->cost;
    }
    if (Prereq_IsBuilding(prereq)) {
        return Prereq_GetBuildingType(prereq)->cost;
    }
    g_reportFile = DR_STR(g_aibuildCostReportFile, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
    g_reportLine = 1624;
    Game_Report(1, DR_STR(aibuildUnknownCost, "AIBuild_CostOfObject (%d) - input is not a building or unit\n"), prereq);
    return 1000000000;
}

static inline int AIBuild_FindFacilityLocation(AiBuildState *state, int prereq, int *outX, int *outY)
{
    g_reportFile = DR_STR(g_aibuildFindFacilityFile, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
    g_reportLine = 3790;
    Game_Report(256, DR_STR(g_aibuildFindFacilityFormat, "AIBuild_FindFacilityLocation Begins\n"));
    int found = 0;
    AiBuildBuildingType *bt = Prereq_GetBuildingType(prereq);
    if (!state->searchState[bt->index].cooldown) {
        found = provisional_sub_4d5c0(state, prereq, outX, outY);
    }
    return found;
}

static inline void Aibuild_AddPendingConstruction(int team, int prereq)
{
    ++g_aibuildConstructionCounts[team][prereq];
    if (Prereq_IsBuilding(prereq)) {
        ++proposed_counts[team];
    }
}

extern "C" int __fastcall Aibuild_EvaluatePlan(
    AiBuildState *state,
    int producerPrereq,
    int isUpgrade,
    int *outAccount,
    int *outX,
    int *outY)
{
    int count = state->queueCount;
    int result = 0;
    int node;

    if (count == 1) {
        node = 0;
    } else if (count) {
        node = Random_NextLevelSeeded(count);
        if (node >= count || node < 0) {
            g_reportFile = DR_STR(g_aibuildNodeReportFile, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
            g_reportLine = 1898;
            Game_Report(1, DR_STR(g_aibuildNodeCountFormat, "Node %d Count %d\n"), node, count);
        }
        if (!(node >= 0)) {
            DR_ASSERT_AT(1899,
                         g_aibuildNodeNonNegativeFile,
                         g_aibuildNodeNonNegativeExpr,
                         "node >= 0");
        }
        if (!(node < count)) {
            DR_ASSERT_AT(1900,
                         g_aibuildNodeInRangeFile,
                         g_aibuildNodeInRangeExpr,
                         "node < count");
        }
    }

    while (count && !result) {
        BuildQueueEntry *entry = &state->queue[node];
        if (entry->quantity > 0) {
            int prereq = entry->prerequisite;
            int eligible;
            if (prereq < 1 || prereq >= g_prereqRecordCount) {
                eligible = 0;
            } else if (isUpgrade) {
                if (producerPrereq >= 1 && producerPrereq < g_prereqRecordCount &&
                    Prereq_IsBuilding(producerPrereq) && Prereq_IsBuilding(prereq)) {
                    AiBuildBuildingType *producerType = Prereq_GetBuildingType(producerPrereq);
                    AiBuildBuildingType *candidateType = Prereq_GetBuildingType(prereq);
                    eligible = (candidateType->upgradeFrom == producerType) ? 1 : 0;
                } else {
                    eligible = 0;
                }
            } else {
                eligible = Building_CanProduceUnitType(producerPrereq, prereq, state->team);
            }

            if (eligible) {
                int cost = AIBuild_CostOfObject(prereq);
                int account = entry->account;
                if (account >= 0 && account < 32 && state->credit[account] >= cost) {
                    int canBuild = 1;
                    if (!isUpgrade && Prereq_IsBuilding(prereq)) {
                        canBuild = AIBuild_FindFacilityLocation(state, prereq, outX, outY);
                    }
                    if (canBuild) {
                        Aibuild_AddPendingConstruction(state->team, prereq);
                        Aibuild_SpendAccountFunds(state->team, account, cost);
                        *outAccount = account;
                        state->prespent += cost;
                        --entry->quantity;
                        if (entry->kind == 1) {
                            --entry->entries[entry->nodeIndex].quantity;
                        } else if (entry->kind == 2) {
                            ++entry->entries[entry->nodeIndex].quantity;
                        }
                        state->orderIssued = 1;
                        result = prereq;
                    }
                }
            }
        }
        --count;
        ++node;
        if (node == state->queueCount) {
            node = 0;
        }
    }

    return result;
}
