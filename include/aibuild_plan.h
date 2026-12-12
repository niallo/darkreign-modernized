#pragma once

#include "dr_types.h"
#include "aibuild_team_lp64.h"
#include <stddef.h>

// LP64 override for include/aibuild_plan.h.
// Keeps AibuildTeam::requestCount (+856) and requests (+864) aligned with
// canonical LP64 AiTeam (after the five 40-byte LinkLists at +648..+847),
// and PrereqBuildingType aligned with canonical LP64 BuildingType (building_full.h).

enum {
    AIBUILD_MAX_PLAN_ENTRIES = 128,
    AIBUILD_MAX_REQUESTS = 40
};

struct AibuildPlanEntry {
    unsigned short id;
    unsigned short unknown02;
    int targetCount;
    int unknown08;
};

struct AibuildPlan {
    int unknown00[2];
    int count;
    AibuildPlanEntry *entries;
};

struct AibuildRequest {
    int quantity;
    int id;
    int parameter;
    int sourceKind;
    AibuildPlanEntry *sourceNodes;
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
    AibuildRequest requests[AIBUILD_MAX_REQUESTS];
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
static_assert(sizeof(AibuildRequest) == 32, "LP64 AibuildRequest size");
static_assert(offsetof(AibuildTeam, requestCount) == AITEAM_LP64_REQUEST_COUNT, "LP64 requestCount");
static_assert(offsetof(AibuildTeam, requests) == AITEAM_LP64_REQUESTS, "LP64 requests");
static_assert(offsetof(PrereqBuildingType, prereqId) == 632, "LP64 prereqId");
static_assert(offsetof(PrereqBuildingType, linkedType) == 744, "LP64 linkedType");
#endif

extern "C" {
extern int *g_aibuildConstructionCounts[9];

unsigned char __fastcall Prereq_IsBuilding(unsigned short id);
unsigned char __fastcall Prereq_CanBuild(unsigned short id, unsigned char team);
int __fastcall Prereq_GetSlotValue(unsigned short id, unsigned char team);
PrereqBuildingType *__fastcall Prereq_GetBuildingType(unsigned short id);

int __fastcall Aibuild_QueuePlanShortages(
    AibuildTeam *team, AibuildPlan *plan, int parameter);
}
