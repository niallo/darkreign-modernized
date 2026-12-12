// Port LP64 override for src/recovery_4bab0.cpp (AIBuild_NeedsUpgradeReplacement).
// Uses canonical LP64 BuildingType::prereqId @ 632 and upgradesFrom @ 744 (building_full.h).
#include "building_full.h"

extern "C" {
unsigned char __fastcall Prereq_IsBuilding(int objectId);
BuildingType *__fastcall Prereq_GetBuildingType(int objectId);
int __fastcall Prereq_GetSlotValue(short prereqId, void *team);

int __fastcall AIBuild_NeedsUpgradeReplacement(short buildingId, void *team) {
    if (Prereq_IsBuilding(buildingId)) {
        BuildingType *buildingType = Prereq_GetBuildingType(buildingId);
        if (buildingType->upgradesFrom != 0) {
            int baseCount = Prereq_GetSlotValue(static_cast<short>(buildingType->upgradesFrom->prereqId), team);
            int upgradeCount = Prereq_GetSlotValue(static_cast<short>(buildingType->prereqId), team);
            if (upgradeCount < baseCount) {
                return 1;
            }
        }
    }
    return 0;
}
}
