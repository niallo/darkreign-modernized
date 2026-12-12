#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x51da0, 0x51f27) (391 bytes).
// Weapon.c projectile detonation routine: plays the weapon hit sound, applies
// impact damage via provisional_sub_51440 (RVA 0x51440), spawns the hit
// explosion if configured, frees the projectile's sort-display element, and
// either arms persistent damage or recycles the projectile back to the free
// list (unless weapon movement mode == 3).

#include <math.h>
#include <stdio.h>
#include "anim.h"
#include "explosion.h"
#include "projectile.h"
#include "sortdisp.h"
#include "unit_id_handle.h"

struct SoundResource;

struct WeaponSoundSlot {
    int index;
    int volume;
    int state;
    SoundResource *resource;
};

struct ProjectileDamageInfo {
    int offenseClass;
    int weaponStrength;
    int areaEffect;
};

// Local layout view of WeaponDefinition covering the fields accessed during
// projectile detonation; matches LP64 WeaponRecord in src/tfweapon_allocate.cpp.
struct DetonateWeaponDefinition {
    char name[64];
    int movement;
    float range;
    int field48, field4c, attribute50, firingInterval, attribute58;
    int directDamage, directDamageRadius;
    float speed, speed68, speed6c;
    int speed70;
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

DR_I386_SIZE_CHECK(CheckDetonateWeaponSize, sizeof(DetonateWeaponDefinition) == 0x104);

struct Projectile {
    int id;
    DetonateWeaponDefinition *weapon;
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

int __fastcall IgiEvent_PlayPositionalSound(WeaponSoundSlot *request, int tileX, int tileY, int owner);
void __fastcall provisional_sub_51440(Projectile *proj); // RVA 0x51440 (admitted impact-damage claim)
int __fastcall Sprite_GetRotationCount(const Sprite *sprite);
int __fastcall Direction_ToSpriteRotation(unsigned direction, int rotations);
int __fastcall Explosion_Create(
    ExplosionId *ref,
    ExplosionType *type,
    UnitPart *part,
    int palette,
    int frame,
    int direction,
    int x,
    int y,
    Sprite *sprite);
void __fastcall SortDisplay_RemoveAndFree(SortDisplayElement *element);

void __fastcall Weapon_DetonateProjectile(Projectile *proj) {
    IgiEvent_PlayPositionalSound(
        &proj->weapon->hitSound,
        static_cast<int>(proj->position.x) / 24,
        static_cast<int>(proj->position.y) / 24,
        -1);

    provisional_sub_51440(proj);

    if (proj->weapon->hitExplosion) {
        Sprite *sprite = proj->display ? proj->animation.sprite : 0;
        int frame = proj->display ? proj->animation.spriteFrame : 0;
        unsigned direction = static_cast<unsigned>(proj->direction);
        int rotation = Direction_ToSpriteRotation(
            direction,
            sprite ? Sprite_GetRotationCount(sprite) : 0);
        ExplosionId explosionId;
        Explosion_Create(
            &explosionId,
            proj->weapon->hitExplosion,
            0,
            proj->team,
            frame,
            rotation,
            static_cast<int>(proj->position.x),
            static_cast<int>(proj->position.y),
            sprite);
    }

    if (proj->display) {
        SortDisplay_RemoveAndFree(proj->display);
        proj->display = 0;
    }

    if (proj->weapon->movement == 3)
        return;

    if (!proj->weapon->hasPersistentDamage) {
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

    proj->persistentDamageRemaining = proj->weapon->persistentDamageTimes;
    proj->persistentDamageRate = proj->weapon->persistentDamageRate;
    proj->damageInfo = proj->weapon->persistentDamageInfo;
}
}
