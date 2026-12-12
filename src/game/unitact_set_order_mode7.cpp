// Independent reconstruction of GOG 2.1.0.46 decoded DKREIGN.EXE
// RVA [0xa1d30, 0xa1d60) (48 bytes), provisional queue symbol sub_a1d30.
//
// Caller RVA 0xcf0d3 (in 0xcf0c0, which resolves a building via Resource_FindById
// at 0xcb4e0) passes unit in ECX and building in EDX with no stack arguments;
// plain RET at 0xa1d5f confirms a two-argument __fastcall free function.
// Callees: Unit_StopMotion (RVA 0x42430), BuildId_Set (RVA 0x64070).
// Global: g_gameTick (RVA 0x3275bc).
// Original routine and order-mode-7 enum name remain unknown; semantic name
// UnitAct_SetOrderMode7 follows UnitAct order-setter conventions.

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

void __fastcall UnitAct_SetOrderMode7(UnitActUnit *unit, Building *building) {
    Unit_StopMotion(unit);
    provisional_sub_64070(&unit->orderBuilding, building);
    unit->orderParamB = 0;
    unit->orderParamA = 0;
    unit->order = 7;
    unit->orderTick = g_gameTick;
}
}
