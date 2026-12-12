#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x50460, 0x504ec) (140 bytes).
// Reconstructed from Weapon.c shutdown routine (provisional_sub_50460),
// called during game shutdown at RVA 0xe68d.
// Frees all allocated WeaponRecord entries in weaponRecords[], drains and frees
// both the active (g_projectileActiveHead) and free (g_projectileFreeHead)
// projectile lists, and resets weaponCount and g_projectileNextId to 0.
// Legacy binding / queue placeholder: @provisional_sub_50460@0.

#include "projectile_layout.h"

struct WeaponRecord {
    unsigned char storage[0x104];
};
DR_I386_SIZE_CHECK(CheckWeaponRecordSize, sizeof(WeaponRecord) == 0x104);

extern "C" {
extern int weaponCount;
extern WeaponRecord *weaponRecords[];
extern Projectile *g_projectileActiveHead;
extern Projectile *g_projectileFreeHead;
extern int g_projectileNextId;

void __fastcall Game_FreeSlot(void **slot);

void __fastcall Weapon_Shutdown()
{
    for (int i = 0; i < weaponCount; ++i) {
        Game_FreeSlot(reinterpret_cast<void **>(&weaponRecords[i]));
    }
    weaponCount = 0;

    while (g_projectileActiveHead) {
        Projectile *next = g_projectileActiveHead->next;
        Game_FreeSlot(reinterpret_cast<void **>(&g_projectileActiveHead));
        g_projectileActiveHead = next;
    }

    while (g_projectileFreeHead) {
        Projectile *next = g_projectileFreeHead->next;
        Game_FreeSlot(reinterpret_cast<void **>(&g_projectileFreeHead));
        g_projectileFreeHead = next;
    }

    g_projectileNextId = 0;
}
}
