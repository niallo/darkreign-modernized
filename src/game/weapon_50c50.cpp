// LP64 override for src/weapon_50c50.cpp (provisional_sub_50c50 — shockwave/area tile damage).
// Uses canonical LP64 Building / BuildingType (building_full.h), SquadMember (unit.h),
// UnitType (unit_type.h), and WeaponDefinition (part_type.h).
#include "building_full.h"
#include "part_type.h"
#include "unit.h"
#include "unit_id_handle.h"
#include "unit_type.h"

struct BuildId {
    Building *building;
    int id;
};

extern "C" {
extern int g_gameTick;

Building * __fastcall BuildId_Get(BuildId *);
unsigned char __fastcall Team_HasMutualRelationship(int, int, int);
void __fastcall provisional_Team_c_routine_at_0x1cf0(int, int);
void __fastcall provisional_Team_c_routine_at_0x1d20(int, int, int, int);
SquadMember * __fastcall UnitId_GetUnit(UnitId *);
int __fastcall Damage_Calculate(int, int, int, int, int, int, int *);
SquadMember * __fastcall Unit_AtTile(int, int, int);
int __fastcall Unit_HasTypeFlagBit10(SquadMember *);
int __fastcall provisional_sub_6d210(SquadMember *);
int __fastcall Unit_IsKindFour(SquadMember *);
void __fastcall notifyOwner(SquadMember *, int);
void __fastcall Endcond_RecordDeadItem(int, int);
Building * __fastcall Build_GetAtTile(int, int);
void __fastcall Build_SetHealth(Building *, int);
}

static inline int weaponCanHitUnit(WeaponDefinition *weapon, SquadMember *unit) {
    if (Unit_IsKindFour(unit))
        return 0;
    if (weapon->unknown9f[0xa2 - 0x9f] && !Unit_HasTypeFlagBit10(unit))
        return 0;
    if (weapon->unknown9f[0xa3 - 0x9f] && Unit_HasTypeFlagBit10(unit))
        return 0;
    if (weapon->unknown9f[0xcd - 0x9f] &&
        unit->fireState)
        return 0;
    if ((weapon->damage < 0 || weapon->splashDamage < 0) &&
        unit->type->maxHealth <= unit->health)
        return 0;
    if (weapon->unknown9f[0] && !provisional_sub_6d210(unit))
        return 1;
    if (weapon->canShootFlyers && provisional_sub_6d210(unit))
        return 1;
    return 0;
}

static inline void damageBuilding(Building *b, WeaponDefinition *weapon, int team, int &fullDamage) {
    unsigned char *wBytes = reinterpret_cast<unsigned char *>(weapon);
    unsigned int defMask = static_cast<unsigned int>(b->type->defenseMask);
    int defLo = static_cast<int>(defMask & 0xffffu);
    int defHi = static_cast<int>((defMask >> 16) & 0xffffu);

    int dmg = Damage_Calculate(
        *reinterpret_cast<int *>(wBytes + 168),
        defLo,
        weapon->damage,
        defHi,
        *reinterpret_cast<int *>(wBytes + 176),
        0,
        &fullDamage);

    int newHealth = fullDamage ? 0 : (b->health - dmg);

    if (newHealth <= 0 && b->health > 0) {
        provisional_Team_c_routine_at_0x1cf0(team, b->team);
        if (b->flags & 8u) {
            Endcond_RecordDeadItem(b->id, team);
        }
    }

    Build_SetHealth(b, newHealth);
}

extern "C" void __fastcall provisional_sub_50c50(int tileX, int tileY, WeaponDefinition *weapon, int team) {
    int fullDamage = 0;
    unsigned char skipAllies = 0;
    if (weapon->mode == 4) {
        skipAllies = 1;
    }

    if (weapon->canShootGround) {
        Building *b = Build_GetAtTile(tileX, tileY);
        if (b) {
            if (!skipAllies || !Team_HasMutualRelationship(b->team, team, 4)) {
                int i;
                for (i = 0; i < 4; ++i) {
                    SquadMember *u = UnitId_GetUnit(&b->attachedUnits[i]);
                    if (u && u->x == tileX && u->y == tileY) {
                        break;
                    }
                }
                if (i == 4) {
                    damageBuilding(b, weapon, team, fullDamage);
                }
            }
        }
    }

    for (int layer = 0; layer < 3; ++layer) {
        SquadMember *unit = Unit_AtTile(layer, tileX, tileY);
        if (!unit)
            continue;
        if (!weaponCanHitUnit(weapon, unit))
            continue;
        if (skipAllies && Team_HasMutualRelationship(static_cast<int>(unit->teamIndex), team, 4))
            continue;

        Building *garrison = BuildId_Get(
            reinterpret_cast<BuildId *>(reinterpret_cast<unsigned char *>(unit) + 488));
        if (garrison) {
            damageBuilding(garrison, weapon, team, fullDamage);
        } else {
            unsigned char *uType = reinterpret_cast<unsigned char *>(unit->type);
            unsigned char *wBytes = reinterpret_cast<unsigned char *>(weapon);

            int dmg = Damage_Calculate(
                *reinterpret_cast<int *>(wBytes + 168),
                static_cast<int>(*reinterpret_cast<signed char *>(uType + 268)),
                weapon->damage,
                *reinterpret_cast<int *>(uType + 272),
                *reinterpret_cast<int *>(wBytes + 176),
                0,
                &fullDamage);

            int newHealth = fullDamage ? 0 : (unit->health - dmg);

            if (newHealth <= 0 && unit->health > 0) {
                provisional_Team_c_routine_at_0x1d20(team, static_cast<int>(unit->teamIndex), unit->x, unit->y);
                if (unit->flags & 0x200u) {
                    Endcond_RecordDeadItem(unit->id, team);
                }
            }

            notifyOwner(unit, newHealth);
            *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(unit) + 312) = g_gameTick;
        }
    }
}
