/*
 * Retail RVA: 0x52a60, size 40 bytes (queue symbol: provisional_sub_52a60).
 * Binds a weapon projectile handle to a projectile instance and its serial id.
 */
#include "retail_strings.h"

struct WeaponProjectile {
    int serial;
};

struct WeaponProjectileId {
    WeaponProjectile *projectile;
    int serial;
};

extern "C" {

extern char weaponCondition2018[]; /* 0x1d9d1c: "pid" */
extern char weaponFile2018[];      /* 0x1d9d20: "D:\\Dev\\Projects\\DarkReign\\Weapon.c" */

void __fastcall Game_Assert(int line, const char *file, const char *expr); /* 0x28740 */

void __fastcall Weapon_SetProjectileId(WeaponProjectileId *pid, WeaponProjectile *projectile)
{
    if (!pid) {
        DR_ASSERT_AT(2018, weaponFile2018, weaponCondition2018, "pid");
    }
    pid->serial = projectile->serial;
    pid->projectile = projectile;
}

}
