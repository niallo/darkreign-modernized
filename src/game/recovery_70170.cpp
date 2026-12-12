// Port LP64 override for src/recovery_70170.cpp (Unit_TogglePartState).
// Uses canonical LP64 UnitType (unit_type.h) and SquadMember (unit_state.h).
#include "unit_state.h"
#include "unit_type.h"

extern "C" {
void __fastcall Unit_UpdatePartMotion(SquadMember *unit);
void __fastcall Unit_UpdatePartPalette(SquadMember *unit);
}

extern "C" void __fastcall Unit_TogglePartState(SquadMember *unit)
{
    if (unit->type->flags & 0x4000) {
        unit->flags ^= 0x4u;
        Unit_UpdatePartMotion(unit);
        Unit_UpdatePartPalette(unit);
    }
}
