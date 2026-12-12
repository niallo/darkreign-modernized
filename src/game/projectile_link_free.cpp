// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x50330, 0x5035b) (43 bytes).
// Existing binding at 0x50330: @Projectile_LinkFree@4.
// Prepends a recycled Projectile node to the doubly-linked g_projectileFreeHead list.

#include "projectile_layout.h"

extern "C" {
extern Projectile *g_projectileFreeHead; // RVA 0x1d962c (_g_projectileFreeHead)

void __fastcall Projectile_LinkFree(Projectile *projectile) {
    projectile->next = g_projectileFreeHead;
    if (g_projectileFreeHead) {
        g_projectileFreeHead->previous = projectile;
    }
    projectile->previous = 0;
    g_projectileFreeHead = projectile;
}
}
