// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x7d9b0, 0x7d9d1) (33 bytes).
// Queue provenance: provisional_sub_7d9b0.
// Precedes Endcond_CheckEnemyInRegion (0x7da30, Endcond.c) and is called from 0x7f27c.
// Returns 1 if any of the 5 BuildingResourceDef slots on building->type (+0x184,
// stride 0x20) has rateFlag > 0; otherwise returns 0.

#include "building_full.h"

extern "C" int __fastcall Endcond_BuildingProducesResource(const Building *building) {
    for (int i = 0; i < 5; ++i) {
        if (building->type->resources[i].rateFlag > 0) {
            return 1;
        }
    }
    return 0;
}
