#include "dr_types.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x4adf0, 0x4ae2e) (62 bytes).
// Source unit: Aibuild.c.
// Semantic symbol: @Aibuild_RegisterBuilding@8.
// Direct caller: RVA 0x58265.
//
// Registers a building's id in up to two team resource-building lists at
// team+0x2c4 and team+0x2d8 whenever the corresponding BuildingType resource
// slot (+0x184 + slot*0x20) has a positive capacity/rate field (+0x0c) or a
// non-negative threshold/flag field (+0x18).

#include <stddef.h>
#include "building_full.h"
#include "linklist.h"

struct AibuildResourceLists {
#ifdef DR_PORT_LP64
    // Matches AibuildSetupState::pair[2] in port/overrides/aibuild_team_setup.cpp
    // (0x288 + 3 * sizeof(LinkList)[40] = 0x300).
    unsigned char prefix[0x300];
#else
    unsigned char prefix[0x2c4];
#endif
    LinkList resourceBuildings[2]; // i386: +0x2c4, +0x2d8; LP64: +0x300, +0x328
};

DR_I386_SIZE_CHECK(DrAibuildResourceListsOffsetCheck, offsetof(AibuildResourceLists, resourceBuildings) == 0x2c4);

extern "C" void __fastcall Aibuild_RegisterBuilding(AibuildResourceLists *team,
                                                    Building *building) {
    for (int slot = 0; slot < 2; ++slot) {
        if (building->type->resources[slot].unknown08[1] > 0 ||
            building->type->resources[slot].unknown08[4] >= 0) {
            List_Prepend(&team->resourceBuildings[slot], (void *)(dr_iptr)building->id);
        }
    }
}
