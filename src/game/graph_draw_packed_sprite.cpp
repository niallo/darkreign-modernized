extern "C" unsigned char g_paletteRgb555[0x8000];
#include "dr_types.h"
#include "graph_draw.h"
#include "retail_strings.h"

extern "C" const char g_graphPackedBitmapCondition[];
extern "C" const char g_graphPackedBitmapFile[];
extern "C" const char g_graphPackedPixelsCondition[];
extern "C" const char g_graphPackedPixelsFile[];
extern "C" const char g_graphPackedDataCondition[];
extern "C" const char g_graphPackedDataFile[];
extern "C" const char g_graphPackedRemapCondition[];
extern "C" const char g_graphPackedRemapFile[];
extern "C" const char g_graphPackedWidthCondition[];
extern "C" const char g_graphPackedWidthFile[];
extern "C" const char g_graphPackedHeightCondition[];
extern "C" const char g_graphPackedHeightFile[];

extern "C" unsigned char g_paletteBlend1[];
extern "C" unsigned char g_paletteBlend2[];

extern "C" void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern "C" void __fastcall Graph_MarkDirtyRect(GraphDirtyGrid *grid, int x, int y, int width, int height, int state);

extern "C" void __cdecl Raster_DrawPacked(unsigned char *dest, int destPitch, const void *rlepixmap,
    int origWidth, int srcX, int srcY, int width, int height, const unsigned char *remap);
extern "C" void __cdecl Raster_DrawPacked1(unsigned char *dest, int destPitch, const void *rlepixmap,
    int origWidth, int srcX, int srcY, int width, int height, const unsigned char *remap);
extern "C" void __cdecl Raster_DrawPacked2(unsigned char *dest, int destPitch, const void *rlepixmap,
    int origWidth, int srcX, int srcY, int width, int height, const unsigned char *remap);
extern "C" void __cdecl Raster_BlendPacked(unsigned char *dest, int destPitch, const void *rlepixmap,
    int origWidth, int srcX, int srcY, int width, int height, const unsigned char *remap,
    const unsigned char *blendTable);
extern "C" void __cdecl Raster_BlendPackedAlternate(unsigned char *dest, int destPitch, const void *rlepixmap,
    int origWidth, int srcX, int srcY, int width, int height, const unsigned char *remap,
    const unsigned char *blendTable);
extern "C" void __cdecl Raster_DrawPackedTinted(unsigned char *dest, int destPitch, const void *rlepixmap,
    int origWidth, int srcX, int srcY, int width, int height, const unsigned char *remap,
    unsigned int tintColor, int origY);
extern "C" void __cdecl Raster_DrawPackedFormat1(unsigned char *dest, int destPitch, const void *rlepixmap,
    int origWidth, int srcX, int srcY, int width, int height, const unsigned char *remap);
extern "C" void __cdecl Raster_DrawPackedFormat2(unsigned char *dest, int destPitch, const void *rlepixmap,
    int origWidth, int srcX, int srcY, int width, int height, const unsigned char *remap);

// Retail RVA 0x9fbe0 (914 bytes), D:\Dev\Projects\DarkReign\Graph.c lines 2107-2114
extern "C" void __fastcall Graph_DrawPackedSprite(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *grid, int x, int y, const void *rlepixmap, int width, int height,
    const unsigned char *remap, int format, int drawMode) {
    int origWidth = width;
    int origY = y;

    if (drawMode == 7)
        return;

    if (!bitmap)
        DR_ASSERT_AT(2107, g_graphPackedBitmapFile, g_graphPackedBitmapCondition, "bitmap");
    if (!bitmap->pixels)
        DR_ASSERT_AT(2108, g_graphPackedPixelsFile, g_graphPackedPixelsCondition, "bitmap->data");
    if (!rlepixmap)
        DR_ASSERT_AT(2109, g_graphPackedDataFile, g_graphPackedDataCondition, "rlepixmap");
    if (!((((dr_iptr)remap & 0x000000ff) == 0) && (dr_iptr)remap))
        DR_ASSERT_AT(2110, g_graphPackedRemapFile, g_graphPackedRemapCondition,
            "(((int) remap & 0x000000ff) == 0) && (int) remap");
    if (width <= 0)
        DR_ASSERT_AT(2113, g_graphPackedWidthFile, g_graphPackedWidthCondition, "x_size > 0");
    if (height <= 0)
        DR_ASSERT_AT(2114, g_graphPackedHeightFile, g_graphPackedHeightCondition, "y_size > 0");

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

    int srcX;
    if (x < left) {
        srcX = left - x;
        x = left;
        width -= srcX;
        if (width <= 0)
            return;
    } else {
        srcX = 0;
    }
    if (x + width > right) {
        width = right - x;
        if (width <= 0)
            return;
    }

    int srcY;
    if (y < top) {
        srcY = top - y;
        y = top;
        height -= srcY;
        if (height <= 0)
            return;
    } else {
        srcY = 0;
    }
    if (y + height > bottom) {
        height = bottom - y;
        if (height <= 0)
            return;
    }

    unsigned char *dest = bitmap->pixels + y * bitmap->width + x;

    if (format == 0) {
        switch (drawMode) {
        case 0:
            Raster_DrawPacked(dest, bitmap->width, rlepixmap, origWidth, srcX, srcY, width, height, remap);
            break;
        case 1:
            Raster_DrawPacked1(dest, bitmap->width, rlepixmap, origWidth, srcX, srcY, width, height, remap);
            break;
        case 2:
            Raster_DrawPacked2(dest, bitmap->width, rlepixmap, origWidth, srcX, srcY, width, height, remap);
            break;
        case 3:
            Raster_BlendPacked(dest, bitmap->width, rlepixmap, origWidth, srcX, srcY, width, height, remap,
                g_paletteBlend1);
            break;
        case 4:
            Raster_BlendPackedAlternate(dest, bitmap->width, rlepixmap, origWidth, srcX, srcY, width, height, remap,
                g_paletteBlend1);
            break;
        case 5:
            Raster_BlendPacked(dest, bitmap->width, rlepixmap, origWidth, srcX, srcY, width, height, remap,
                g_paletteBlend2);
            break;
        case 6:
            Raster_BlendPackedAlternate(dest, bitmap->width, rlepixmap, origWidth, srcX, srcY, width, height, remap,
                g_paletteBlend2);
            break;
        case 7:
            break;
        case 8:
            Raster_DrawPackedTinted(dest, bitmap->width, rlepixmap, origWidth, srcX, srcY, width, height, remap,
                g_paletteRgb555[0x3def], origY);
            break;
        }
    } else if (format == 1) {
        if (drawMode == 2)
            Raster_DrawPackedFormat1(dest, bitmap->width, rlepixmap, origWidth, srcX, srcY, width, height, remap);
    } else if (format == 2) {
        if (drawMode == 9)
            Raster_DrawPackedFormat2(dest, bitmap->width, rlepixmap, origWidth, srcX, srcY, width, height, remap);
    }

    if (grid)
        Graph_MarkDirtyRect(grid, x, y, width, height, 2);
}
