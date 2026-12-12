/*
 * Retail RVA: 0x52a30, size 42 bytes (queue symbol: provisional_sub_52a30).
 * Clears a weapon projectile handle, asserting that the handle pointer is non-null.
 */
#include "retail_strings.h"

struct WeaponProjectileId {
    void *projectile;
    int serial;
};

extern "C" {

extern char weaponAssertPidExpr2010[];    /* 0x1d9cf4: "pid" */
extern char retail_source_path_001d9cf8[]; /* 0x1d9cf8: "D:\\Dev\\Projects\\DarkReign\\Weapon.c" */

void __fastcall Game_Assert(int line, const char *file, const char *expr); /* 0x28740 */

void __fastcall Weapon_ClearProjectileId(WeaponProjectileId *pid)
{
    if (!pid) {
        DR_ASSERT_AT(2010, retail_source_path_001d9cf8, weaponAssertPidExpr2010, "pid");
    }
    pid->serial = -1;
    pid->projectile = 0;
}

}
