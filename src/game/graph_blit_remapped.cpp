#include "dr_types.h"
#include "graph_blit.h"

extern "C" const char g_remapBitmapCondition[] = "bitmap";
extern "C" const char g_remapBitmapFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_remapBitmapDataCondition[] = "bitmap->data";
extern "C" const char g_remapBitmapDataFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_remapSourceCondition[] = "source";
extern "C" const char g_remapSourceFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_remapSourceDataCondition[] = "source->data";
extern "C" const char g_remapSourceDataFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_remapPaletteCondition[] = "(((int) remap & 0x000000ff) == 0) && (int) remap";
extern "C" const char g_remapPaletteFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_remapWidthCondition[] = "x_size > 0";
extern "C" const char g_remapWidthFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_remapHeightCondition[] = "y_size > 0";
extern "C" const char g_remapHeightFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_remapSrcXCondition[] = "src_x >= 0";
extern "C" const char g_remapSrcXFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_remapSrcYCondition[] = "src_y >= 0";
extern "C" const char g_remapSrcYFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_remapRightCondition[] = "src_x + x_size <= source->x_size";
extern "C" const char g_remapRightFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_remapBottomCondition[] = "src_y + y_size <= source->y_size";
extern "C" const char g_remapBottomFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";

extern "C" void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern "C" void __fastcall Graph_MarkDirtyRect(GraphDirtyGrid *grid, int x, int y, int width, int height, int state);
extern "C" void __cdecl Raster_CopyTransparentRemapped(unsigned char *dest, const unsigned char *source,
    int width, int height, int destSkip, int sourceSkip, const unsigned char *remap);

extern "C" void __fastcall Graph_BlitRemapped(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *grid, int x, int y, const GraphBitmap *source, int srcX, int srcY, int width, int height,
    const unsigned char *remap) {
    if (!bitmap)
        Game_Assert(1992, g_remapBitmapFile, g_remapBitmapCondition);
    if (!bitmap->pixels)
        Game_Assert(1993, g_remapBitmapDataFile, g_remapBitmapDataCondition);
    if (!source)
        Game_Assert(1994, g_remapSourceFile, g_remapSourceCondition);
    if (!source->pixels)
        Game_Assert(1995, g_remapSourceDataFile, g_remapSourceDataCondition);
    if (!((((dr_iptr)remap & 0x000000ff) == 0) && (dr_iptr)remap))
        Game_Assert(1996, g_remapPaletteFile, g_remapPaletteCondition);
    if (width <= 0)
        Game_Assert(1999, g_remapWidthFile, g_remapWidthCondition);
    if (height <= 0)
        Game_Assert(2000, g_remapHeightFile, g_remapHeightCondition);
    if (srcX < 0)
        Game_Assert(2003, g_remapSrcXFile, g_remapSrcXCondition);
    if (srcY < 0)
        Game_Assert(2004, g_remapSrcYFile, g_remapSrcYCondition);
    if (srcX + width > source->width)
        Game_Assert(2005, g_remapRightFile, g_remapRightCondition);
    if (srcY + height > source->height)
        Game_Assert(2006, g_remapBottomFile, g_remapBottomCondition);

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

    if (left > x) {
        int delta = left - x;
        x = left;
        srcX += delta;
        width -= delta;
        if (width <= 0)
            return;
    }
    if (x + width > right) {
        width = right - x;
        if (width <= 0)
            return;
    }
    if (top > y) {
        int delta = top - y;
        y = top;
        srcY += delta;
        height -= delta;
        if (height <= 0)
            return;
    }
    if (y + height > bottom) {
        height = bottom - y;
        if (height <= 0)
            return;
    }

    unsigned char *dest = bitmap->pixels + y * bitmap->width + x;
    int destSkip = bitmap->width - width;
    const unsigned char *src = source->pixels + srcY * source->width + srcX;
    int srcSkip = source->width - width;
    Raster_CopyTransparentRemapped(dest, src, width, height, destSkip, srcSkip, remap);

    if (grid)
        Graph_MarkDirtyRect(grid, x, y, width, height, 2);
}
