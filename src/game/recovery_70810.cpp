// LP64 override for src/recovery_70810.cpp (Unit_TriggerSpecialAction, RVA 0x70810).
// Uses LP64 SquadMember (unit_full.h) and cargoList at offset 976.

#include "unit_full.h"
#include "unit_type.h"
#include "unit_id.h"
#include "unitlist.h"
#include <cstring>

struct UnitCargoIterator {
    unsigned char raw[0x40];
};

extern "C" {
void __fastcall provisional_sub_6b7d0(UnitCargoIterator *iter, void *list);
SquadMember *__fastcall provisional_Iterate_06b7e0(UnitCargoIterator *iter);
UnitId *__fastcall UnitList_FindById(void *list, unsigned unitId);
int __fastcall provisional_sub_6d5f0(SquadMember *unit, int x, int y,
                                     int *outX, int *outY, int radius);
void __fastcall provisional_UnitList_RemoveId(void *list, unsigned unitId);
void __fastcall Unit_SetTilePosition(SquadMember *unit, int x, int y);
void __fastcall Unit_AddToTile(SquadMember *unit);
unsigned __fastcall UnitList_GetCount(const struct UnitList *list);
int __fastcall provisional_sub_419a0(SquadMember *unit);
void __fastcall provisional_Unitact_c_routine_at_0xa1190(SquadMember *unit);
void __fastcall UnitAct_SetOrderMode8(SquadMember *unit, int arg);
void __fastcall UnitAct_StartTerraform(SquadMember *unit);
void __fastcall provisional_Unitact_c_routine_at_0xa2040(SquadMember *unit);
}

extern "C" void __fastcall Unit_TriggerSpecialAction(SquadMember *unit) {
    int outX;
    int outY;
    UnitCargoIterator iter;

    if (unit->type->unknown1af[0]) {
        void *cargoList = reinterpret_cast<unsigned char *>(unit) + 976;
        provisional_sub_6b7d0(&iter, cargoList);
        SquadMember *entry;
        while ((entry = provisional_Iterate_06b7e0(&iter)) != 0) {
            UnitId *handle = UnitList_FindById(cargoList, entry->id);
            if (!handle)
                continue;
            SquadMember *passenger = UnitId_GetUnit(handle);
            if (!passenger)
                continue;
            if (provisional_sub_6d5f0(passenger, unit->x, unit->y, &outX, &outY, 3)) {
                provisional_UnitList_RemoveId(cargoList, passenger->id);
                Unit_SetTilePosition(passenger, outX, outY);
                Unit_AddToTile(passenger);
                if (unit->specialMode == 1)
                    unit->specialMode = 0;
            }
        }
        UnitList_GetCount((const struct UnitList *)cargoList);
        return;
    }

    if (provisional_sub_419a0(unit)) {
        provisional_Unitact_c_routine_at_0xa1190(unit);
        return;
    }

    // specialState is the 64-bit morphUnitType pointer right before specialMode in LP64 SquadMember
    void *morphPtr = nullptr;
    std::memcpy(&morphPtr, reinterpret_cast<const unsigned char *>(&unit->specialMode) - sizeof(void *), sizeof(void *));
    if (!morphPtr && !(unit->type->flags & 0x2000)) {
        if (unit->type->flags & 0x40) {
            UnitAct_SetOrderMode8(unit, 0);
            return;
        }
        if (unit->type->flags & 0x800000) {
            UnitAct_StartTerraform(unit);
            return;
        }
        return;
    }

    provisional_Unitact_c_routine_at_0xa2040(unit);
}
