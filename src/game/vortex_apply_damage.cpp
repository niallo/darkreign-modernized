// Reconstruction of retail routine at RVA 0x8cde0..0x8ceed (269 bytes),
// @Vortex_ApplyDamage@4, belonging to D:\Dev\Projects\DarkReign\Vortex.c.
//
// Applies temporal-rift vortex weapon damage to every in-bounds map tile in
// the 10x10 tile window centered on the vortex sprite (posX + 127.5, posY + 127.5)
// whose tile center (tile * 24 + 12) lies within the scaled radius (scale * 128.0).

struct WeaponDefinition;

struct VortexOwner {
    unsigned char pad00[0x04];
    WeaponDefinition *weapon; // +0x04
    unsigned char pad08[0x1c];
    int team;                 // +0x24
};

struct Vortex {
    VortexOwner *owner; // +0x00
    int posX;           // +0x04: world pixel X
    int posY;           // +0x08: world pixel Y
    int life;           // +0x0c: remaining ticks
    float spinRate;     // +0x10
    float maxScale;     // +0x14
    float angle;        // +0x18
    float scale;        // +0x1c: current vortex scale
};

extern "C" {
// Bound retail data (config/bindings.json):
extern int g_mapWidth;  // RVA 0x1e5a7c (.data, _g_mapWidth)
extern int g_mapHeight; // RVA 0x1e5a80 (.data, _g_mapHeight)

// Unbound read-only float constants in .rdata (proposed bindings):
extern const float g_vortexHalfExtent; // RVA 0x1b2308 (.rdata, 127.5f = 0x42ff0000)
extern const float g_vortexBaseRadius; // RVA 0x1b2344 (.rdata, 128.0f = 0x43000000)

// Retail callee at RVA 0x50c50 (claimed as @provisional_sub_50c50@16 in src/weapon_50c50.cpp):
extern void __fastcall provisional_sub_50c50(int tileX, int tileY, WeaponDefinition *weapon, int team);

void __fastcall Vortex_ApplyDamage(Vortex *vortex)
{
    float radius = vortex->scale * g_vortexBaseRadius;
    int radiusSq = (int)(radius * radius);
    int centerX = (int)((float)vortex->posX + g_vortexHalfExtent);
    int centerY = (int)((float)vortex->posY + g_vortexHalfExtent);
    int startTileX = centerX / 24 - 5;
    int startTileY = centerY / 24 - 5;
    int tileY;
    int tileX;

    for (tileY = startTileY; startTileY + 10 > tileY; tileY++) {
        for (tileX = startTileX; startTileX + 10 > tileX; tileX++) {
            if (tileX >= 1 && g_mapWidth > tileX && tileY >= 1 && g_mapHeight > tileY) {
                int dx = centerX - (tileX * 24 + 12);
                int dy = centerY - (tileY * 24 + 12);
                if (dx * dx + dy * dy <= radiusSq) {
                    provisional_sub_50c50(tileX, tileY, vortex->owner->weapon, vortex->owner->team);
                }
            }
        }
    }
}
}
