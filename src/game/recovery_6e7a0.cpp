// Port LP64 override for src/recovery_6e7a0.cpp (UnitGroup_ApplyToAllMembers).
// Uses canonical LP64 SquadMember::parts @ 704 (unit_state.h) and UnitPart::next (unit_part.h).
#include "unit_state.h"
#include "unit_part.h"

extern "C" void __fastcall provisional_sub_69d80(UnitPart *part, int param1, int param2);

extern "C" void __fastcall UnitGroup_ApplyToAllMembers(SquadMember *unit, int param1, int param2) {
    for (UnitPart *part = unit->parts; part != 0; part = part->next) {
        provisional_sub_69d80(part, param1, param2);
    }
}
