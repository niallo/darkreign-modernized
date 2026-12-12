#include "graph_draw.h"
#include "retail_strings.h"

/*
 * Graph_DrawFogBuffer (provisional_sub_9ffa0)
 * Retail span: 0x9ffa0..0xa0131 (401 bytes) in GOG 2.1.0.46 DKREIGN.EXE.
 * Source unit: D:\Dev\Projects\DarkReign\Graph.c (asserts at lines 2379..2385).
 *
 * Clips a fog-of-war RLE buffer region against `clip` (or `bitmap` bounds)
 * and invokes the assembly RLE fog rasterizer at RVA 0xd700f
 * (`raster_visibility.s`), preserving checkerboard dither parity via
 * `origX + skipY`.
 */

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __cdecl Raster_DrawFogBuffer(unsigned char *dest, const unsigned char *fogbuffer,
    int skipX, int width, int height, int destSkip, int fogStride, int ditherPhase);

extern const char retail_source_path_001f58d4[];
extern const char retail_source_path_001f5908[];
extern const char retail_source_path_001f5938[];
extern const char retail_source_path_001f5968[];
extern const char retail_source_path_001f5998[];

extern const char g_graphFogBitmapCondition[];
extern const char g_graphFogBitmapDataCondition[];
extern const char g_graphFogBufferCondition[];
extern const char g_graphFogWidthCondition[];
extern const char g_graphFogHeightCondition[];

void __fastcall Graph_DrawFogBuffer(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *grid, int x, int y, int x_size, int y_size,
    const unsigned char *fogbuffer)
{
    int fogStride = x_size;
    int ditherBase = x;

    if (!bitmap)
        DR_ASSERT_AT(2379, retail_source_path_001f58d4, g_graphFogBitmapCondition, "bitmap");
    if (!bitmap->pixels)
        DR_ASSERT_AT(2380, retail_source_path_001f5908, g_graphFogBitmapDataCondition, "bitmap->data");
    if (!fogbuffer)
        DR_ASSERT_AT(2381, retail_source_path_001f5938, g_graphFogBufferCondition, "fogbuffer");
    if (x_size <= 0)
        DR_ASSERT_AT(2384, retail_source_path_001f5968, g_graphFogWidthCondition, "x_size > 0");
    if (y_size <= 0)
        DR_ASSERT_AT(2385, retail_source_path_001f5998, g_graphFogHeightCondition, "y_size > 0");

    int left, top, right, bottom;
    if (clip) {
        left = clip->x > 0 ? clip->x : 0;
        top = clip->y > 0 ? clip->y : 0;
        right = clip->x + clip->width < bitmap->width ? clip->x + clip->width : bitmap->width;
        bottom = clip->y + clip->height < bitmap->height ? clip->y + clip->height : bitmap->height;
    } else {
        left = 0;
        top = 0;
        right = bitmap->width;
        bottom = bitmap->height;
    }

    int skipX;
    if (x < left) {
        skipX = left - x;
        x_size -= skipX;
        x = left;
        if (x_size <= 0)
            return;
    } else {
        skipX = 0;
    }
    if (x + x_size > right) {
        x_size = right - x;
        if (x_size <= 0)
            return;
    }

    int skipY;
    if (y < top) {
        skipY = top - y;
        y = top;
        y_size -= skipY;
        if (y_size <= 0)
            return;
    } else {
        skipY = 0;
    }
    if (y + y_size > bottom) {
        y_size = bottom - y;
        if (y_size <= 0)
            return;
    }

    unsigned char *dest = bitmap->pixels + y * bitmap->width + x;
    int destSkip = bitmap->width - x_size;
    const unsigned char *src = fogbuffer + fogStride * skipY;
    Raster_DrawFogBuffer(dest, src, skipX, x_size, y_size, destSkip, fogStride, ditherBase + skipY);
}
}
