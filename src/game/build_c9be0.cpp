// LP64 override for src/build_c9be0.cpp (IgiDisp_RefreshPrimaryBuilding).
// Uses canonical BuildingType and Building from building_full.h.

#include "building_full.h"

extern "C" {

extern int g_gridBuildingTypeCount;      // RVA 0x31791c
extern Building *g_buildingList;         // RVA 0x31792c
extern BuildingType *g_gridBuildingTypes;// RVA 0x31793c

void __fastcall IgiDisp_RefreshPrimaryBuilding(int team, int prereqId)
{
    Building *building = g_buildingList;
    BuildingType *upgradeTop = 0;

    for (int i = 0; i < g_gridBuildingTypeCount; ++i) {
        if (g_gridBuildingTypes[i].prereqId == prereqId) {
            upgradeTop = &g_gridBuildingTypes[i];
            while (upgradeTop->upgradeType) {
                upgradeTop = upgradeTop->upgradeType;
            }
            break;
        }
    }

    while (building) {
        if (building->team == team) {
            if (building->type->prereqId == prereqId) {
                building->isPrimary = 0;
            } else {
                BuildingType *cur = upgradeTop;
                while (cur) {
                    if (cur->prereqId == building->type->prereqId) {
                        building->isPrimary = 0;
                        break;
                    }
                    cur = cur->upgradesFrom;
                }
            }
        }
        building = building->nextGlobal;
    }
}

}  // extern "C"
