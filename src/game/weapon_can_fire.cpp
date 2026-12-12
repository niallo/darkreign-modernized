// LP64 override for src/weapon_can_fire.cpp (canFire).
// Reads 64-bit SquadMember * from TargetRecord offset 8 (not i386 words[1]).
#include "unit.h"
extern "C" void __fastcall Game_Assert(int, const char *, const char *);
#include "part_type.h"
#include "projectile_layout.h"
#include "unit_type.h"
#include <string.h>

extern "C" {
extern const char weaponCondition346[], weaponCondition347[];
extern const char retail_source_path_001d9ae8[], retail_source_path_001d9b14[];
int Unit_IsKindFour(SquadMember *);
int Unit_HasTypeFlagBit10(SquadMember *);
int provisional_sub_6d210(SquadMember *);
}

extern "C" int canFire(WeaponDefinition *weapon, void *targetRecord) {
    ProjectileTarget *target = static_cast<ProjectileTarget *>(targetRecord);
    if (!weapon)
        Game_Assert(346, retail_source_path_001d9ae8, weaponCondition346);
    if (!target)
        Game_Assert(347, retail_source_path_001d9b14, weaponCondition347);
    if (!Target_IsValid(target))
        return 0;
    if (weapon->mode == 5)
        return 0;

    switch (target->words[0]) {
    case 1:
        return weapon->canShootGround;
    case 2: {
        SquadMember *unit = nullptr;
        memcpy(&unit, reinterpret_cast<const unsigned char *>(target) + 8, sizeof(unit));
        if (!unit)
            return 0;
        if (Unit_IsKindFour(unit))
            return 0;
        if (weapon->unknown9f[0xa2 - 0x9f] && !Unit_HasTypeFlagBit10(unit))
            return 0;
        if (weapon->unknown9f[0xa3 - 0x9f] && Unit_HasTypeFlagBit10(unit))
            return 0;
        if (weapon->unknown9f[0xcd - 0x9f] &&
            *reinterpret_cast<int *>(&unit->unknowne4[0x10c - 0xe4]))
            return 0;
        if ((weapon->damage < 0 || *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(weapon) + 0x5c) < 0)
            && unit->type->maxHealth <= unit->health)
            return 0;
        if (weapon->unknown9f[0] && !provisional_sub_6d210(unit))
            return 1;
        if (weapon->canShootFlyers && provisional_sub_6d210(unit))
            return 1;
        return 0;
    }
    case 3:
        return weapon->unknown9f[1];
    }
    return 0;
}
