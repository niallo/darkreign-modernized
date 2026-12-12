// LP64 override for src/unitact_a1ce0.cpp (UnitAct_SetSabotageOrder, RVA 0xa1ce0).
// Uses canonical LP64 SquadMember (unit_full.h) so order/orderTick/orderBuilding
// do not overwrite SquadMember::trail at offset 96.

#include "unit_full.h"
#include "unit_id_handle.h"
#include <string.h>

extern "C" {
void __fastcall Unit_StopMotion(SquadMember *unit);
void __fastcall provisional_sub_64070(BuildId *ref, Building *building);
extern unsigned int g_gameTick;

void __fastcall UnitAct_SetSabotageOrder(SquadMember *unit, Building *building) {
    Unit_StopMotion(unit);
    // orderBuilding at destinationX (128), orderUnit at +144, params at +160/+164
    unsigned char *base = reinterpret_cast<unsigned char *>(unit);
    BuildId *orderBuilding = reinterpret_cast<BuildId *>(base + offsetof(SquadMember, destinationX));
    UnitId *orderUnit = reinterpret_cast<UnitId *>(base + offsetof(SquadMember, destinationX) + 16);
    int *orderParamA = reinterpret_cast<int *>(base + offsetof(SquadMember, destinationX) + 32);
    int *orderParamB = reinterpret_cast<int *>(base + offsetof(SquadMember, destinationX) + 36);
    UnitId_Clear(orderUnit);
    provisional_sub_64070(orderBuilding, building);
    *orderParamB = 0;
    int sabotageParam = 0;
    if (unit->type) {
        // UnitType+0xde4 on i386 -> +0xde4 + 16 = 3572 on LP64
        memcpy(&sabotageParam, reinterpret_cast<const unsigned char *>(unit->type) + 0xde4 + 16, sizeof(sabotageParam));
    }
    *orderParamA = sabotageParam;
    unit->order = 5;
    unit->orderTick = g_gameTick;
}
}
