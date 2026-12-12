#include "dr_types.h"
// Provisional field views for the priority-level request builder.
#include "aibuild_team_lp64.h"
#include <stddef.h>

enum { MAX_NODES = 128, MAX_REQUESTS = 40 };

struct PriorityNode {
    unsigned short id;
    unsigned short unknown02;
    int divisor;
    int unknown08;
};

struct PriorityLevel {
    int unknown00[2];
    int nodes;
    PriorityNode *entries;
};

struct BuildRequest {
    int quantity;
    int id;
    int parameter;
    int sourceKind;
    PriorityNode *sourceNodes;
    int sourceIndex;
};

struct AibuildTeam {
    int id;
#ifdef DR_PORT_LP64
    unsigned char unknown04[AITEAM_LP64_REQUEST_COUNT - 4];
#else
    unsigned char unknown04[0x2f4 - 4];
#endif
    int requestCount;
    int unknown2f8;
    BuildRequest requests[MAX_REQUESTS];
};

struct PrereqBuildingType {
#ifdef DR_PORT_LP64
    unsigned char unknown00[632];
    unsigned short prereqId;
    unsigned char unknown23a[744 - 634];
    PrereqBuildingType *linkedType;
#else
    unsigned char unknown00[0x238];
    unsigned short prereqId;
    unsigned char unknown23a[0x29c - 0x23a];
    PrereqBuildingType *linkedType;
#endif
};

#ifdef DR_PORT_LP64
static_assert(offsetof(AibuildTeam, requestCount) == AITEAM_LP64_REQUEST_COUNT, "LP64 requestCount");
static_assert(offsetof(AibuildTeam, requests) == AITEAM_LP64_REQUESTS, "LP64 requests");
static_assert(offsetof(PrereqBuildingType, prereqId) == 632, "LP64 prereqId");
static_assert(offsetof(PrereqBuildingType, linkedType) == 744, "LP64 linkedType");
#endif

DR_I386_SIZE_CHECK(PriorityNodeSize, sizeof(PriorityNode) == 0xc);
DR_I386_SIZE_CHECK(PriorityEntriesOffset, offsetof(PriorityLevel, entries) == 0xc);
DR_I386_SIZE_CHECK(BuildRequestSize, sizeof(BuildRequest) == 0x18);
DR_I386_SIZE_CHECK(BuildRequestsOffset, offsetof(AibuildTeam, requests) == 0x2fc);
DR_I386_SIZE_CHECK(LinkedTypeOffset, offsetof(PrereqBuildingType, linkedType) == 0x29c);

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
unsigned char __fastcall Prereq_IsBuilding(unsigned short id);
unsigned char __fastcall Prereq_CanBuild(unsigned short id, unsigned char team);
int __fastcall Prereq_GetSlotValue(unsigned short id, unsigned char team);
PrereqBuildingType *__fastcall Prereq_GetBuildingType(unsigned short id);

extern int *g_aibuildConstructionCounts[9];
extern const char retail_source_path_001d7ed0[];
extern const char retail_source_path_001d7f38[];
extern const char aibuildPriorityLevelCondition[] = "priority_level";
extern const char aibuildPriorityNodeCountCondition[] =
    "(priority_level->nodes > 0) && (priority_level->nodes < MAX_NODES)";
}

// The comparison also occurs as a standalone routine at RVA 0x4bab0.
static inline int acceptsLinkedType(unsigned id, int team)
{
    if (Prereq_IsBuilding(id)) {
        PrereqBuildingType *type = Prereq_GetBuildingType(id);
        PrereqBuildingType *linked = type->linkedType;
        if (linked) {
            int linkedCount = Prereq_GetSlotValue(linked->prereqId, team);
            if (Prereq_GetSlotValue(type->prereqId, team) < linkedCount)
                return 1;
        }
    }
    return 0;
}

extern "C" int __fastcall provisional_sub_4bf60(
    AibuildTeam *team, PriorityLevel *priorityLevel, int parameter)
{
    if (!priorityLevel)
        Game_Assert(2275, retail_source_path_001d7ed0, aibuildPriorityLevelCondition);
    if (priorityLevel->nodes <= 0 || priorityLevel->nodes >= MAX_NODES)
        Game_Assert(2276, retail_source_path_001d7f38, aibuildPriorityNodeCountCondition);

    int i = 0;
    int acceptedCount = 0;
    int bestIndex;
    float bestScore;
    int eligible[MAX_NODES];
    float scores[MAX_NODES];
    do {
        PriorityNode *node = &priorityLevel->entries[i];
        if (Prereq_CanBuild(node->id, team->id) ||
            acceptsLinkedType(node->id, team->id)) {
            unsigned short id = node->id;
            int teamId = team->id;
            int total = id;
            int *constructionCounts = g_aibuildConstructionCounts[teamId];
            eligible[i] = 1;
            total = constructionCounts[total];
            total += Prereq_GetSlotValue(id, teamId);
            scores[i] = (float)total / (float)node->divisor;
            if (!acceptedCount || scores[i] > bestScore) {
                bestScore = scores[i];
                bestIndex = i;
            }
            ++acceptedCount;
        } else {
            eligible[i] = 0;
        }
        ++i;
    } while (i < priorityLevel->nodes);

    if (acceptedCount > 0) {
        i = 0;
        do {
            if (eligible[i] && (i != bestIndex || acceptedCount == 1)) {
                int id = priorityLevel->entries[i].id;
                if (team->requestCount != MAX_REQUESTS) {
                    int requestIndex = team->requestCount;
                    team->requests[requestIndex].id = id;
                    team->requests[requestIndex].parameter = parameter;
                    team->requests[requestIndex].quantity = 1;
                    team->requests[requestIndex].sourceKind = 3;
                    team->requests[requestIndex].sourceNodes = 0;
                    team->requests[requestIndex].sourceIndex = 0;
                    ++team->requestCount;
                }
            }
            ++i;
        } while (i < priorityLevel->nodes);
    }
    return 1;
}
