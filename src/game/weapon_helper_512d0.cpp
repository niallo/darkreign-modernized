#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x512d0, 0x5139a) (202 bytes).
// Queue provisional symbol: @provisional_0512d0@44 (Weapon.c projectile damage helper).
// Computes distance from a projectile's position to a target point, evaluates
// base damage via Damage_Calculate using the projectile's damageInfo, applies
// shield absorption and shield bleed-through from the weapon definition, writes
// health damage, shield damage, secondary shield drain (2 * shieldDamage), and
// the full-damage flag, and returns the float distance to the target.

#include "anim.h"
#include "projectile.h"
#include "unit_id_handle.h"

struct SortDisplayElement;

struct ProjectileDamageInfo {
    int offenseClass;
    int weaponStrength;
    int areaEffect;
};

// Local layout view of WeaponDefinition covering the shield fields at +0x74
// and +0x78; promote into include/part_type.h during integration.
struct ImpactWeaponDefinition {
    unsigned char unknown00[0x74];
    unsigned char affectsShield;
    unsigned char padding75[3];
    int shieldBleedPercent;
};

DR_I386_SIZE_CHECK(CheckImpactWeaponSize, sizeof(ImpactWeaponDefinition) == 0x7c);

struct Projectile {
    int id;
    ImpactWeaponDefinition *weapon;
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
double __fastcall AimVector_Length(const AimVector *); // RVA 0x55890
int __fastcall Damage_Calculate(int offense, int defense, int baseDamage,
                                int scale, int radius, int distance,
                                int *fullDamage); // RVA 0x578c0
}

extern "C" float __fastcall Weapon_CalculateProjectileDamage(
    Projectile *projectile,
    int targetX,
    int targetY,
    int defenseClass,
    int defenseScale,
    int targetRadius,
    int targetShield,
    int *outHealthDamage,
    int *outShieldDamage,
    int *outShieldDrain,
    int *outFullDamage)
{
    AimVector delta;
    delta.x = projectile->position.x - static_cast<float>(targetX);
    delta.y = projectile->position.y - static_cast<float>(targetY);

    float distance = AimVector_Length(&delta);
    int effectiveDistance = static_cast<int>(distance) - targetRadius;
    if (effectiveDistance <= 0)
        effectiveDistance = 0;

    ProjectileDamageInfo damageInfo = projectile->damageInfo;
    int rawDamage = Damage_Calculate(
        damageInfo.offenseClass,
        defenseClass,
        damageInfo.weaponStrength,
        defenseScale,
        damageInfo.areaEffect,
        effectiveDistance,
        outFullDamage);

    int healthDamage;
    int shieldDamage;
    if (projectile->weapon->affectsShield) {
        healthDamage = rawDamage - targetShield;
        if (healthDamage <= 0)
            healthDamage = 0;
        if (targetShield > rawDamage)
            shieldDamage = rawDamage;
        else
            shieldDamage = targetShield;
    } else {
        healthDamage = rawDamage;
        shieldDamage = 0;
    }

    healthDamage += (projectile->weapon->shieldBleedPercent * shieldDamage) / 100;

    *outHealthDamage = healthDamage;
    *outShieldDamage = shieldDamage;
    *outShieldDrain = shieldDamage * 2;
    return distance;
}
