#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE [0x54da0, 0x54e99) (249 bytes).
// @IgiDisp_DrawOverviewEffectLayer@4 (adjacent to Swave.c functions at 0x54ea0).
// Draws each active shockwave (WorldMarkSet in g_worldMarkSets) as a line segment
// on the overview/minimap bitmap, clipped to the bitmap bounds.

#include <math.h>
#include "graph_draw.h"

struct Projectile;
struct WorldMark;

struct WorldMarkSet {
    WorldMarkSet *next;
    WorldMarkSet *previous;
    WorldMark *marks;
    double angle;
    unsigned speed;
    unsigned x;
    unsigned y;
    unsigned reach;
    int stepX;
    int stepY;
    Projectile *projectile;
    short spacing;
    unsigned char count;
    unsigned char capacity;
};
DR_I386_SIZE_CHECK(CheckWorldMarkSetSize, sizeof(WorldMarkSet) == 56);

extern "C" {
extern WorldMarkSet *g_worldMarkSets; // RVA 0x1da008
extern const double g_swaveHalfPi;    // RVA 0x1b21c8 (1.570796327)
extern const double g_swavePi;        // RVA 0x1b21d0 (3.141592654)
extern const double g_swaveOneThird;  // RVA 0x1b2208 (1.0 / 3.0)
extern const double g_swaveOne;       // RVA 0x1b2210 (1.0)
void __fastcall Graph_DrawLine(
    GraphBitmap *bitmap,
    const GraphClipRect *clip,
    GraphDirtyGrid *dirty,
    int x1,
    int y1,
    int x2,
    int y2,
    int color); // RVA 0x9d750 (@Graph_DrawLine@32)
}

extern "C" void __fastcall IgiDisp_DrawOverviewEffectLayer(GraphBitmap *bitmap) {
    WorldMarkSet *wave;
    GraphClipRect clip;
    double angle;
    int centerX, centerY, x1, y1, x2, y2;

    clip.x = clip.y = 0;
    clip.width = bitmap->width;
    clip.height = bitmap->height;

    for (wave = g_worldMarkSets; wave; wave = wave->next) {
        angle = wave->angle + g_swaveHalfPi;
        centerX = (wave->x / 24) >> 8;
        centerY = (wave->y / 24) >> 8;
        x1 = (int)(cos(angle) * wave->count * g_swaveOneThird) + centerX;
        y1 = (int)(sin(angle) * wave->count * g_swaveOneThird) + centerY;
        angle -= g_swavePi;
        x2 = (int)(cos(angle) * wave->count * g_swaveOneThird + g_swaveOne) + centerX;
        y2 = (int)(sin(angle) * wave->count * g_swaveOneThird + g_swaveOne) + centerY;
        Graph_DrawLine(bitmap, &clip, 0, x1, y1, x2, y2, 24);
    }
}
