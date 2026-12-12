// LP64 override for src/unitact_find_empty_store.cpp (provisional_Unitact_c_routine_at_0xa33e0).
// Auto-acquire enemy building target within seeingRange.
// Uses canonical LP64 SquadMember (unit_state.h), UnitType (unit_type.h),
// and Building / BuildingType (building_full.h).

#include <stddef.h>
#include "building_full.h"
#include "unit.h"
#include "unit_type.h"

struct TargetRecord;

struct alignas(8) ServiceSearchBuildingGridIterator {
    int words[24];
};

static_assert(offsetof(SquadMember, teamIndex) == 24, "SquadMember::teamIndex LP64 offset");
static_assert(offsetof(SquadMember, unknownc8) == 272, "SquadMember::unknownc8 LP64 offset");
static_assert(offsetof(SquadMember, x) == 400, "SquadMember::x LP64 offset");
static_assert(offsetof(UnitType, seeingRange) == 446, "UnitType::seeingRange LP64 offset");
static_assert(offsetof(BuildingType, resources) == 452, "BuildingType::resources LP64 offset");

static inline int unitActiveTenacity(const SquadMember *u) {
    return *reinterpret_cast<const int *>(u->unknownc8);
}

extern "C" {
extern char retail_source_path_001f66f0[];
void __fastcall MapgridBuildingIterator_Init(
    ServiceSearchBuildingGridIterator *iterator, int team, int relationshipMask,
    int minX, int minY, int maxX, int maxY);
Building *__fastcall MapgridBuildingIterator_Next(ServiceSearchBuildingGridIterator *iterator);
void __fastcall Target_InitFromEntity(TargetRecord *target, int mode, SquadMember *unit,
    Building *building, int x, int y);
int __fastcall UnitAct_CanEngageTarget(SquadMember *unit, TargetRecord *target);
int __fastcall Unit_CheckShotCandidateDefault(SquadMember *unit, TargetRecord *target);
int __fastcall Build_FindNearestTargetTile(Building *building, SquadMember *unit,
    int *x, int *y);
unsigned __fastcall Line_HypotenuseAt(int x, int y, const char *file, int line);
}

static inline int absolute(int value) {
    return value < 0 ? -value : value;
}

extern "C" TargetRecord *__fastcall provisional_Unitact_c_routine_at_0xa33e0(
    SquadMember *unit, TargetRecord *target)
{
    int distance, best, limit;
    int radius = unit->type->seeingRange;
    limit = radius * 100;
    int x = unit->x;
    best = limit;
    int y = unit->y;
    Building *bestBuilding = 0;
    int bestX = 0, bestY = 0;
    ServiceSearchBuildingGridIterator iterator;

    {
        int minX = x - radius;
        int minY = y - radius;
        int maxX = x + radius;
        int maxY = y + radius;
        MapgridBuildingIterator_Init(&iterator, unit->teamIndex, 1,
            minX, minY, maxX, maxY);
    }

    Building *building;
    while ((building = MapgridBuildingIterator_Next(&iterator)) != 0) {
        int targetX, targetY;
        int stored = 0;
        for (int i = 0; i < 5; i++) {
            if (building->type->resources[i].rateFlag > 0)
                stored = 1;
        }
        if (stored)
            continue;
        Target_InitFromEntity(target, 3, 0, building, 0, 0);
        if (!UnitAct_CanEngageTarget(unit, target))
            continue;
        if (!Build_FindNearestTargetTile(building, unit, &targetX, &targetY))
            continue;
        Target_InitFromEntity(target, 3, 0, building, targetX, targetY);
        if (!Unit_CheckShotCandidateDefault(unit, target))
            return target;
        distance = (int)Line_HypotenuseAt(absolute(x - targetX), absolute(y - targetY),
            retail_source_path_001f66f0, 3692);
        if (best > distance) {
            best = distance;
            bestBuilding = building;
            bestX = targetX;
            bestY = targetY;
        }
    }

    if (best == limit || !unitActiveTenacity(unit) || !bestBuilding)
        return 0;
    Target_InitFromEntity(target, 3, 0, bestBuilding, bestX, bestY);
    return target;
}
