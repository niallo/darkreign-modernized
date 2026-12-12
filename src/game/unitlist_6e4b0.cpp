// LP64 override for src/unitlist_6e4b0.cpp (Unit_UnloadPassengers, RVA 0x6e4b0).
// Uses LP64 SquadMember::cargoList at offset 976 instead of i386 0x15c.

#include "unit_full.h"
#include "unit_id.h"
#include "unitlist.h"
#include "unitlist_layout.h"

namespace {
struct UnitListCursor {
    unsigned state[16];
};
} // namespace

extern "C" {
void __fastcall provisional_sub_6b7d0(UnitListCursor *cursor, UnitList *list);
SquadMember *__fastcall provisional_Iterate_06b7e0(UnitListCursor *cursor);
UnitId *__fastcall UnitList_FindById(UnitList *list, int id);
int __fastcall provisional_sub_6d5f0(SquadMember *unit, int x, int y,
                                            int *outX, int *outY, int radius);
void __fastcall provisional_UnitList_RemoveId(UnitList *list, int id);
void __fastcall Unit_SetTilePosition(SquadMember *unit, int x, int y);
void __fastcall Unit_AddToTile(SquadMember *unit);
}

extern "C" int __fastcall Unit_UnloadPassengers(SquadMember *unit) {
    UnitList *passengers = reinterpret_cast<UnitList *>(
        reinterpret_cast<unsigned char *>(unit) + 976);
    UnitListCursor cursor;
    provisional_sub_6b7d0(&cursor, passengers);

    SquadMember *passenger;
    while ((passenger = provisional_Iterate_06b7e0(&cursor)) != 0) {
        UnitId *handle = UnitList_FindById(passengers, passenger->id);
        if (handle) {
            passenger = UnitId_GetUnit(handle);
            if (passenger) {
                int destX, destY;
                if (provisional_sub_6d5f0(passenger, unit->x, unit->y, &destX, &destY, 3)) {
                    provisional_UnitList_RemoveId(passengers, passenger->id);
                    Unit_SetTilePosition(passenger, destX, destY);
                    Unit_AddToTile(passenger);
                    if (unit->specialMode == 1)
                        unit->specialMode = 0;
                }
            }
        }
    }

    return !UnitList_GetCount(passengers);
}
