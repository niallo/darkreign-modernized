// Port LP64 override for src/recovery_55780.cpp (Build_GetMappedDefinitionId).
// Uses canonical LP64 BuildingType (building_full.h) instead of i386 0x2cc-stride view.
#include "building_full.h"

extern "C" {
extern BuildingType *g_gridBuildingTypes;     /* 0x31793c */
extern BuildingType *mpDefinitionNames[][6];  /* 0x330340 */

int __fastcall Build_GetMappedDefinitionId(int buildingIndex, int sideIndex)
{
    BuildingType *mapped = mpDefinitionNames[g_gridBuildingTypes[buildingIndex].typeIndex][sideIndex];

    if (!mapped) {
        return -1;
    }
    return mapped->typeIndex;
}
}
