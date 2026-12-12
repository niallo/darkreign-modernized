#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x51f30, 0x52025) (245 bytes).
// Symbol: @initializeShot@4 (Weapon.c; called from Projectile_Create at RVA 0x52510).

#include "anim.h"
#include "projectile.h"
#include "unit_full.h"
#include "unit_id.h"
#include "unit_type.h"

struct SortDisplayElement;

struct ShotDamageInfo {
    int baseValue;  // +0x00 (weapon +0x90 -> projectile +0x84, scaled in mode 5)
    int strength;   // +0x04 (weapon +0x94 -> projectile +0x88)
    int areaRadius; // +0x08 (weapon +0x98 -> projectile +0x8c)
};

// Local view of WeaponDefinition matching LP64 WeaponRecord in src/tfweapon_allocate.cpp.
struct WeaponDefinition {
    char name[64];
    int mode;                       // +0x40
    float range;
    int field48, field4c, attribute50, firingInterval, attribute58;
    int directDamage, directDamageRadius;
    float speed, speed68, speed6c;
    int speed70;
    unsigned char field74;
    int energyWeapon;
    AnimType *animation;
    int smokeExplosionInterval;
    void *smokeExplosion, *hitExplosion, *fireExplosion;
    ShotDamageInfo damageInfo;      // +0x90..+0x9b (LP64: 168..179)
    unsigned char smartCollateral, canShootFlyers, canShootGround, canShootGroundUnits;
    unsigned char canShootBuildings, canShootIndirect, canOnlyShootHumans, canOnlyShootNonHumans;
    unsigned char canCancelBoosting, unknownA5[3], fieldA8;
    int fieldAC, fieldB0, fieldB4, fieldB8, fieldBC, fieldC0, fieldC4, fieldC8;
    unsigned char fieldCC, fieldCD, unknownCE[2], hasSelfDestruct;
    int curveLowHealth;             // +0xd4 (LP64: 236)
    int curveLowScale;              // +0xd8 (LP64: 240)
    int curveHighHealth;            // +0xdc (LP64: 244)
    int curveHighScale;             // +0xe0 (LP64: 248)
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
    ShotDamageInfo damageInfo;      // +0x84..+0x8f
    Projectile *next, *previous;
};

DR_I386_SIZE_CHECK(CheckProjectileSize, sizeof(Projectile) == 0x98);

extern "C" void __fastcall initializeShot(Projectile *proj) {
    WeaponDefinition *weapon = proj->weapon;
    proj->damageInfo = weapon->damageInfo;

    if (weapon->mode == 5) {
        int healthPercent = 0;
        if (UnitId_IsValid(&proj->owner)) {
            SquadMember *unit = proj->owner.unit;
            healthPercent = (unit->health * 100) / unit->type->maxHealth;
        }
        if (healthPercent <= 0) {
            healthPercent = 0;
        }
        if (healthPercent >= 100) {
            healthPercent = 100;
        }

        WeaponDefinition *w = proj->weapon;
        int x0, x1, y0, y1;
        if (healthPercent < w->curveLowHealth) {
            x0 = 0;
            y0 = 0;
            x1 = w->curveLowHealth;
            y1 = w->curveLowScale;
        } else if (healthPercent > w->curveHighHealth) {
            x0 = w->curveHighHealth;
            y0 = w->curveHighScale;
            x1 = 100;
            y1 = 100;
        } else {
            x0 = w->curveLowHealth;
            y0 = w->curveLowScale;
            x1 = w->curveHighHealth;
            y1 = w->curveHighScale;
        }

        int scale = y0;
        if (x1 > x0) {
            scale += ((healthPercent - x0) * (y1 - y0)) / (x1 - x0);
        }
        proj->damageInfo.baseValue = (proj->damageInfo.baseValue * scale) / 100;
    }
}
