#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x54ff0, 0x550a6) (182 bytes)
// Queue hint symbol: @f_54ff0@0 (renamed to Swave_RegisterSave)
// Source unit clues: Swave.c (follows WorldDraw_54ea0 at 0x54ea0; called from
// the save-state registration sequence at 0x8e85d alongside other module
// save-registration functions).

#include "save.h"

struct Projectile;

struct WorldMark {
    unsigned x, y;
    unsigned short kind;
    short offset;
};
DR_I386_SIZE_CHECK(CheckWorldMarkSize, sizeof(WorldMark) == 12);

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
extern WorldMarkSet *g_worldMarkSets; // RVA 0x1da008
extern WorldMarkSet *waveTail;        // RVA 0x1da00c

void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag); // RVA 0x8e250
}

extern "C" void __fastcall Swave_RegisterSave(void) {
    WorldMarkSet *wave;

    Save_RegisterPointer(&g_worldMarkSets, g_worldMarkSets, 0x3e);
    Save_RegisterPointer(&waveTail, waveTail, 0x3e);
    Save_RegisterBlock(1, &g_worldMarkSets, 1, sizeof(WorldMarkSet *));
    Save_RegisterBlock(1, &waveTail, 1, sizeof(WorldMarkSet *));

    wave = g_worldMarkSets;
    while (wave != 0) {
        Save_RegisterPointer(&wave->next, wave->next, 0x3e);
        Save_RegisterPointer(&wave->previous, wave->previous, 0x3e);
        Save_RegisterPointer(&wave->marks, wave->marks, 0x3f);
        Save_RegisterPointer(&wave->projectile, wave->projectile, 0x1a);
        Save_RegisterBlock(0, wave, 0x3e, sizeof(WorldMarkSet));
        Save_RegisterBlock(0, wave->marks, 0, wave->capacity * sizeof(WorldMark));
        wave = wave->next;
    }
}
