// GOG 2.1.0.46 DKREIGN.EXE decoded RVA 0x4bd10 ([0x4bd10, 0x4be50), 320 bytes).
// Reconstructed from retail disassembly; original name is provisional.
#include "aibuild_plan.h"

static inline int countForTeam(unsigned short id, int teamId)
{
    return g_aibuildConstructionCounts[teamId][id] + Prereq_GetSlotValue(id, teamId);
}

static inline int acceptsLinkedBuilding(unsigned short id, int teamId)
{
    if (Prereq_IsBuilding(id)) {
        PrereqBuildingType *building = Prereq_GetBuildingType(id);
        PrereqBuildingType *linked = building->linkedType;
        if (linked) {
            int linkedCount = Prereq_GetSlotValue(linked->prereqId, teamId);
            if (Prereq_GetSlotValue(building->prereqId, teamId) < linkedCount)
                return 1;
        }
    }
    return 0;
}

extern "C" int __fastcall Aibuild_QueuePlanShortages(
    AibuildTeam *team, AibuildPlan *plan, int parameter)
{
    int index = 0;
    int hadShortage = 0;
    do {
        AibuildPlanEntry *entry = &plan->entries[index];
        int id = entry->id;
        int targetCount = entry->targetCount;
        int total = countForTeam(id, team->id);
        if (targetCount > total) {
            hadShortage = 1;
            if (Prereq_CanBuild(id, team->id) || acceptsLinkedBuilding(id, team->id)) {
                int requestIndex = team->requestCount;
                if (requestIndex != AIBUILD_MAX_REQUESTS) {
                    team->requests[requestIndex].id = id;
                    team->requests[requestIndex].parameter = parameter;
                    team->requests[requestIndex].quantity = targetCount - total;
                    team->requests[requestIndex].sourceKind = 0;
                    team->requests[requestIndex].sourceNodes = 0;
                    team->requests[requestIndex].sourceIndex = 0;
                    ++team->requestCount;
                }
            }
        }
        ++index;
    } while (index < plan->count);
    return hadShortage;
}
