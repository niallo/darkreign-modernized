#include "battle_camera.h"
#include "dr_types.h"
#include <math.h>
#include "projectile_layout.h"
#include "game_error.h"

struct WeaponDefinition {
    char unknown00[0x44];
    float reach;
    char unknown48[0x64-0x48];
    float speed, nodes, spacing;
};

struct WorldMark {
    unsigned x, y;
    unsigned short kind;
    short offset;
};
struct WorldMarkSet {
    WorldMarkSet *next, *previous;
    WorldMark *marks;
    double angle;
    unsigned speed, x, y, reach;
    int stepX, stepY;
    Projectile *projectile;
    short spacing;
    unsigned char count, capacity;
};
DR_I386_SIZE_CHECK(CheckWave, sizeof(WorldMarkSet) == 56);

#include "graph_draw.h"

extern "C" {
extern WorldMarkSet *g_worldMarkSets;
extern short g_worldMarkSize;
extern unsigned char *g_worldMarkScratch;
extern const unsigned short *g_worldMarkMasks[];
extern int g_mapViewX, g_mapViewY;
int __fastcall WorldMark_IsVisible(WorldMarkSet *, WorldMark *, int);
void __cdecl Raster_DrawWorldMark(unsigned char *, const unsigned short *, unsigned char *, int, int, int, int);
}

extern "C" void __fastcall WorldDraw_54ea0() {
    for (WorldMarkSet *set = g_worldMarkSets; set; set = set->next) {
        for (int i = 0; i < set->count; ++i) {
            if (WorldMark_IsVisible(set, set->marks + i, 1)) {
                const WorldMark *mark = set->marks + i;
                short half = static_cast<short>(g_worldMarkSize / 2);
                int x = (mark->x >> 8) - half - g_mapViewX;
                int y = (mark->y >> 8) - half - g_mapViewY + 32;
                int size = g_worldMarkSize;
                unsigned kind = mark->kind;
                if (Graph_GetDrawBitmap() && x >= 0 && x + size < BattleSpanX() - 1 &&
                    y >= 32 && y + size < BattleSpan() + 31)
                    Raster_DrawWorldMark(Graph_GetDrawBitmap()->pixels, g_worldMarkMasks[kind],
                                         g_worldMarkScratch, x, y, size, Graph_GetDrawBitmap()->width);
            }
        }
    }
}

extern "C" {
void __fastcall AnimIterator_Clear(AnimIterator *);
void *__fastcall Game_Allocate(unsigned);
unsigned __fastcall Random_NextLevelSeeded(unsigned);
#pragma data_seg(".data")
WorldMarkSet *waveTail = 0;
#pragma data_seg()
int waveKinds[16] = { 3, 10, 15, 0, 8, 13, 6, 2, 11, 7, 4, 5, 14, 9, 1, 12 };
char waveNodeFile[] = "D:\\Dev\\Projects\\DarkReign\\Swave.c";
char waveFile[] = "D:\\Dev\\Projects\\DarkReign\\Swave.c";
char waveNodeMessage[] = "swavenode";
char waveMessage[] = "swave";
}

static inline void lowerBound(float &value, float bound) {
    value = value > bound ? value : bound;
}
static inline void upperBound(float &value, float bound) {
    value = value < bound ? value : bound;
}

static inline void initializeMark(WorldMarkSet *wave, WorldMark *mark, short offset, double angle) {
    mark->offset = offset;
    mark->x = (unsigned)(int)(cos(angle + 1.570796327) * (mark->offset * wave->spacing)) << 8;
    mark->y = (unsigned)(int)(sin(angle + 1.570796327) * (mark->offset * wave->spacing)) << 8;
    mark->x += wave->x + ((Random_NextLevelSeeded(7) - 3) << 8);
    mark->y += wave->y + ((Random_NextLevelSeeded(7) - 3) << 8);
    mark->kind = waveKinds[(mark->offset + (wave->capacity >> 1)) % 16];
}

extern "C" void __fastcall setupMode3(Projectile *p) {
    AnimIterator_Clear(&p->animation);
    WorldMarkSet *wave = (WorldMarkSet *)Game_Allocate(sizeof(WorldMarkSet));
    if (wave) {
        wave->next = 0;
        wave->previous = 0;
        wave->projectile = p;
        if (waveTail) {
            wave->previous = waveTail;
            waveTail->next = wave;
        } else {
            g_worldMarkSets = wave;
        }
        waveTail = wave;
        int x = (int)p->position.x, y = (int)p->position.y;
        int dx = (int)p->destination.x - x, dy = (int)p->destination.y - y;
        double angle;
        if (!dx) {
            if (dy < 0) angle = 4.712388981;
            else angle = 1.570796327;
        } else {
            angle = atan((double)dy / dx);
            if (dx < 0) angle += 3.141592654;
        }
        wave->angle = angle;
        x = (unsigned)x << 8;
        y = (unsigned)y << 8;
        wave->count = 1;
        wave->x = x;
        wave->y = y;
        lowerBound(p->weapon->reach, 5.0f);
        lowerBound(p->weapon->speed, 0.1f);
        upperBound(p->weapon->speed, 10.0f);
        lowerBound(p->weapon->nodes, 4.0f);
        upperBound(p->weapon->nodes, 32.0f);
        lowerBound(p->weapon->spacing, 4.0f);
        upperBound(p->weapon->spacing, 32.0f);
        wave->spacing = (short)(int)p->weapon->spacing;
        wave->reach = (int)p->weapon->reach << 8;
        wave->speed = (int)p->weapon->speed << 8;
        wave->capacity = (unsigned char)(int)p->weapon->nodes;
        wave->stepX = (int)(cos(angle) * wave->speed);
        wave->stepY = (int)(sin(angle) * wave->speed);
        wave->marks = (WorldMark *)Game_Allocate(wave->capacity * sizeof(WorldMark));
        if (wave->marks) {
            int side = 0, distance = 1;
            for (int i = 0; i < wave->capacity; ++i) {
                if (!i) initializeMark(wave, wave->marks + i, 0, angle);
                else {
                    initializeMark(wave, wave->marks + i, side ? distance : -distance, angle);
                    side ^= 1;
                    if (!side) ++distance;
                }
            }
        } else {
            g_errorFile = waveNodeFile;
            g_errorLine = 485;
            Game_Error(3, waveNodeMessage);
        }
    } else {
        g_errorFile = waveFile;
        g_errorLine = 490;
        Game_Error(3, waveMessage);
    }
}
