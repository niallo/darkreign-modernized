#include "graph_draw.h"

extern "C" const char g_blitTransparentBitmapCondition[] = "bitmap";
extern "C" const char g_blitTransparentBitmapFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_blitTransparentBitmapDataCondition[] = "bitmap->data";
extern "C" const char g_blitTransparentBitmapDataFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_blitTransparentSourceCondition[] = "source";
extern "C" const char g_blitTransparentSourceFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_blitTransparentSourceDataCondition[] = "source->data";
extern "C" const char g_blitTransparentSourceDataFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_blitTransparentWidthCondition[] = "x_size > 0";
extern "C" const char g_blitTransparentWidthFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_blitTransparentHeightCondition[] = "y_size > 0";
extern "C" const char g_blitTransparentHeightFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_blitTransparentWidthSignCondition[] = "x_size >= 0";
extern "C" const char g_blitTransparentWidthSignFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_blitTransparentSrcXCondition[] = "src_x >= 0";
extern "C" const char g_blitTransparentSrcXFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_blitTransparentSrcYCondition[] = "src_y >= 0";
extern "C" const char g_blitTransparentSrcYFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_blitTransparentSrcRightCondition[] = "src_x + x_size <= source->x_size";
extern "C" const char g_blitTransparentSrcRightFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_blitTransparentSrcBottomCondition[] = "src_y + y_size <= source->y_size";
extern "C" const char g_blitTransparentSrcBottomFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_blitTransparentDirectionCondition[] = "0 == 1";
extern "C" const char g_blitTransparentDirectionFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";

extern "C" void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern "C" void __fastcall Graph_MarkDirtyRect(GraphDirtyGrid *grid, int x, int y, int width, int height, int state);
extern "C" void __cdecl Raster_CopyTransparent(const unsigned char *source, unsigned char *dest,
    int sourceSkip, int destSkip, int width, int height);

extern "C" void __fastcall Graph_BlitTransparent(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *grid, int x, int y, const GraphBitmap *source, int srcX, int srcY, int width, int height) {
    int xDir = 1;
    int yDir = 1;
    if (!bitmap)
        Game_Assert(1871, g_blitTransparentBitmapFile, g_blitTransparentBitmapCondition);
    if (!bitmap->pixels)
        Game_Assert(1872, g_blitTransparentBitmapDataFile, g_blitTransparentBitmapDataCondition);
    if (!source)
        Game_Assert(1873, g_blitTransparentSourceFile, g_blitTransparentSourceCondition);
    if (!source->pixels)
        Game_Assert(1874, g_blitTransparentSourceDataFile, g_blitTransparentSourceDataCondition);
    if (width <= 0)
        Game_Assert(1877, g_blitTransparentWidthFile, g_blitTransparentWidthCondition);
    if (height <= 0)
        Game_Assert(1878, g_blitTransparentHeightFile, g_blitTransparentHeightCondition);
    if (width < 0)
        Game_Assert(1881, g_blitTransparentWidthSignFile, g_blitTransparentWidthSignCondition);
    if (width < 0) {
        width = -width;
        xDir = -1;
    }
    if (height < 0) {
        height = -height;
        yDir = -1;
    }
    if (srcX < 0)
        Game_Assert(1893, g_blitTransparentSrcXFile, g_blitTransparentSrcXCondition);
    if (srcY < 0)
        Game_Assert(1894, g_blitTransparentSrcYFile, g_blitTransparentSrcYCondition);
    if (srcX + width > source->width)
        Game_Assert(1895, g_blitTransparentSrcRightFile, g_blitTransparentSrcRightCondition);
    if (srcY + height > source->height)
        Game_Assert(1896, g_blitTransparentSrcBottomFile, g_blitTransparentSrcBottomCondition);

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
        if (yDir == 1)
            srcY += delta;
        height -= delta;
        if (height <= 0)
            return;
    }
    if (y + height > bottom) {
        if (yDir == -1)
            srcY += height - bottom + y;
        height = bottom - y;
        if (height <= 0)
            return;
    }

    if (xDir == 1) {
        int pitch = bitmap->width;
        unsigned char *dest = bitmap->pixels + y * pitch + x;
        int destSkip = pitch - width;
        const unsigned char *src;
        int srcSkip;
        if (yDir == 1) {
            src = source->pixels + srcY * source->width + srcX;
            srcSkip = source->width - width;
        } else {
            src = source->pixels + (srcY + height - 1) * source->width + srcX;
            srcSkip = -(source->width + width);
        }
        Raster_CopyTransparent(src, dest, srcSkip, destSkip, width, height);
    } else {
        Game_Assert(1966, g_blitTransparentDirectionFile, g_blitTransparentDirectionCondition);
    }
    if (grid)
        Graph_MarkDirtyRect(grid, x, y, width, height, 2);
}
