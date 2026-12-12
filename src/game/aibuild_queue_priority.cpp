// LP64 override for src/aibuild_queue_priority.cpp (provisional_sub_4c180).
// Uses canonical LP64 BuildingType (building_full.h).

#include "aibuild_team_lp64.h"
#include "building_full.h"
#include "dr_types.h"
#include <stddef.h>

enum {
    MaxPriorityNodes = 128,
    BuildQueueCapacity = 40
};

struct PriorityNode {
    unsigned short prerequisite;
    unsigned short padding02;
    int divisor;
    int quantity;
};

struct PriorityLevel {
    int priority;
    int buildType;
    int nodes;
    PriorityNode *entries;
};

struct BuildQueueEntry {
    int quantity;
    int prerequisite;
    int levelIndex;
    int kind;
    PriorityNode *entries;
    int nodeIndex;
};

struct AiBuildQueue {
    int team;
#ifdef DR_PORT_LP64
    unsigned char unknown004[AITEAM_LP64_REQUEST_COUNT - 4];
#else
    unsigned char unknown004[0x2f4 - 4];
#endif
    int count;
    int unknown2f8;
    BuildQueueEntry queue[BuildQueueCapacity];
};
#ifdef DR_PORT_LP64
static_assert(offsetof(AiBuildQueue, count) == AITEAM_LP64_REQUEST_COUNT, "LP64 count");
static_assert(offsetof(AiBuildQueue, queue) == AITEAM_LP64_REQUESTS, "LP64 queue");
#endif

extern "C" {
extern char aibuildPriorityCondition[];
extern char aibuildPriorityConditionFile[];
extern char aibuildPriorityNodesCondition[];
extern char aibuildPriorityNodesFile[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
unsigned char __fastcall Prereq_IsBuilding(unsigned short id);
unsigned char __fastcall Prereq_CanBuild(unsigned short id, unsigned char team);
int __fastcall Prereq_GetSlotValue(unsigned short id, unsigned char team);
BuildingType *__fastcall Prereq_GetBuildingType(unsigned short id);
}

static inline int hasAvailableAlternate(const PriorityNode *node,
                                        const AiBuildQueue *state)
{
    unsigned short id = node->prerequisite;
    unsigned char team = (unsigned char)state->team;
    if (!Prereq_IsBuilding(id))
        return 0;
    BuildingType *type = Prereq_GetBuildingType(id);
    BuildingType *alternate = type->upgradesFrom;
    if (!alternate)
        return 0;
    int alternateCount = Prereq_GetSlotValue(alternate->prereqId, team);
    int typeCount = Prereq_GetSlotValue(type->prereqId, team);
    return alternateCount > typeCount;
}

extern "C" int __fastcall provisional_sub_4c180(
    AiBuildQueue *state, PriorityLevel *priority_level, int levelIndex)
{
    if (!priority_level)
        Game_Assert(2358, aibuildPriorityConditionFile, aibuildPriorityCondition);
    if (!(priority_level->nodes > 0 && priority_level->nodes < MaxPriorityNodes))
        Game_Assert(2359, aibuildPriorityNodesFile, aibuildPriorityNodesCondition);

    int eligible[MaxPriorityNodes];
    float scores[MaxPriorityNodes];
    int bestIndex = 0;
    float bestScore = 0.0f;
    int index = 0;
    int eligibleCount = 0;

    do {
        PriorityNode *node = &priority_level->entries[index];
        if (!Prereq_CanBuild(node->prerequisite, (unsigned char)state->team) &&
            !hasAvailableAlternate(node, state)) {
            eligible[index] = 0;
        } else {
            eligible[index] = 1;
            scores[index] = (float)((double)node->quantity / (double)node->divisor);
            if (!eligibleCount || scores[index] > bestScore) {
                bestScore = scores[index];
                bestIndex = index;
            }
            ++eligibleCount;
        }
    } while (++index < priority_level->nodes);

    if (eligibleCount > 0) {
        index = 0;
        do {
            PriorityNode *entries = priority_level->entries;
            PriorityNode *node = &entries[index];
            if (eligible[index] && (index != bestIndex || eligibleCount == 1)) {
                int id = node->prerequisite;
                if (state->count != BuildQueueCapacity) {
                    BuildQueueEntry &entry = state->queue[state->count];
                    entry.prerequisite = id;
                    entry.levelIndex = levelIndex;
                    entry.quantity = 1;
                    entry.kind = 2;
                    entry.entries = entries;
                    entry.nodeIndex = index;
                    ++state->count;
                }
            }
        } while (++index < priority_level->nodes);
    }
    return 1;
}
