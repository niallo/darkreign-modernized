// GOG 2.1.0.46 DKREIGN.EXE decoded RVA 0x4be50 ([0x4be50, 0x4bf5e), 270 bytes).
// Provisional queue symbol: provisional_sub_4be50.
// Reconstructed from retail disassembly; sibling of Aibuild_QueuePlanShortages (0x4bd10).
#include "aibuild_plan.h"

extern "C" int __fastcall Prereq_GetSlotValue(unsigned short id, unsigned char team);

static inline int acceptsLinkedBuilding(unsigned short id, int teamId)
{
    if (Prereq_IsBuilding(id)) {
        PrereqBuildingType *building = Prereq_GetBuildingType(id);
        PrereqBuildingType *linked = building->linkedType;
        if (linked) {
            int linkedCount = Prereq_GetSlotValue(linked->prereqId, (unsigned char)teamId);
            if (Prereq_GetSlotValue(building->prereqId, (unsigned char)teamId) < linkedCount)
                return 1;
        }
    }
    return 0;
}

extern "C" int __fastcall Aibuild_QueuePlanRequests(
    AibuildTeam *team, AibuildPlan *plan, int parameter)
{
    int index = 0;
    int hadRequest = 0;
    do {
        int id = plan->entries[index].id;
        int quantity = plan->entries[index].unknown08;
        if (quantity > 0) {
            hadRequest = 1;
            if (Prereq_CanBuild(id, (unsigned char)team->id) ||
                acceptsLinkedBuilding(id, team->id)) {
                AibuildPlanEntry *entries = plan->entries;
                int requestIndex = team->requestCount;
                if (requestIndex != AIBUILD_MAX_REQUESTS) {
                    team->requests[requestIndex].id = id;
                    team->requests[requestIndex].parameter = parameter;
                    team->requests[requestIndex].quantity = quantity;
                    team->requests[requestIndex].sourceKind = 1;
                    team->requests[requestIndex].sourceNodes = entries;
                    team->requests[requestIndex].sourceIndex = index;
                    ++team->requestCount;
                }
            }
        }
        ++index;
    } while (index < plan->count);
    return hadRequest;
}
