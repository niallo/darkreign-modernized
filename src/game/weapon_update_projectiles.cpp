#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x52570, 0x52a2d) (1213 bytes).
// Queue symbol: provisional_sub_52570.
// Weapon.c per-tick projectile update routine: advances persistent damage
// ticks and recycles expired projectiles, steps projectile animation and
// target tracking, updates ballistic/homing/instant movement and detonation,
// emits smoke trail explosions, and refreshes sort-display state and fog
// visibility.

#include <math.h>
#include "anim.h"
#include "explosion.h"
#include "projectile.h"
#include "sortdisp.h"
#include "unit_id_handle.h"

struct ProjectileDamageInfo {
    int offenseClass;
    int weaponStrength;
    int areaEffect;
};

struct SoundResource;
struct WeaponSoundSlot {
    int index, volume, state;
    SoundResource *resource;
};

struct ProjectileWeaponDefinition {
    char name[64];
    int movement;
    float range;
    int field48, field4c, attribute50, firingInterval, attribute58;
    int directDamage, directDamageRadius;
    float speed;
    float acceleration;
    float maxSpeed;
    int turnRate;
    unsigned char field74;
    int energyWeapon;
    AnimType *animation;
    int smokeExplosionInterval;
    ExplosionType *smokeExplosion;
    ExplosionType *hitExplosion;
    ExplosionType *fireExplosion;
    int offense, damage, field98;
    unsigned char smartCollateral, canShootFlyers, canShootGround, canShootGroundUnits;
    unsigned char canShootBuildings, canShootIndirect, canOnlyShootHumans, canOnlyShootNonHumans;
    unsigned char canCancelBoosting, unknownA5[3];
    unsigned char hasPersistentDamage;
    unsigned char paddingA9[3];
    int persistentDamageTimes;
    int persistentDamageRate;
    ProjectileDamageInfo persistentDamageInfo;
    int fieldC0, fieldC4, fieldC8;
    unsigned char fieldCC, fieldCD, unknownCE[2], hasSelfDestruct;
    int fieldD4, fieldD8, fieldDC, fieldE0;
    WeaponSoundSlot fireSound;
    WeaponSoundSlot hitSound;
};

DR_I386_SIZE_CHECK(CheckProjectileWeaponSize, sizeof(ProjectileWeaponDefinition) == 0x104);

struct Projectile {
    int id;
    ProjectileWeaponDefinition *weapon;
    UnitId owner;
    alignas(8) ProjectileTarget target;
    unsigned char _dr_lp64_target_pad[12];
    int team;
    float remaining;
    AimVector position;
    AimVector velocity;
    AimVector normal;
    AimVector destination;
    float speed;
    int direction;
    SortDisplayElement *display;
    AnimIterator animation;
    int smokeTimer;
    int persistentDamageRemaining;
    int persistentDamageRate;
    ProjectileDamageInfo damageInfo;
    Projectile *next;
    Projectile *previous;
};

DR_I386_SIZE_CHECK(CheckProjectileSize, sizeof(Projectile) == 0x98);

extern "C" {
extern Projectile *g_projectileActiveHead; // RVA 0x1d9628
extern Projectile *g_projectileFreeHead;   // RVA 0x1d962c
extern int g_viewTeam;                     // RVA 0x34d664

void __fastcall provisional_sub_51440(Projectile *proj); // RVA 0x51440 (admitted claim provisional_sub_51440)
void __fastcall Weapon_DetonateProjectile(Projectile *proj);          // RVA 0x51da0
void __fastcall Direction_GetCosSin(int direction, float *outCos, float *outSin); // RVA 0x55910
int __fastcall Sprite_GetRotationCount(const Sprite *sprite);         // RVA 0x23840
int __fastcall Direction_ToSpriteRotation(unsigned direction, int rotations); // RVA 0x55960
int __fastcall Explosion_Create(
    ExplosionId *ref,
    ExplosionType *type,
    UnitPart *part,
    int palette,
    int frame,
    int direction,
    int x,
    int y,
    Sprite *sprite); // RVA 0x52f10
int __fastcall AnimIterator_Advance(AnimIterator *iterator); // RVA 0x984a0
void __fastcall SortDisplay_RemoveAndFree(SortDisplayElement *element); // RVA 0x7c660
void __fastcall SortDisplay_SetSprite(SortDisplayElement *element, Sprite *sprite); // RVA 0x7c8d0
void __fastcall SortDisplay_SetPosition(SortDisplayElement *element, int x, int y); // RVA 0x7c8e0
void __fastcall SortDisplay_GetPosition(SortDisplayElement *element, int *x, int *y); // RVA 0x7ccd0
void __fastcall SortDisplay_Show(SortDisplayElement *element); // RVA 0x7ce90
void __fastcall SortDisplay_Hide(SortDisplayElement *element); // RVA 0x7ceb0
int __fastcall Fog_IsTileRectVisible(int left, int top, int right, int bottom, int team); // RVA 0x1d0e0

void __fastcall Weapon_UpdateProjectile(Projectile *proj) {
    if (proj->persistentDamageRemaining) {
        if (--proj->persistentDamageRate > 0)
            return;

        provisional_sub_51440(proj);
        proj->persistentDamageRate = proj->weapon->persistentDamageRate;
        if (--proj->persistentDamageRemaining > 0)
            return;

        if (proj->next)
            proj->next->previous = proj->previous;
        if (proj->previous)
            proj->previous->next = proj->next;
        else
            g_projectileActiveHead = proj->next;

        proj->next = g_projectileFreeHead;
        if (g_projectileFreeHead)
            g_projectileFreeHead->previous = proj;
        proj->previous = 0;
        g_projectileFreeHead = proj;
        return;
    }

    if (proj->display && !AnimIterator_Advance(&proj->animation)) {
        SortDisplay_RemoveAndFree(proj->display);
        proj->display = 0;
    }

    if (Target_IsValid(&proj->target)) {
        AimPoint targetPos;
        Target_GetPosition(&proj->target, &targetPos);
        proj->destination.x = static_cast<float>(targetPos.x);
        proj->destination.y = static_cast<float>(targetPos.y);
    }

    int movement = proj->weapon->movement;
    if (movement == 0) {
        if (proj->remaining <= proj->speed) {
            proj->position.x += proj->normal.x * proj->remaining;
            proj->position.y += proj->normal.y * proj->remaining;
            Weapon_DetonateProjectile(proj);
            return;
        }
        proj->position.x += proj->velocity.x;
        proj->position.y += proj->velocity.y;
        proj->remaining -= proj->speed;
        if (proj->weapon->maxSpeed > proj->speed) {
            proj->speed += proj->weapon->acceleration;
            proj->velocity.x = proj->speed * proj->normal.x;
            proj->velocity.y = proj->speed * proj->normal.y;
        }
    } else if (movement == 1) {
        AimVector delta;
        delta.x = proj->destination.x - proj->position.x;
        delta.y = proj->destination.y - proj->position.y;
        float distSq = delta.y * delta.y + delta.x * delta.x;
        if (proj->speed * proj->speed >= distSq) {
            float cosVal;
            float sinVal;
            Direction_GetCosSin(proj->direction, &cosVal, &sinVal);
            float dist = static_cast<float>(sqrt(distSq));
            proj->position.x += sinVal * dist;
            proj->position.y -= cosVal * dist;
            Weapon_DetonateProjectile(proj);
            return;
        }
        if (proj->remaining < proj->speed) {
            float cosVal;
            float sinVal;
            Direction_GetCosSin(proj->direction, &cosVal, &sinVal);
            proj->position.x += sinVal * proj->remaining;
            proj->position.y -= cosVal * proj->remaining;
            Weapon_DetonateProjectile(proj);
            return;
        }

        proj->position.x += proj->velocity.x;
        proj->position.y += proj->velocity.y;
        proj->remaining -= proj->speed;

        delta.x = proj->destination.x - proj->position.x;
        delta.y = proj->destination.y - proj->position.y;

        if (proj->weapon->maxSpeed > proj->speed) {
            proj->speed += proj->weapon->acceleration;
            if (proj->speed > proj->weapon->maxSpeed)
                proj->speed = proj->weapon->maxSpeed;
        }

        int desiredDir = AimVector_Direction(&delta);
        proj->direction &= 0xffffff;
        if (desiredDir != proj->direction) {
            if (((desiredDir - proj->direction) & 0xffffff) < 0x800000) {
                proj->direction += proj->weapon->turnRate;
                if (((desiredDir - proj->direction) & 0xffffff) >= 0x800000)
                    proj->direction = desiredDir;
            } else {
                proj->direction -= proj->weapon->turnRate;
                if (((desiredDir - proj->direction) & 0xffffff) < 0x800000)
                    proj->direction = desiredDir;
            }
        }

        float cosVal;
        float sinVal;
        Direction_GetCosSin(proj->direction, &cosVal, &sinVal);
        proj->velocity.x = proj->speed * sinVal;
        proj->velocity.y = -(proj->speed * cosVal);
    } else if (movement == 5) {
        Weapon_DetonateProjectile(proj);
        return;
    }

    if (proj->weapon->smokeExplosion && proj->smokeTimer-- <= 0) {
        Sprite *sprite = proj->display ? proj->animation.sprite : 0;
        int frame = proj->display ? proj->animation.spriteFrame : 0;
        unsigned direction = static_cast<unsigned>(proj->direction) & 0xffffffu;
        int rotations = sprite ? Sprite_GetRotationCount(sprite) : 0;
        int rotation = Direction_ToSpriteRotation(direction, rotations);
        proj->smokeTimer = proj->weapon->smokeExplosionInterval;
        ExplosionId explosionId;
        Explosion_Create(
            &explosionId,
            proj->weapon->smokeExplosion,
            0,
            proj->team,
            frame,
            rotation,
            static_cast<int>(proj->position.x),
            static_cast<int>(proj->position.y),
            sprite);
    }

    if (proj->display) {
        Sprite *sprite = proj->animation.sprite;
        int frame = proj->animation.spriteFrame;
        unsigned direction = static_cast<unsigned>(proj->direction);
        int rotation = Direction_ToSpriteRotation(direction, Sprite_GetRotationCount(sprite));
        SortDisplay_SetFrame(proj->display, static_cast<unsigned>(frame));
        SortDisplay_SetSprite(proj->display, sprite);
        SortDisplay_SetPosition(
            proj->display,
            static_cast<int>(proj->position.x),
            static_cast<int>(proj->position.y));
        SortDisplay_SetDirection(proj->display, static_cast<unsigned>(rotation));

        int viewTeam = g_viewTeam;
        int tileX;
        int tileY;
        SortDisplay_GetPosition(proj->display, &tileX, &tileY);
        tileX = (tileX + 12) / 24;
        tileY = (tileY + 12) / 24;
        if (Fog_IsTileRectVisible(tileX, tileY, tileX + 2, tileY + 2, viewTeam))
            SortDisplay_Show(proj->display);
        else
            SortDisplay_Hide(proj->display);
    }
}
}
