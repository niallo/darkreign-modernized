#include "state_views.h"
/*
 * Recovery unit for retail RVA 0x706c0 (77 bytes, [0x706c0, 0x7070d)).
 * Queue symbol: @Unit_CanEnterBuilding@8
 */

struct UnitRecord {
    unsigned char pad00[0x10];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_0[8];
#endif
    unsigned char team;
};

struct BuildingRecord {
    unsigned char pad00[0x50];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_80_0[72];
#endif
    int team;
    int state;
};

extern "C" {

unsigned char __fastcall Team_HasMutualRelationship(int teamA, int teamB, int relation);
int __fastcall Build_CanHoldUnit(BuildingRecord *building, UnitRecord *unit);
unsigned char __fastcall Unit_CanEnterBuilding(UnitRecord *unit, BuildingRecord *building);
}

unsigned char __fastcall Unit_CanEnterBuilding(UnitRecord *unit, BuildingRecord *building) {
    if (Team_HasMutualRelationship(unit->team, building->team, 4)) {
        if (!g_buildingStateAllowFriendlyEnter[building->state]) {
            return 0;
        }
    } else {
        if (!g_buildingStateAllowEnemyEnter[building->state]) {
            return 0;
        }
    }
    return Build_CanHoldUnit(building, unit) != 0;
}
