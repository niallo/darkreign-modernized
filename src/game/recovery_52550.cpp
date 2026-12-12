/*
 * Recovery of 0x52550 (30 B, [0x52550, 0x5256e))
 * Queue symbol: @Projectile_UpdateAll@0
 */

struct ActiveProjectile {
    unsigned char pad0[0x90];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_144_0[48];
#endif
    ActiveProjectile *next;
};

extern "C" {
    extern ActiveProjectile *g_projectileActiveHead;
    void __fastcall Weapon_UpdateProjectile(ActiveProjectile *projectile);
}

extern "C" void __fastcall Projectile_UpdateAll(void) {
    ActiveProjectile *cur = g_projectileActiveHead;
    while (cur != 0) {
        ActiveProjectile *next = cur->next;
        Weapon_UpdateProjectile(cur);
        cur = next;
    }
}
