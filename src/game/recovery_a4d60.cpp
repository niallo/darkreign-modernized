/*
 * Retail RVA: 0xa4d60 (32 bytes)
 * Provisional queue symbol: provisional_sub_a4d60
 * Decrements action cooldown at +0x60; when expired (<= 0 before decrement),
 * clears state and resets action.
 */

#include "unit.h"

extern "C" {
void __fastcall provisional_sub_41cf0(SquadMember *unit);
void __fastcall provisional_sub_a0d50(SquadMember *unit);
}

extern "C" void __fastcall UnitAct_TickCooldown(SquadMember *unit) {
    if (unit->destinationX-- <= 0) {
        provisional_sub_41cf0(unit);
        provisional_sub_a0d50(unit);
    }
}
