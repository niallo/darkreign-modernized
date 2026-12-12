/*
 * Clean-room reconstruction of RVA 0x52a90 (90 B, queue provisional_sub_52a90)
 * Source provenance: D:\Dev\Projects\DarkReign\Weapon.c (asserts at lines 2026, 2010)
 * Target: GOG 2.1.0.46 DKREIGN.EXE
 */

#include "retail_strings.h"

struct WeaponTarget {
    int id;
};

struct WeaponPidRef {
    WeaponTarget *target;
    int id;
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *expr);
extern char weaponAssertPidExpr2026[];
extern char retail_source_path_001d9d48[];
extern char weaponAssertPidExpr2010[];
extern char retail_source_path_001d9cf8[];
}

extern "C" int __fastcall Weapon_IsPidValid(WeaponPidRef *pid)
{
    if (!pid) {
        DR_ASSERT_FILE_AT(2026, retail_source_path_001d9d48,
                          "D:\\Dev\\Projects\\DarkReign\\Weapon.c",
                          weaponAssertPidExpr2026, "pid");
    }

    if (pid->target && pid->id == pid->target->id) {
        return 1;
    }

    if (!pid) {
        DR_ASSERT_FILE_AT(2010, retail_source_path_001d9cf8,
                          "D:\\Dev\\Projects\\DarkReign\\Weapon.c",
                          weaponAssertPidExpr2010, "pid");
    }

    pid->target = 0;
    pid->id = -1;
    return 0;
}
