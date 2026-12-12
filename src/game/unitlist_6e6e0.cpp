// LP64 override for src/unitlist_6e6e0.cpp (Unit_UnloadFirstHeldUnit, RVA 0x6e6e0).
// Uses LP64 SquadMember::cargoList at offset 976 instead of i386 0x15c.

#include "unit_full.h"
#include "unit_id.h"
#include "unitlist.h"

extern "C" {
SquadMember *__fastcall UnitList_GetFirst(UnitList *list);
UnitId *__fastcall UnitList_FindById(UnitList *list, int unitId);
void __fastcall provisional_UnitList_RemoveId(UnitList *list, int unitId);
int __fastcall provisional_sub_6d5f0(SquadMember *unit, int x, int y,
                                            int *outX, int *outY, int radius);
void __fastcall Unit_SetTilePosition(SquadMember *unit, int x, int y);
void __fastcall Unit_AddToTile(SquadMember *unit);
}

static inline UnitList *unitHeldUnitsList(SquadMember *unit) {
    return reinterpret_cast<UnitList *>(
        reinterpret_cast<unsigned char *>(unit) + 976);
}

extern "C" int __fastcall Unit_UnloadFirstHeldUnit(SquadMember *unit) {
    UnitList *heldUnits = unitHeldUnitsList(unit);
    SquadMember *first = UnitList_GetFirst(heldUnits);
    if (first) {
        UnitId *entry = UnitList_FindById(heldUnits, first->id);
        if (!entry)
            return 1;
        SquadMember *child = UnitId_GetUnit(entry);
        if (child) {
            int tileX, tileY;
            if (!provisional_sub_6d5f0(child, unit->x, unit->y, &tileX, &tileY, 3))
                return 0;
            provisional_UnitList_RemoveId(heldUnits, child->id);
            Unit_SetTilePosition(child, tileX, tileY);
            Unit_AddToTile(child);
            if (unit->specialMode == 1)
                unit->specialMode = 0;
        }
        return 1;
    }
    return 1;
}
