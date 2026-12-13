/*
 * Retail RVA: 0xa4d00 (46 bytes)
 * Provisional queue symbol: provisional_sub_a4d00
 * Decrements disguise delay timer at +0x68; when expired (<= 0 before decrement),
 * clears state, applies disguise with (+0x60, +0x64), and resets action.
 */

#include "unit.h"

extern "C" {
void __fastcall provisional_sub_41cf0(SquadMember *unit);
void __fastcall Unit_ApplyDisguise(SquadMember *unit, UnitType *target, int param);
void __fastcall provisional_sub_a0d50(SquadMember *unit);
}

extern "C" void __fastcall UnitAct_TickDisguise(SquadMember *unit) {
    if (static_cast<int>(unit->moveRequest--) <= 0) {
        provisional_sub_41cf0(unit);
        Unit_ApplyDisguise(unit, unit->disguiseUnit, unit->destinationY);
        provisional_sub_a0d50(unit);
    }
}
