#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x54ae0, 0x54cc0) (480 bytes)
// Provisional symbol: provisional_sub_54ae0
// Source unit clues: Swave.c (between Swave setup/init and WorldMark_IsVisible at 0x54cc0)

#include "anim.h"
#include "projectile.h"
#include "unit_id_handle.h"

struct SortDisplayElement;

struct Projectile {
    int id;
    WeaponDefinition *weapon;
    UnitId owner;
    alignas(8) ProjectileTarget target;
    unsigned char _dr_lp64_target_pad[12];
    int team;
    float remaining;

    AimVector position, velocity, normal, destination;
    float speed;
    int direction;
    SortDisplayElement *display;
    AnimIterator animation;
    int field78, field7c;
    char unknown80[16];

    Projectile *next, *previous;
};
DR_I386_SIZE_CHECK(CheckProjectileSize, sizeof(Projectile) == 0x98);

struct WorldMark {
    unsigned x, y;
    unsigned short kind;
    short offset;
};

struct WorldMarkSet {
    WorldMarkSet *next, *previous;
    WorldMark *marks;
    double angle;
    unsigned speed, x, y;
    int reach;
    int stepX, stepY;
    Projectile *projectile;
    short spacing;
    unsigned char count, capacity;
};
DR_I386_SIZE_CHECK(CheckWaveSize, sizeof(WorldMarkSet) == 56);

extern "C" {
extern WorldMarkSet *g_worldMarkSets;      // RVA 0x1da008
extern WorldMarkSet *waveTail;             // RVA 0x1da00c
extern int g_mapWidth;                     // RVA 0x1e5a7c
extern int g_mapHeight;                    // RVA 0x1e5a80
extern int g_gameTick;                     // RVA 0x3275bc

int __fastcall WorldMark_IsVisible(WorldMarkSet *wave, WorldMark *mark, int checkVisibility); // RVA 0x54cc0
void __fastcall provisional_sub_50c50(int tileX, int tileY, WeaponDefinition *weapon, int team); // RVA 0x50c50
void __fastcall Projectile_UnlinkActive(Projectile *projectile); // RVA 0x50360 (unbound)
void __fastcall Projectile_LinkFree(Projectile *projectile);     // RVA 0x50330 (unbound)
void __fastcall Game_FreeSlot(void *slotPtr);                    // RVA 0x262e0
}

static inline int clampCoord(int value, int limit) {
    if (value <= 0)
        value = 0;
    if (value >= limit)
        value = limit;
    return value;
}

static inline void destroyWave(WorldMarkSet *wave) {
    if (wave->previous)
        wave->previous->next = wave->next;
    else
        g_worldMarkSets = wave->next;

    if (wave->next)
        wave->next->previous = wave->previous;
    else
        waveTail = wave->previous;

    Projectile_UnlinkActive(wave->projectile);
    Projectile_LinkFree(wave->projectile);
    Game_FreeSlot(&wave->marks);
    Game_FreeSlot(&wave);
}

extern "C" void __fastcall Swave_Update() {
    WorldMarkSet *wave = g_worldMarkSets;
    while (wave) {
        WorldMarkSet *nextWave = wave->next;
        if (wave->reach > 0) {
            wave->reach -= wave->speed;
            wave->x += wave->stepX;
            wave->y += wave->stepY;
            if (wave->count < wave->capacity && (g_gameTick & 1)) {
                wave->count++;
            }
            for (int i = 0; i < wave->capacity; ++i) {
                WorldMark *mark = &wave->marks[i];
                mark->x += wave->stepX;
                mark->y += wave->stepY;
                mark->kind = (unsigned short)((mark->kind + 1) % 15);
                if ((g_gameTick & 1) && i < wave->count && WorldMark_IsVisible(wave, &wave->marks[i], 0)) {
                    WorldMark *hitMark = &wave->marks[i];
                    int tileX = clampCoord((int)((hitMark->x / 24) >> 8), g_mapWidth - 1);
                    int tileY = clampCoord((int)((hitMark->y / 24) >> 8), g_mapHeight - 1);
                    wave->projectile->position.x = (float)(hitMark->x >> 8);
                    wave->projectile->position.y = (float)(hitMark->y >> 8);
                    provisional_sub_50c50(tileX, tileY, wave->projectile->weapon, wave->projectile->team);
                }
            }
        } else {
            destroyWave(wave);
        }
        wave = nextWave;
    }
}
