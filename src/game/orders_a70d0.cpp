// GOG 2.1.0.46 DKREIGN.EXE RVA [0xa70d0, 0xa70f5) (37 bytes).
// Queue provenance: sub_a70d0. Called from the active-unit update loop at
// RVA 0x17d44 to advance a unit's order once g_gameTick reaches orderTick.
#include "unit_full.h"

extern "C" {
extern int g_gameTick;                                 // RVA 0x3275bc
void __fastcall UnitAct_ProcessOrder4(Unit *unit);     // proposed binding @UnitAct_ProcessOrder4@4 -> RVA 0xa20a0
}

extern "C" int __fastcall UnitAct_UpdateOrder(Unit *unit) {
    if ((int)unit->orderTick > g_gameTick) {
        return 1;
    }
    if (unit->order == 4) {
        UnitAct_ProcessOrder4(unit);
    }
    return 1;
}
