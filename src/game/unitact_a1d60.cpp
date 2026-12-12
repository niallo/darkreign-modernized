// Independent reconstruction of GOG 2.1.0.46 decoded DKREIGN.EXE
// RVA [0xa1d60, 0xa1da9) (73 bytes), provisional queue symbol sub_a1d60.
//
// Callers at RVA 0x70900 (passes unit in ECX and NULL in EDX), RVA 0xcf0ef
// (in 0xcf0e0, passes unit in ECX and NULL in EDX when resource id == -1),
// and RVA 0xcf103 (in 0xcf0e0, passes unit in ECX and resolved Building* in
// EDX from 0xcb4e0) pass no stack arguments; plain RET at 0xa1da8 confirms a
// two-argument __fastcall free function.
// Callees: Unit_StopMotion (RVA 0x42430), BuildId_Set (RVA 0x64070).
// Global: g_gameTick (RVA 0x3275bc).
// Original routine and order-mode-8 enum name remain unknown; semantic name
// UnitAct_SetOrderMode8 follows UnitAct order-setter conventions (adjacent to
// UnitAct_SetOrderMode7 at 0xa1d30).

#include "building_id.h"

namespace {
struct UnitActUnit {
    unsigned char unknown00[0x58];
    int order;
    unsigned int orderTick;
    BuildId orderBuilding;
    int orderParamA;
    int orderParamB;
};
} // namespace

extern "C" {
void __fastcall Unit_StopMotion(UnitActUnit *unit);
void __fastcall provisional_sub_64070(BuildId *ref, Building *building);
extern unsigned int g_gameTick;

void __fastcall UnitAct_SetOrderMode8(UnitActUnit *unit, Building *building) {
    Unit_StopMotion(unit);
    if (building) {
        provisional_sub_64070(&unit->orderBuilding, building);
    } else {
        unit->orderBuilding.id = -1;
        unit->orderBuilding.building = 0;
    }
    unit->orderParamA = 0;
    unit->order = 8;
    unit->orderTick = g_gameTick;
    unit->orderParamB = -1;
}
}
