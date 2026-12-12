// GOG 2.1.0.46 DKREIGN.EXE RVA [0x52bb0, 0x52c35) (133 bytes).
// Legacy binding: @f_52bb0@0 -> semantic name: @Weapons_RegisterForSave@0.
// Called from the save-game registration routine at 0x8e849 alongside
// Explosions_RegisterForSave and Save_RegisterTeams. Registers the active
// projectile list head, each active projectile node (0x98 bytes, tag 0x1a)
// and its internal pointers via Save_RegisterProjectilePointers (0x81f80),
// and each weapon definition record (0x104 bytes, tag 0x27) in weaponRecords.

struct ProjectileNode {
    unsigned char body[0x90];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_144_0[48];
#endif
    ProjectileNode *next;
    unsigned char tail[0x04];
};

struct WeaponRecord {
    unsigned char body[0x104];
};

extern "C" {
extern ProjectileNode *g_projectileActiveHead; // 0x1d9628
extern int weaponCount;                        // 0x1d9624
extern WeaponRecord *weaponRecords[];          // 0x21b5d0

void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);      // 0x8e250
void __fastcall Save_RegisterBlock(int mode, void *data, int tag, int size);       // 0x8e300
void __fastcall Save_RegisterProjectilePointers(ProjectileNode *projectile);                     // 0x81f80

void __fastcall Weapons_RegisterForSave(void) {
    int i;
    ProjectileNode *projectile;

    Save_RegisterPointer(&g_projectileActiveHead, g_projectileActiveHead, 0x1a);
    Save_RegisterBlock(1, &g_projectileActiveHead, 1, sizeof(g_projectileActiveHead));

    for (projectile = g_projectileActiveHead; projectile != 0; projectile = projectile->next) {
        Save_RegisterProjectilePointers(projectile);
        Save_RegisterBlock(0, projectile, 0x1a, sizeof(ProjectileNode));
    }

    for (i = 0; i < weaponCount; ++i) {
        Save_RegisterBlock(3, weaponRecords[i], 0x27, sizeof(WeaponRecord));
    }
}
}
