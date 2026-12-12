// GOG 2.1.0.46 DKREIGN.EXE decoded [0xcadc0, 0xcae12) (82 bytes).
// Build.c lookup: iterates g_buildingList and returns the first building whose
// non-negative associated-tile offset (type->assocOffsetX, type->assocOffsetY)
// added to (building->tileX, building->tileY) matches (tileX, tileY).
// Existing semantic binding: @Building_FindAtTile@8.
// Legacy placeholder bindings at this RVA: @provisional_owner_at_cadc0@8, @provisional_sub_cadc0@8.

#include "building_full.h"

extern "C" {
extern Building *g_buildingList; // RVA 0x31792c (_g_buildingList)
}

extern "C" Building *__fastcall Building_FindAtTile(int tileX, int tileY)
{
    for (Building *building = g_buildingList; building != 0; building = building->nextGlobal) {
        if (building->type->assocOffsetX >= 0 && building->type->assocOffsetY >= 0) {
            int x = building->tileX + building->type->assocOffsetX;
            int y = building->tileY + building->type->assocOffsetY;
            if (x == tileX && y == tileY) {
                return building;
            }
        }
    }
    return 0;
}
