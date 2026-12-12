#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x503a0, 0x50454) (180 bytes).
// Reconstructed from Weapon.c initialization routine (provisional_sub_503a0),
// called during Tactics_InitCommonGameSystems() (RVA 0xe52c).
// Clears existing weapon records and active/free projectile lists, resets
// projectile ID and weapon counters, and allocates/initializes the default
// slot-0 WeaponRecord.

#include "projectile_layout.h"

struct WeaponRecord {
    unsigned char storage[320];
};
DR_I386_SIZE_CHECK(CheckWeaponRecordSize, sizeof(WeaponRecord) == 0x104);

extern "C" {
extern int weaponCount;
extern WeaponRecord *weaponRecords[];
extern Projectile *g_projectileActiveHead;
extern Projectile *g_projectileFreeHead;
extern int g_projectileNextId;

void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_FreeSlot(void **slot);
void __fastcall weapon_reset_504f0(WeaponRecord *weapon);

void __fastcall Weapon_Initialize()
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
    weaponCount = 0;

    WeaponRecord *weapon = static_cast<WeaponRecord *>(Game_Allocate(sizeof(WeaponRecord)));
    weapon_reset_504f0(weapon);
    weaponRecords[weaponCount++] = weapon;
}
}
