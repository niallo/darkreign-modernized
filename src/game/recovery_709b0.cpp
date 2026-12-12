// Port LP64 override for src/recovery_709b0.cpp (UnitGroup_SetAllSortDisplayStateThree).
// Uses canonical LP64 SquadMember::parts @ 704 (unit_state.h) and UnitPart::display/next (unit_part.h).
#include "unit_state.h"
#include "unit_part.h"

extern "C" void __fastcall SortDisplay_SetState(SortDisplayElement *sortDisplay, int state);

extern "C" void __fastcall UnitGroup_SetAllSortDisplayStateThree(SquadMember *unit) {
    for (UnitPart *part = unit->parts; part != 0; part = part->next) {
        SortDisplay_SetState(part->display, 3);
    }
}
