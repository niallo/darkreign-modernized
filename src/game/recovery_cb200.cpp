// LP64 override for src/recovery_cb200.cpp (Building_CanUpgrade).
// Uses canonical LP64 Building and BuildingType layouts.

#include "building_full.h"

extern "C" int __fastcall Building_CanUpgrade(Building *building)
{
    if (building && building->type && building->type->upgradeType) {
        if (!Prereq_IsEnabled(building->type->upgradeType->prereqId, building->team)) {
            return 0;
        }
        return Prereq_IsAvailable(building->type->upgradeType->prereqId, building->team) != 0;
    }
    return 0;
}
