// LP64 override for src/recovery_cfca0.cpp (Orders_UnitRepairAtBuilding, RVA 0xcfca0).
// Uses unit->fireState (infectionState) instead of i386 unknowne4 + 0x28 offset.

#include "building_full.h"
#include "file_record.h"
#include "game_report.h"
#include "retail_strings.h"
#include "unit.h"
#include "unit_type.h"

extern "C" {

extern const char retail_source_path_001fc524[];
extern const char g_ordersRepairNonAlliedMsg[];

Building *__fastcall Resource_FindById(int buildingId);
int __fastcall Team_GetRelationship(int teamA, int teamB);
void __fastcall provisional_Unitact_c_routine_at_0xa0ee0(
    SquadMember *unit, Building *building);

void __fastcall Orders_UnitRepairAtBuilding(SquadMember *unit, FileRecord *order) {
    Building *building = Resource_FindById(*reinterpret_cast<int *>(order->payload));
    if (!building) {
        return;
    }

    if (Team_GetRelationship(building->team, unit->teamIndex) != 4) {
        g_reportFile = DR_STR(
            retail_source_path_001fc524,
            "D:\\Dev\\Projects\\DarkReign\\Orders.c");
        g_reportLine = 1665;
        Game_Report(
            2,
            DR_STR(
                g_ordersRepairNonAlliedMsg,
                "Attempt to repair at a non-allied installation"));
        return;
    }

    UnitType *unitType = unit->type;
    if (unitType->maxHealth > unit->health ||
        (unit->fireState != 0 && (unitType->flags & 0x400u))) {
        if (unitType->flags & 0x400u) {
            if (building->type->flags & 0x80u) {
                provisional_Unitact_c_routine_at_0xa0ee0(unit, building);
            }
        } else if (building->type->flags & 0x8u) {
            provisional_Unitact_c_routine_at_0xa0ee0(unit, building);
        }
    }
}

}  // extern "C"
