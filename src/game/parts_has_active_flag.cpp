// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x67610, 0x6763f) (47 bytes).
// Provisional inventory label: sub_67610 (Parts.c helper called from Unitinit.c at RVA 0x74286).
// Checks whether any weapon slot on a PartType references a WeaponDefinition with
// self-destruct enabled (WeaponDefinition +0xd0, set by SetSelfDestruct in Tfweapon.c at RVA 0x5d3e0).

#include "part_type.h"

extern "C" int __fastcall PartType_HasSelfDestructWeapon(const PartType *partType) {
    int i;
    for (i = 0; i < partType->weaponCount; i++) {
        if (partType->weapons[i].weapon->hasSelfDestruct != 0)
            return 1;
    }
    return 0;
}
