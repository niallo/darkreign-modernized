#include "genllist_types.h"
#include "graph_draw.h"

// Reconstruction of retail routine at RVA 0x8cd00..0x8cdd7 (215 bytes),
// @IgiDisp_DrawOverviewMarkerLayer@4, belonging to D:\Dev\Projects\DarkReign\Vortex.c
// (located between Vortex_Update at 0x8cb70 and Vortex_ApplyDamage at 0x8cde0).
//
// Draws a 4x4 overview-map marker for each active temporal-rift vortex in
// g_vortexList onto the target overview bitmap. Converts each vortex's world
// pixel center (pos + 127.5) into overview tile coordinates (* (1/24) - 2)
// and selects palette index 26 while life >= 370 or 22 once life < 370.

struct Vortex {
    void *owner;        // +0x00
    int posX;           // +0x04: world pixel X
    int posY;           // +0x08: world pixel Y
    int life;           // +0x0c: remaining ticks
    float spinRate;     // +0x10
    float maxScale;     // +0x14
    float angle;        // +0x18
    float scale;        // +0x1c
};

extern "C" {
// Bound callees (config/bindings.json / config/claims.json):
extern void __fastcall provisional_sub_6ac30(GenList *gll);       // RVA 0x6ac30
extern void *__fastcall GLL_GetCurrentReference(GenList *gll);   // RVA 0x6ab30
extern void __fastcall provisional_sub_6ae90(GenList *gll);          // RVA 0x6ae90
extern void __fastcall Graph_FillBitmapRect(
    GraphBitmap *bitmap,
    const GraphClipRect *clip,
    GraphDirtyGrid *dirty,
    int x,
    int y,
    int width,
    int height,
    int color);                                             // RVA 0x9d010

// Bound retail data (config/bindings.json):
extern GenList *g_vortexList;                               // RVA 0x318a50 (.data)
extern const float g_vortexHalfExtent;                      // RVA 0x1b2308 (.rdata, 127.5f = 0x42ff0000)

// Proposed read-only float bindings in .rdata:
extern const float g_vortexOverviewTileScale;               // RVA 0x1b233c (.rdata, 1.0f/24.0f = 0x3d2aaaab)
extern const float g_vortexOverviewMarkerOffset;            // RVA 0x1b2340 (.rdata, 2.0f = 0x40000000)

void __fastcall IgiDisp_DrawOverviewMarkerLayer(GraphBitmap *bitmap)
{
    GraphClipRect clip;

    clip.x = clip.y = 0;
    clip.width = bitmap->width;
    clip.height = bitmap->height;

    provisional_sub_6ac30(g_vortexList);
    while (!GLL_OffRight(g_vortexList)) {
        Vortex *vortex = (Vortex *)GLL_GetCurrentReference(g_vortexList);
        Graph_FillBitmapRect(
            bitmap,
            &clip,
            0,
            (int)(((float)vortex->posX + g_vortexHalfExtent) * g_vortexOverviewTileScale - g_vortexOverviewMarkerOffset),
            (int)(((float)vortex->posY + g_vortexHalfExtent) * g_vortexOverviewTileScale - g_vortexOverviewMarkerOffset),
            4,
            4,
            (vortex->life < 370) ? 22 : 26);
        provisional_sub_6ae90(g_vortexList);
    }
}
}
