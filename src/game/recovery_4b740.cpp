// Port LP64 override for src/recovery_4b740.cpp (AIBuild_IsUpgradeOfBuilding).
// Uses canonical LP64 BuildingType::upgradesFrom @ 744 (building_full.h).
#include "building_full.h"

extern "C" {
unsigned char __fastcall Prereq_IsBuilding(int objectId);
BuildingType *__fastcall Prereq_GetBuildingType(int objectId);

int __fastcall AIBuild_IsUpgradeOfBuilding(short baseId, int upgradeId) {
    if (Prereq_IsBuilding(baseId) && Prereq_IsBuilding(upgradeId)) {
        BuildingType *baseType = Prereq_GetBuildingType(baseId);
        if (Prereq_GetBuildingType(upgradeId)->upgradesFrom == baseType) {
            return 1;
        }
    }
    return 0;
}
}
