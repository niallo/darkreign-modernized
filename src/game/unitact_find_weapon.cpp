// Clean-room reconstruction of UnitType_FindWeapon from Unitact.c
// (GOG 2.1.0.46 decoded DKREIGN.EXE, RVA 0xa2920, size 175 bytes, [0xa2920, 0xa29cf)).
// Retail source clue: D:\Dev\Projects\DarkReign\Unitact.c line 3087 (assert "u").

#include "part_type.h"
#include "retail_strings.h"
#include "unit_type.h"

extern "C" {
extern const char unitCondition[];
extern const char unitFile[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall canFire(WeaponDefinition *weapon, void *target);
}

extern "C" WeaponDefinition *__fastcall UnitType_FindWeapon(UnitType *u, void *target)
{
    if (!u)
        DR_ASSERT_FILE_AT(3087, unitFile, "D:\\Dev\\Projects\\DarkReign\\Unitact.c",
                          unitCondition, "u");

    for (int i = 0; i < u->partinfo.count; i++) {
        PartType *part = u->partinfo.types[i];
        for (int j = 0; j < part->weaponCount; j++) {
            WeaponDefinition *weapon = part->weapons[j].weapon;
            if (!target)
                return weapon;
            if (canFire(weapon, target))
                return weapon;
        }
    }

    return 0;
}
