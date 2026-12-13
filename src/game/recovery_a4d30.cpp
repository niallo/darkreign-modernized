/*
 * Retail RVA: 0xa4d30 (42 bytes)
 * Provisional queue symbol: provisional_sub_a4d30
 * Decrements action timer at +0x64; when expired (<= 0 before decrement),
 * clears state, invokes callback with +0x60, and resets action.
 */

#include "unit.h"

extern "C" {
void __fastcall provisional_sub_41cf0(SquadMember *unit);
void __fastcall provisional_sub_41c60(SquadMember *unit, OverlayType *param);
void __fastcall provisional_sub_a0d50(SquadMember *unit);
}

extern "C" void __fastcall UnitAct_TickTimedCallback(SquadMember *unit) {
    if (unit->destinationY-- <= 0) {
        provisional_sub_41cf0(unit);
        provisional_sub_41c60(unit, unit->disguiseOverlay);
        provisional_sub_a0d50(unit);
    }
}
