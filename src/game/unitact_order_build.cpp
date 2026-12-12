// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0xa1830, 0xa186a) (58 bytes).
// Queue symbol: @provisional_sub_a1830@16 (Unitact.c).
// Semantic symbol: @UnitAct_OrderBuild@16.
// Profile: vc42-squad.
//
// Stops the unit's current motion, records build-order parameters in the
// unit's order-payload slots (+0x60..+0x6c), sets order mode to 3, and
// stamps orderTick from g_gameTick.

#include "unit.h"

extern "C" {
extern unsigned g_gameTick;                  // RVA 0x3275bc (_g_gameTick)
void __fastcall Unit_StopMotion(SquadMember *unit); // RVA 0x42430 (@Unit_StopMotion@4)
}

extern "C" void __fastcall UnitAct_OrderBuild(SquadMember *unit, int buildType, int x, int y) {
    Unit_StopMotion(unit);
    // In SquadMember's shared order-payload region (+0x60..+0x6c), order 3
    // clears +0x60 and stores (buildType, x, y) in +0x64, +0x68, +0x6c.
    unit->destinationY = buildType;
    unit->moveRequest = static_cast<unsigned>(x);
    unit->field6c = static_cast<unsigned>(y);
    unit->order = 3;
    unit->destinationX = 0;
    unit->orderTick = g_gameTick;
}
