#include "dr_types.h"
#include "genllist_types.h"
#include "projectile_layout.h"

// Reconstruction of retail routine at RVA 0x8ca50..0x8cb0f (191 bytes),
// @setupMode2@4, belonging to D:\Dev\Projects\DarkReign\Vortex.c.
//
// Creates and initializes a temporal-rift Vortex instance for a mode-2
// projectile, clears the projectile's animation iterator, computes the
// vortex's screen-centered origin, lifetime, spin rate, and clamped maximum
// scale from the projectile's WeaponDefinition, and inserts the vortex into
// g_vortexList.
//
// Note: WeaponDefinition fields at +0x64 (warmupTicks/speed), +0x70
// (turnRate, 24-bit binary angle), and +0x98 (areaEffect) can be promoted
// into include/part_type.h during integration.

struct WeaponDefinition {
    unsigned char pad00[0x64];
    float warmupTicks; // +0x64: WeaponDefinition::speed / vortex warmup ticks
    unsigned char pad68[0x08];
    int turnRate;      // +0x70: 24-bit binary angular turn rate
    unsigned char pad74[0x24];
    int areaEffect;    // +0x98: area-of-effect radius in tiles
};

struct Vortex {
    Projectile *owner; // +0x00
    int posX;          // +0x04: world pixel X (destination.x - 127.5f)
    int posY;          // +0x08: world pixel Y (destination.y - 127.5f)
    int life;          // +0x0c: remaining ticks ((int)warmupTicks + 400)
    float spinRate;    // +0x10: per-frame angular increment in radians
    float maxScale;    // +0x14: peak vortex scale (clamped to <= 1.0f)
    float angle;       // +0x18: current rotation angle (starts at 0.0f)
    float scale;       // +0x1c: current vortex scale (starts at 0.1f)
};
DR_I386_SIZE_CHECK(CheckVortexSize, sizeof(Vortex) == 0x20);

extern "C" {
// Claimed callees (config/claims.json):
extern void __fastcall AnimIterator_Clear(AnimIterator *iterator); // RVA 0x98660
extern int __fastcall GLL_InsertBefore(GenList *gll, void *data);  // RVA 0x6a390

// Bound retail data (config/bindings.json):
extern GenList *g_vortexList;            // RVA 0x318a50 (.data)
extern const float g_vortexHalfExtent;   // RVA 0x1b2308 (.rdata, 127.5f = 0x42ff0000)

// Unbound read-only constants in .rdata (proposed bindings):
extern const double g_vortexPi;            // RVA 0x1b2318 (.rdata, 3.141592654)
extern const float g_vortexInvFullTurn;    // RVA 0x1b2320 (.rdata, 1.0f / 16777216.0f = 0x33800000)
extern const float g_vortexAreaToScale;    // RVA 0x1b2324 (.rdata, 0.09375f = 24.0f / 256.0f = 0x3dc00000)
extern const float g_vortexMaxScaleLimit;  // RVA 0x1b2328 (.rdata, 1.0f = 0x3f800000)

void __fastcall setupMode2(Projectile *projectile)
{
    Vortex *vortex;
    float scaledArea;

    AnimIterator_Clear(&projectile->animation);

    vortex = (Vortex *)Game_Allocate(sizeof(Vortex));
    vortex->owner = projectile;
    vortex->posX = (int)(projectile->destination.x - g_vortexHalfExtent);
    vortex->posY = (int)(projectile->destination.y - g_vortexHalfExtent);
    vortex->life = (int)projectile->weapon->warmupTicks + 400;
    vortex->angle = 0.0f;
    vortex->scale = 0.1f;

    vortex->spinRate = (float)((double)(((-projectile->weapon->turnRate) & 0xffffff) * 2) * g_vortexPi) * g_vortexInvFullTurn;

    scaledArea = (float)projectile->weapon->areaEffect * g_vortexAreaToScale;
    vortex->maxScale = (scaledArea < g_vortexMaxScaleLimit) ? scaledArea : g_vortexMaxScaleLimit;

    GLL_InsertBefore(g_vortexList, vortex);
}
}
