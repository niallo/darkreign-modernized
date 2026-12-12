// GOG 2.1.0.46 DKREIGN.EXE RVA [0x50740, 0x50808) (200 B).
// Queue provisional symbol: provisional_sub_50740.
// Standalone unit-target eligibility helper matching the case-2 branch of
// canFire (RVA 0x50810, src/weapon_can_fire.cpp).

#include "part_type.h"
#include "unit.h"
#include "unit_type.h"

extern "C" {
int __fastcall Unit_IsKindFour(SquadMember *unit);
int __fastcall Unit_HasTypeFlagBit10(SquadMember *unit);
int __fastcall provisional_sub_6d210(SquadMember *unit);

int __fastcall Weapon_CanFireAtUnit(WeaponDefinition *weapon, SquadMember *unit) {
    if (Unit_IsKindFour(unit))
        return 0;
    if (weapon->unknown9f[0xa2 - 0x9f] && !Unit_HasTypeFlagBit10(unit))
        return 0;
    if (weapon->unknown9f[0xa3 - 0x9f] && Unit_HasTypeFlagBit10(unit))
        return 0;
    if (weapon->unknown9f[0xcd - 0x9f] &&
        unit->fireState)
        return 0;
    if ((weapon->damage < 0 || weapon->splashDamage < 0)
        && unit->health >= unit->type->maxHealth)
        return 0;
    if (weapon->unknown9f[0] && !provisional_sub_6d210(unit))
        return 1;
    if (weapon->canShootFlyers && provisional_sub_6d210(unit))
        return 1;
    return 0;
}
}
