/*
 * Reconstructed from DKREIGN.EXE (GOG 2.1.0.46)
 * RVA: 0x000513a0, Size: 157 bytes (0x9d)
 * Provisional queue symbol: provisional_sub_513a0
 */

struct ProjectileTypeInfo {
    unsigned char pad0[0xb0];
    int tickInterval;
};

struct ProjectileInstance {
    unsigned char pad0[0x4];
    ProjectileTypeInfo *type;
    unsigned char pad1[0x7c - 0x8];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_124_0[32];
#endif
    int remainingPulses;
    int tickCountdown;
    unsigned char pad2[0x90 - 0x84];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_144_1[8];
#endif
    ProjectileInstance *next;
    ProjectileInstance *prev;
};

extern "C" {
extern ProjectileInstance *g_projectileActiveHead;
extern ProjectileInstance *g_projectileFreeHead;

void __fastcall provisional_sub_51440(ProjectileInstance *proj);
}

extern "C" void __fastcall Projectile_UpdatePulse(ProjectileInstance *proj)
{
    if (--proj->tickCountdown <= 0)
    {
        provisional_sub_51440(proj);
        proj->tickCountdown = proj->type->tickInterval;
        if (--proj->remainingPulses <= 0)
        {
            if (proj->next != 0)
            {
                proj->next->prev = proj->prev;
            }
            if (proj->prev != 0)
            {
                proj->prev->next = proj->next;
            }
            else
            {
                g_projectileActiveHead = proj->next;
            }

            proj->next = g_projectileFreeHead;
            if (g_projectileFreeHead != 0)
            {
                g_projectileFreeHead->prev = proj;
            }
            proj->prev = 0;
            g_projectileFreeHead = proj;
        }
    }
}
