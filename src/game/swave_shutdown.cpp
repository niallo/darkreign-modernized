#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x54a20, 0x54ad7) (183 bytes)
// Queue symbol: @provisional_sub_54a20@0
// Source unit clues: Swave.c (between Swave init at 0x54730 and Swave_Update at 0x54ae0;
// called from mission shutdown sequence at RVA 0x0e688).

struct Projectile;
struct WorldMark;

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
DR_I386_SIZE_CHECK(CheckWorldMarkSetSize, sizeof(WorldMarkSet) == 56);

extern "C" {
WorldMarkSet *g_worldMarkSets = {};              // RVA 0x1da008
extern WorldMarkSet *waveTail;                     // RVA 0x1da00c
extern unsigned char *g_worldMarkScratch;          // RVA 0x21b7e4
extern const unsigned short *g_worldMarkMasks[16]; // RVA 0x21b7e8

void __fastcall Projectile_UnlinkActive(Projectile *projectile); // RVA 0x50360
void __fastcall Projectile_LinkFree(Projectile *projectile);     // RVA 0x50330
void __fastcall Game_FreeSlot(void *slotPtr);                    // RVA 0x262e0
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

extern "C" void __fastcall Swave_Shutdown() {
    while (g_worldMarkSets) {
        destroyWave(g_worldMarkSets);
    }
    for (int i = 0; i < 16; ++i) {
        if (g_worldMarkMasks[i]) {
            Game_FreeSlot(&g_worldMarkMasks[i]);
        }
    }
    if (g_worldMarkScratch) {
        Game_FreeSlot(&g_worldMarkScratch);
    }
}
