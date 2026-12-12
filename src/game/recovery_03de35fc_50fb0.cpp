#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE decoded [0x50fb0, 0x512b0) (768 bytes).
// Existing legacy binding: @provisional_050fb0@12.
// Semantic name: @Weapon_DamageBuilding@12 (Weapon.c, called from projectile impact 0x51440).

#include "anim.h"
#include "building_full.h"
#include "projectile.h"
#include "unit.h"

struct UnitAreaIterator {
    alignas(8) unsigned char opaque[72];
};

struct SortDisplayElement;

struct ProjectileDamageInfo {
    int offense;
    int baseDamage;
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

extern "C" {
extern const float p_1b21b0;          // RVA 0x1b21b0 (1.0f / 24.0f)
extern int proposed_data_1d9620;      // RVA 0x1d9620 (building retaliation radius in tiles, 12)
extern void *g_relationshipPathEffect; // RVA 0x3183ac
extern void *g_msgAllyAttack;         // RVA 0x318434
extern void *g_msgUnderAttack;        // RVA 0x318438
extern void *g_msgAllyUnderAttack;    // RVA 0x31843c
extern void *g_msgAttacked;           // RVA 0x318440
extern unsigned char g_teamLockRelationships; // RVA 0x34f176

int __fastcall Damage_Calculate(int offense, int defense, int baseDamage,
                                int scale, int radius, int distance, int *fullDamage);
int __fastcall UnitId_IsValid(UnitId *unitId);
SquadMember *__fastcall UnitId_GetUnit(UnitId *unitId);
void __fastcall provisional_sub_7b6d0(int team, int tileX, int tileY, int flag, int attackerX, int attackerY);
void __fastcall UnitAreaIterator_Start(
    UnitAreaIterator *iterator, int team, int relationshipMask, int movementType,
    int minX, int minY, int maxX, int maxY);
SquadMember *__fastcall UnitAreaIterator_Next(UnitAreaIterator *iterator);
void __fastcall UnitAct_RespondToAttack(SquadMember *unit, SquadMember *attacker, int damage);
void __fastcall provisional_Team_c_routine_at_0x1cf0(int attackerTeam, int victimTeam);
void __fastcall Endcond_RecordDeadItem(int itemId, int attackerTeam);
void __fastcall Build_SetHealth(Building *building, int health);
int __fastcall Team_GetRelationship(int fromTeam, int toTeam);
void __fastcall provisional_team_1bb0(int fromTeam, int toTeam, int relationship);
void __fastcall Gamemsg_Play(void *msg);
unsigned char __fastcall Team_HasMutualRelationship(int teamA, int teamB, int relationship);
int __fastcall Effect_PlayAt(void *msg, int tileX, int tileY);
}

extern "C" void __fastcall Weapon_DamageBuilding(Building *building, Projectile *proj, int *totalDamage)
{
    BuildingType *buildingType = building->type;
    int tileX = (static_cast<int>(proj->position.x) + 12) / 24;
    int tileY = (static_cast<int>(proj->position.y) + 12) / 24;

    ProjectileTarget *target = &proj->target;
    ProjectileDamageInfo damageInfo = proj->damageInfo;

    const unsigned short *defenseFields =
        reinterpret_cast<const unsigned short *>(&buildingType->defenseMask);
    int fullDamage;
    int damage = Damage_Calculate(
        damageInfo.offense,
        static_cast<int>(defenseFields[0]),
        damageInfo.baseDamage,
        static_cast<int>(defenseFields[1]),
        damageInfo.radius,
        0,
        &fullDamage);

    if (proj->team != building->team) {
        *totalDamage += (damage < 0 ? -damage : damage);

        if (UnitId_IsValid(&proj->owner)) {
            SquadMember *ownerUnit = proj->owner.unit;
            provisional_sub_7b6d0(building->team, tileX, tileY, 1, ownerUnit->x, ownerUnit->y);
        } else {
            provisional_sub_7b6d0(building->team, tileX, tileY, 1, -1, -1);
        }

        int radius = proj->damageInfo.radius;
        int minRadius = proposed_data_1d9620 * 24;
        if (radius <= minRadius) {
            radius = minRadius;
        }
        float fradius = static_cast<float>(radius);
        int minTileX = static_cast<int>((proj->position.x - fradius) * p_1b21b0);
        int minTileY = static_cast<int>((proj->position.y - fradius) * p_1b21b0);
        int maxTileX = static_cast<int>((proj->position.x + fradius) * p_1b21b0);
        int maxTileY = static_cast<int>((proj->position.y + fradius) * p_1b21b0);

        UnitAreaIterator iter;
        UnitAreaIterator_Start(&iter, building->team, 0, 6, minTileX, minTileY, maxTileX, maxTileY);
        SquadMember *unit;
        while ((unit = UnitAreaIterator_Next(&iter)) != 0) {
            UnitAct_RespondToAttack(unit, UnitId_GetUnit(&proj->owner), 0);
        }
    }

    int newHealth = 0;
    if (!fullDamage) {
        newHealth = building->health - damage;
    }

    if (newHealth <= 0 && building->health > 0) {
        provisional_Team_c_routine_at_0x1cf0(proj->team, building->team);
        if (building->flags & 8) {
            Endcond_RecordDeadItem(building->id, proj->team);
        }
    }

    Build_SetHealth(building, newHealth);

    if (proj->team < 8 && building->team < 8) {
        unsigned char playedAlert = 0;
        if (Team_GetRelationship(proj->team, building->team) == 2) {
            provisional_team_1bb0(proj->team, building->team, 1);
            if (building->team == g_viewTeam && !g_teamLockRelationships) {
                Gamemsg_Play(g_relationshipPathEffect);
                playedAlert = 1;
            }
        }
        if (Team_GetRelationship(building->team, proj->team) == 2 && building->team < 8) {
            provisional_team_1bb0(building->team, proj->team, 1);
            if (proj->team == g_viewTeam && !playedAlert && !g_teamLockRelationships) {
                Gamemsg_Play(g_relationshipPathEffect);
            }
        }
    }

    if (target->words[0] == 3 && proj->team != building->team) {
        if (g_viewTeam == building->team) {
            if (Team_HasMutualRelationship(g_viewTeam, proj->team, 4)) {
                Effect_PlayAt(g_msgAllyAttack, tileX, tileY);
            } else if (!Effect_PlayAt(g_msgUnderAttack, tileX, tileY)) {
                Effect_PlayAt(g_msgAttacked, tileX, tileY);
            }
        } else if (Team_HasMutualRelationship(g_viewTeam, building->team, 4)) {
            Effect_PlayAt(g_msgAllyUnderAttack, tileX, tileY);
        }
    }
}
