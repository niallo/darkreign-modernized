// Recovery of RVA 0x75470 (107 bytes) — Ovl_DrawTypeBitmap (queue symbol: provisional_sub_75470)
// Source: D:\Dev\Projects\DarkReign\Ovl.c (assert at line 262)
// Blits g_overlayTypes[type].bitmap transparently onto the current draw bitmap at (dstX, dstY).

#include "graph_blit.h"
#include "overlay_type.h"
#include "retail_strings.h"

extern "C" {
extern int g_overlayTypeCount;                      // RVA 0x1e8154 (_g_overlayTypeCount)
extern OverlayType g_overlayTypes[150];             // RVA 0x319260 (_g_overlayTypes)
extern const GraphClipRect *g_graphWorldClip;       // RVA 0x1f4440 (_g_graphWorldClip)

extern char g_ovlTypeRangeAssertCond[];             // RVA 0x1e81f0 (proposed binding): "type>=0 && type<nroverlaytypes"
extern char retail_source_path_001e8210[];          // RVA 0x1e8210: "D:\\Dev\\Projects\\DarkReign\\Ovl.c"

void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740
GraphBitmap *__fastcall Graph_GetDrawBitmap(void);                              // RVA 0x9cba0

void __fastcall Ovl_DrawTypeBitmap(int type, int dstX, int dstY, int unused)
{
    (void)unused;
    if (type < 0 || type >= g_overlayTypeCount) {
        DR_ASSERT_AT(262, retail_source_path_001e8210, g_ovlTypeRangeAssertCond,
                     "type>=0 && type<nroverlaytypes");
    }

    Graph_BlitTransparent(
        Graph_GetDrawBitmap(),
        g_graphWorldClip,
        0,
        dstX,
        dstY,
        &g_overlayTypes[type].bitmap,
        0,
        0,
        g_overlayTypes[type].bitmap.width,
        g_overlayTypes[type].bitmap.height);
}
}
