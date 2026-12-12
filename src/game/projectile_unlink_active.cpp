// LP64 override for src/projectile_unlink_active.cpp (Projectile_UnlinkActive).
// Uses canonical LP64 Projectile from projectile_layout.h.
#include "projectile_layout.h"

extern "C" {
extern Projectile *g_projectileActiveHead;

void __fastcall Projectile_UnlinkActive(Projectile *projectile) {
    if (projectile->next != 0) {
        projectile->next->previous = projectile->previous;
    }
    if (projectile->previous != 0) {
        projectile->previous->next = projectile->next;
    } else {
        g_projectileActiveHead = projectile->next;
    }
    projectile->next = 0;
    projectile->previous = 0;
}
}
