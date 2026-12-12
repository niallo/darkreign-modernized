// LP64 override for src/parts_67640.cpp (PartType_HasHealingWeapon, RVA 0x67640).
// Uses canonical LP64 WeaponDefinition (part_type.h: splashDamage @ 92, damage @ 172).

#include "part_type.h"

extern "C" int __fastcall PartType_HasHealingWeapon(const PartType *partType) {
    if (!partType)
        return 0;
    for (int i = 0; i < partType->weaponCount; i++) {
        const WeaponDefinition *weapon = partType->weapons[i].weapon;
        if (weapon && (weapon->splashDamage < 0 || weapon->damage < 0))
            return 1;
    }
    return 0;
}
