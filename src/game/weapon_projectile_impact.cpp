#include "dr_types.h"
#include "anim.h"
#include "building_id.h"
#include "part_type.h"
#include "projectile.h"
#include "unit.h"
#include "unit_id_handle.h"
#include "unit_type.h"

struct SortDisplayElement;

struct ProjectileDamageInfo {
    int field00;
    int field04;
    int radius;
};

struct Projectile {
    int id;
    WeaponDefinition *weapon;
    UnitId owner;
    alignas(8) ProjectileTarget target;
    unsigned char _dr_lp64_target_pad[12];
    int team;
    float remaining;

    AimVector position, velocity, normal, destination;
    float speed;
    int direction;
    SortDisplayElement *display;
    AnimIterator animation;
    int field78, field7c;
    int field80;

    ProjectileDamageInfo damageInfo;

    Projectile *next, *previous;
};

DR_I386_SIZE_CHECK(CheckProjectileSize, sizeof(Projectile) == 0x98);

struct UnitAreaIterator {
    alignas(8) unsigned char opaque[72];
};

extern "C" {
extern const char weaponCondition346[], weaponCondition347[];
extern const char retail_source_path_001d9ae8[], retail_source_path_001d9b14[];
extern const char p_1d9c0c[], p_1d9c14[];
extern int g_gameTick;
extern int g_viewTeam;
extern unsigned char g_teamLockRelationships;
extern void *g_relationshipPathEffect;
extern void *g_msgAllyAttack;
extern void *g_msgAttacked;
extern int g_unitActRetaliateStep;
extern const float p_1b21b0;
extern const float p_1b21b4;

void __fastcall Game_Assert(int line, const char *file, const char *condition);
SquadMember * __fastcall UnitId_GetUnit(UnitId *);
int __fastcall UnitId_IsValid(UnitId *);
Building * __fastcall BuildId_Get(BuildId *);
int __fastcall provisional_sub_6d210(SquadMember *);
int __fastcall Unit_IsKindFour(SquadMember *);
int __fastcall Unit_HasTypeFlagBit10(SquadMember *);
void * __fastcall Regions_FindAtPoint(int, int);
void * __fastcall Ovl_FindAtPoint(int, int);
void __fastcall Ovl_Damage(void *, int);
Building * __fastcall Build_GetAtTile(int, int);
void __fastcall Weapon_DamageBuilding(Building *, Projectile *, int *);
void __fastcall Target_InitFromEntity(ProjectileTarget *, int, SquadMember *, Building *, int, int);
float __fastcall Weapon_CalculateProjectileDamage(Projectile *, int, int, int, int, int, int, int *, int *, int *, int *);
void __fastcall Unit_ApplyBooster(SquadMember *, WeaponDefinition *);
void __fastcall provisional_Team_c_routine_at_0x1d20(int, int, int, int);
void __fastcall Endcond_RecordDeadItem(int, int);
void __fastcall notifyOwner(SquadMember *, int);
int __fastcall Team_GetRelationship(int, int);
void __fastcall UnitAct_RespondToAttack(SquadMember *, SquadMember *, int);
void __fastcall provisional_team_1bb0(int, int, int);
void __fastcall Gamemsg_Play(void *);
unsigned char __fastcall Team_HasMutualRelationship(int, int, int);
void __fastcall Effect_PlayAt(void *, int, int);
void __fastcall provisional_Unitmisc_c_routine_at_0x6cda0(SquadMember *, unsigned);
void __fastcall UnitAreaIterator_Start(UnitAreaIterator *, int, int, int, int, int, int, int);
SquadMember * __fastcall UnitAreaIterator_Next(UnitAreaIterator *);
}

static inline int weaponCanHitUnit(WeaponDefinition *weapon, SquadMember *unit) {
    if (Unit_IsKindFour(unit))
        return 0;
    if (weapon->unknown9f[0xa2 - 0x9f] && !Unit_HasTypeFlagBit10(unit))
        return 0;
    if (weapon->unknown9f[0xa3 - 0x9f] && Unit_HasTypeFlagBit10(unit))
        return 0;
    if (weapon->unknown9f[0xcd - 0x9f] && unit->fireState)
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

static inline int canFireInline(WeaponDefinition *weapon, ProjectileTarget *target) {
    if (!weapon)
        Game_Assert(346, retail_source_path_001d9ae8, weaponCondition346);
    if (!reinterpret_cast<unsigned long>(target))
        Game_Assert(347, retail_source_path_001d9b14, weaponCondition347);
    if (!Target_IsValid(target))
        return 0;
    if (weapon->mode == 5)
        return 0;

    switch (target->words[0]) {
    case 1:
        return weapon->canShootGround;
    case 2: {
        SquadMember *u = 0;
        memcpy(&u, reinterpret_cast<const unsigned char *>(target) + 8, sizeof(u));
        return u ? weaponCanHitUnit(weapon, u) : 0;
    }
    case 3:
        return weapon->unknown9f[0xa0 - 0x9f];
    }
    return 0;
}

static inline unsigned char canSplashHitUnit(Projectile *proj, SquadMember *unit) {
    if (!reinterpret_cast<unsigned long>(proj))
        Game_Assert(732, p_1d9c14, p_1d9c0c);

    WeaponDefinition *weapon = proj->weapon;
    if (*reinterpret_cast<unsigned char *>(reinterpret_cast<unsigned char *>(weapon) + 0x9c) &&
        static_cast<int>(unit->teamIndex) == proj->team)
        return 0;

    if (!(unit->flags & 8)) {
        if (!weaponCanHitUnit(weapon, unit))
            return 0;
    }

    SquadMember *targetUnit = 0;
    if (proj->target.words[0] == 2) {
        targetUnit = UnitId_GetUnit(reinterpret_cast<UnitId *>(
            reinterpret_cast<unsigned char *>(&proj->target) + 8));
        if (targetUnit == unit)
            return 0;
    }

    if (provisional_sub_6d210(unit)) {
        if (proj->target.words[0] != 2)
            return 0;
        if (!targetUnit || !provisional_sub_6d210(targetUnit))
            return 0;
        return 1;
    }

    if (unit->flags & 8) {
        if (proj->target.words[0] == 1)
            return 1;
        if (proj->target.words[0] != 2)
            return 0;
        if (!targetUnit)
            return 0;
        if (!proj->weapon->canShootGround)
            return 0;
        if (static_cast<int>(proj->position.x + p_1b21b4) / 24 != targetUnit->x)
            return 1;
        if (static_cast<int>(proj->position.y + p_1b21b4) / 24 != targetUnit->y)
            return 1;
        return 0;
    }

    return 1;
}

extern "C" void __fastcall provisional_sub_51440(Projectile *proj) {
    int targetTeam = -1;
    int totalDamage = 0;
    unsigned char targetIsFlyer = 0;

    int posX = static_cast<int>(proj->position.x);
    int posY = static_cast<int>(proj->position.y);
    int tileX = (posX + 12) / 24;
    int tileY = (posY + 12) / 24;

    Target_IsValid(&proj->target);
    if (proj->target.words[0] == 2) {
        SquadMember *u = UnitId_GetUnit(reinterpret_cast<UnitId *>(
            reinterpret_cast<unsigned char *>(&proj->target) + 8));
        if (u)
            targetTeam = u->teamIndex;
    } else if (proj->target.words[0] == 3) {
        Building *b = BuildId_Get(reinterpret_cast<BuildId *>(
            reinterpret_cast<unsigned char *>(&proj->target) + 8));
        if (b)
            targetTeam = *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(b) + 152);
    }

    ProjectileDamageInfo damageInfo = proj->damageInfo;

    if (proj->target.words[0] == 2) {
        SquadMember *u = UnitId_GetUnit(reinterpret_cast<UnitId *>(
            reinterpret_cast<unsigned char *>(&proj->target) + 8));
        if (u && provisional_sub_6d210(u))
            targetIsFlyer = 1;
    }

    if (!targetIsFlyer) {
        void *cell1 = Regions_FindAtPoint(posX, posY);
        if (cell1) {
            *reinterpret_cast<int *>(
                reinterpret_cast<unsigned char *>(cell1) + 0x18 + proj->team * 4) += damageInfo.field04;
        }
        void *cell2 = Ovl_FindAtPoint(posX, posY);
        if (cell2) {
            Ovl_Damage(cell2, damageInfo.field04);
        }
        if (proj->weapon->unknown9f[0xa0 - 0x9f]) {
            Building *b = Build_GetAtTile(tileX, tileY);
            if (b) {
                int i;
                SquadMember *garrisoned = 0;
                for (i = 0; i < 4; ++i) {
                    SquadMember *u = UnitId_GetUnit(
                        reinterpret_cast<UnitId *>(reinterpret_cast<unsigned char *>(b) + 48 + i * 16));
                    if (u && u->x == tileX && u->y == tileY) {
                        garrisoned = u;
                        break;
                    }
                }
                if (i == 4) {
                    Weapon_DamageBuilding(b, proj, &totalDamage);
                } else {
                    Target_InitFromEntity(&proj->target, 2, garrisoned, 0, -1, -1);
                }
            }
        }
    }

    if (proj->target.words[0] == 2 && Target_IsValid(&proj->target) &&
        canFireInline(proj->weapon, &proj->target)) {
        SquadMember *unit = 0;
        memcpy(&unit, reinterpret_cast<const unsigned char *>(&proj->target) + 8, sizeof(unit));
        Building *garrison = BuildId_Get(
            reinterpret_cast<BuildId *>(reinterpret_cast<unsigned char *>(unit) + 488));
        if (garrison) {
            Weapon_DamageBuilding(garrison, proj, &totalDamage);
        } else {
            int dmg, val2, val3, killFlag;
            UnitType *ut = unit->type;
            Weapon_CalculateProjectileDamage(
                proj,
                *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(unit) + 408),
                *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(unit) + 412),
                static_cast<int>(*reinterpret_cast<signed char *>(reinterpret_cast<unsigned char *>(ut) + 268)),
                *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(ut) + 272),
                static_cast<int>(*reinterpret_cast<unsigned char *>(reinterpret_cast<unsigned char *>(ut) + 276)),
                0,
                &dmg,
                &val2,
                &val3,
                &killFlag);

            WeaponDefinition *w = proj->weapon;
            dmg += *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(w) + 0x5c);
            val3 += *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(w) + 0x60);

            if (w->unknown9f[0xcd - 0x9f])
                Unit_ApplyBooster(unit, w);

            if (proj->weapon->unknown9f[0xa4 - 0x9f] &&
                *reinterpret_cast<int *>(&unit->unknowne4[0x10c - 0xe4]) != 0) {
                *reinterpret_cast<int *>(&unit->unknowne4[0x10c - 0xe4]) = 0;
                *reinterpret_cast<int *>(&unit->unknowne4[0x110 - 0xe4]) = 0;
                *reinterpret_cast<int *>(&unit->unknowne4[0x114 - 0xe4]) = 0;
                val3 = 0;
                val2 = 0;
                dmg = 0;
            }

            if (killFlag)
                dmg = unit->health;

            if (unit->health - dmg <= 0 && unit->health > 0) {
                provisional_Team_c_routine_at_0x1d20(proj->team, unit->teamIndex, unit->x, unit->y);
                if (unit->flags & 0x200)
                    Endcond_RecordDeadItem(unit->id, proj->team);
            }

            notifyOwner(unit, unit->health - dmg);
            *reinterpret_cast<int *>(&unit->unknowne4[0xf0 - 0xe4]) = g_gameTick;

            if (Team_GetRelationship(proj->team, unit->teamIndex) == 1 || dmg > 0) {
                UnitAct_RespondToAttack(unit, UnitId_GetUnit(&proj->owner), dmg);
            }

            if (dmg > 0) {
                if (proj->team < 8 && unit->teamIndex < 8) {
                    unsigned char playedAlert = 0;
                    if (Team_GetRelationship(proj->team, unit->teamIndex) == 2) {
                        provisional_team_1bb0(proj->team, unit->teamIndex, 1);
                        if (static_cast<int>(unit->teamIndex) == g_viewTeam && !g_teamLockRelationships) {
                            playedAlert = 1;
                            Gamemsg_Play(g_relationshipPathEffect);
                        }
                    }
                    if (Team_GetRelationship(unit->teamIndex, proj->team) == 2) {
                        provisional_team_1bb0(unit->teamIndex, proj->team, 1);
                        if (proj->team == g_viewTeam && !playedAlert && !g_teamLockRelationships) {
                            Gamemsg_Play(g_relationshipPathEffect);
                        }
                    }
                }
                if (g_viewTeam == static_cast<int>(unit->teamIndex) &&
                    static_cast<int>(unit->teamIndex) != proj->team) {
                    if (Team_HasMutualRelationship(proj->team, unit->teamIndex, 4))
                        Effect_PlayAt(g_msgAllyAttack, tileX, tileY);
                    else
                        Effect_PlayAt(g_msgAttacked, tileX, tileY);
                }
            }

            if (static_cast<int>(unit->teamIndex) != proj->team || proj->weapon->damage < 0) {
                totalDamage += (dmg < 0 ? -dmg : dmg);
            }
        }
    }

    if (UnitId_IsValid(&proj->owner) && totalDamage != 0) {
        provisional_Unitmisc_c_routine_at_0x6cda0(proj->owner.unit, totalDamage);
    }

    int radius = proj->damageInfo.radius;
    int minRadius = g_unitActRetaliateStep * 24;
    if (radius <= minRadius)
        radius = minRadius;
    float fradius = static_cast<float>(radius);
    int minTileX = static_cast<int>((proj->position.x - fradius) * p_1b21b0);
    int minTileY = static_cast<int>((proj->position.y - fradius) * p_1b21b0);
    int maxTileX = static_cast<int>((proj->position.x + fradius) * p_1b21b0);
    int maxTileY = static_cast<int>((proj->position.y + fradius) * p_1b21b0);
    extern int g_mapWidth;
    extern int g_mapHeight;
    int maxMapX = (g_mapWidth > 0) ? (g_mapWidth - 1) : 0;
    int maxMapY = (g_mapHeight > 0) ? (g_mapHeight - 1) : 0;
    if (minTileX < 0) minTileX = 0;
    if (minTileY < 0) minTileY = 0;
    if (minTileX > maxMapX) minTileX = maxMapX;
    if (minTileY > maxMapY) minTileY = maxMapY;
    if (maxTileX > maxMapX) maxTileX = maxMapX;
    if (maxTileY > maxMapY) maxTileY = maxMapY;
    if (maxTileX < minTileX) maxTileX = minTileX;
    if (maxTileY < minTileY) maxTileY = minTileY;

    for (int team = 0; team < 9; ++team) {
        UnitAreaIterator iter;
        UnitAreaIterator_Start(&iter, team, 0, 6, minTileX, minTileY, maxTileX, maxTileY);
        SquadMember *unit;
        while ((unit = UnitAreaIterator_Next(&iter)) != 0) {
            if (!canSplashHitUnit(proj, unit))
                continue;

            UnitType *ut = unit->type;
            unsigned int armorVal;
            if (unit->flags & 8) {
                armorVal = (*reinterpret_cast<unsigned int *>(reinterpret_cast<unsigned char *>(ut) + 272));
            } else {
                armorVal = *reinterpret_cast<unsigned int *>(reinterpret_cast<unsigned char *>(ut) + 272);
            }

            int dmg, val2, val3, killFlag;
            Weapon_CalculateProjectileDamage(
                proj,
                *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(unit) + 408),
                *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(unit) + 412),
                static_cast<int>(*reinterpret_cast<signed char *>(reinterpret_cast<unsigned char *>(ut) + 268)),
                static_cast<int>(armorVal),
                static_cast<int>(*reinterpret_cast<unsigned char *>(reinterpret_cast<unsigned char *>(ut) + 276)),
                0,
                &dmg,
                &val2,
                &val3,
                &killFlag);

            if (killFlag)
                dmg = unit->health;

            if (unit->health - dmg <= 0 && unit->health > 0) {
                provisional_Team_c_routine_at_0x1d20(proj->team, unit->teamIndex, unit->x, unit->y);
                if (unit->flags & 0x200)
                    Endcond_RecordDeadItem(unit->id, proj->team);
            }

            if (dmg != 0) {
                notifyOwner(unit, unit->health - dmg);
                *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(unit) + 0xf0) = g_gameTick;
            }

            if (unit->type->flags & 0x10000000)
                continue;

            if (dmg <= 0) {
                if (targetTeam == -1)
                    continue;
                if (Team_GetRelationship(proj->team, targetTeam) == 4)
                    continue;
                if (targetTeam != static_cast<int>(unit->teamIndex)) {
                    if (Team_GetRelationship(targetTeam, unit->teamIndex) != 4)
                        continue;
                    if (Team_GetRelationship(proj->team, unit->teamIndex) != 1)
                        continue;
                }
            }

            UnitAct_RespondToAttack(unit, UnitId_GetUnit(&proj->owner), dmg);
        }
    }
}
