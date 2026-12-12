// LP64 override for src/building_find_by_id.cpp (Resource_FindById).
// Uses canonical Building::nextGlobal from building_full.h instead of raw +0x154 offset.

#include "building_full.h"

extern "C" {
extern Building *g_buildingList;
Building *__fastcall Resource_FindById(int id);
}

Building *__fastcall Resource_FindById(int id)
{
    if (id < 0)
        return 0;

    Building *building = g_buildingList;
    while (building) {
        if (building->id == id)
            return building;
        building = building->nextGlobal;
    }
    return 0;
}
