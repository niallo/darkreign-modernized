// LP64 override for src/unit_act_update_move_order.cpp (UnitAct_UpdateMoveOrder, RVA 0xa4c60).
// Uses canonical LP64 SquadMember (unit_full.h) instead of raw i386 byte offsets.

#include <stdlib.h>
#include "unit_full.h"

extern "C" {
extern unsigned g_gameTick;
int __fastcall Unit_IsStopped(SquadMember *unit);
unsigned __fastcall PathRequest_NextId();
void __fastcall Unit_RequestMove(SquadMember *unit, int x, int y, unsigned requestId);
void __fastcall provisional_sub_a0d50(SquadMember *unit);
int __fastcall provisional_Unitact_c_routine_at_0xa3790(
    SquadMember *unit, int cellX, int cellY, int targetX, int targetY);
}

extern "C" void __fastcall UnitAct_UpdateMoveOrder(SquadMember *unit) {
    if (unit->motionState == 3 || unit->motionState == 4) {
        provisional_Unitact_c_routine_at_0xa3790(
            unit, unit->x, unit->y, unit->destinationX, unit->destinationY);
        return;
    }

    if (!Unit_IsStopped(unit)) {
        return;
    }

    int retries = static_cast<int>(unit->field6c);
    unit->field6c = static_cast<unsigned>(retries + 1);
    if (retries < 10 &&
        (abs(unit->x - unit->destinationX) > 3 || abs(unit->y - unit->destinationY) > 3)) {
        Unit_RequestMove(unit, unit->destinationX, unit->destinationY, PathRequest_NextId());
        unit->orderTick = g_gameTick + 50;
    } else {
        provisional_sub_a0d50(unit);
    }
}
