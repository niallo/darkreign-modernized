// RVA 0xa1f50 (69 B, [0xa1f50, 0xa1f95))
// Provisional name: provisional_sub_a1f50

#include "building_id.h"

struct Unit {
    unsigned char pad0[0x58];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_88_0[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_88_1[8];
#endif
    int orderState;
    int orderTick;

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_96_2[8];
#endif
    BuildId targetBuildId;
    int orderSubState;
};

extern "C" int g_gameTick;
extern "C" void __fastcall Unit_StopMotion(Unit *unit);
extern "C" unsigned char __fastcall Unit_CanEnterBuilding(Unit *unit, Building *building);
extern "C" void __fastcall provisional_sub_64070(BuildId *id, Building *building);
extern "C" void __fastcall provisional_sub_a0d50(Unit *unit);

extern "C" void __fastcall Unit_StartEnterBuildingOrder(Unit *unit, Building *building) {
    Unit_StopMotion(unit);
    if (Unit_CanEnterBuilding(unit, building)) {
        unit->orderState = 11;
        provisional_sub_64070(&unit->targetBuildId, building);
        unit->orderSubState = 0;
        unit->orderTick = g_gameTick;
    } else {
        provisional_sub_a0d50(unit);
    }
}
