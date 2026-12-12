// LP64 override for src/build_c9b40.cpp (Build_FindProducerBuilding, RVA 0xc9b40).
// Uses canonical LP64 Building / BuildingType from building_full.h so factory
// lookup reads true LP64 team/state/isPrimary/nextGlobal/prereqId offsets.

#include "building_full.h"

extern "C" {

extern Building *g_buildingList;

unsigned short *__fastcall Prereq_GetForType(unsigned short typeId);
unsigned char __fastcall Prereq_IsSatisfiedBy(unsigned short requiredPrereqId,
                                              int team,
                                              unsigned short candidatePrereqId);

Building *__fastcall Build_FindProducerBuilding(int team, unsigned short prereqId)
{
    Building *fallback = 0;
    unsigned short *prereqList = Prereq_GetForType(prereqId);
    if (!prereqList) {
        return 0;
    }

    while (*prereqList) {
        Building *building = g_buildingList;
        while (building) {
            if (building->team == team &&
                building->state == 0 &&
                building->type != 0 &&
                Prereq_IsSatisfiedBy(*prereqList, team, building->type->prereqId)) {
                if (building->isPrimary)
                    return building;
                fallback = building;
            }
            building = building->nextGlobal;
        }
        ++prereqList;
    }

    return fallback ? fallback : 0;
}

}
