#include "state_views.h"
/*
 * RVA 0xc3fd0 (53 B), profile vc42-squad
 * Existing binding symbol: @Build_ToggleStatusOverride@4
 */

struct BuildOrderBuilding {
    unsigned char reserved0[0x54];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_84_0[72];
#endif
    int teamId;
    unsigned char reserved1[0x10c - 0x58];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_268_1[88];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_268_2[24];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_268_3[8];
#endif
    int statusOverride;
};

extern "C" {
void __fastcall Build_UpdateStatusOverlay(BuildOrderBuilding *building);
}

extern "C" void __fastcall Build_ToggleStatusOverride(BuildOrderBuilding *building)
{
    if (building->statusOverride) {
        building->statusOverride = 0;
        Build_UpdateStatusOverlay(building);
    } else {
        if (g_buildOrderCanRepair[building->teamId]) {
            building->statusOverride = 1;
        }
        Build_UpdateStatusOverlay(building);
    }
}
