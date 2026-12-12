#include "graph_draw.h"

extern "C" void __fastcall Graph_DrawPixel(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *grid, int x, int y, int color);

extern "C" void __fastcall Graph_MarkDirtyRect(GraphDirtyGrid *grid, int x, int y, int width, int height, int state);
extern "C" void __fastcall Game_Assert(int line, const char *file, const char *condition);

extern "C" const char g_graphFillBitmapCondition[] = "bitmap";
extern "C" const char g_graphFillBitmapFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";

extern "C" void __fastcall Graph_FillBitmapRect(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *grid, int x, int y, int width, int height, int color);

extern "C" const char g_graphPixelCondition[] = "bitmap";
extern "C" const char g_graphPixelFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_graphPixelDataCondition[] = "bitmap->data";
extern "C" const char g_graphPixelDataFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";

extern "C" void __fastcall Graph_DrawPixel(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *grid, int x, int y, int color) {
    if (!bitmap)
        Game_Assert(619, g_graphPixelFile, g_graphPixelCondition);
    if (!bitmap->pixels)
        Game_Assert(620, g_graphPixelDataFile, g_graphPixelDataCondition);
    if (clip && (x < clip->x || y < clip->y ||
        x >= clip->x + clip->width || y >= clip->y + clip->height))
        return;
    if (x < 0 || x >= bitmap->width || y < 0 || y >= bitmap->height)
        return;
    bitmap->pixels[y * bitmap->width + x] = color;
    if (grid)
        Graph_MarkDirtyRect(grid, x, y, 1, 1, 2);
}

extern "C" void __fastcall Graph_DrawCircleOutline(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *grid, int centerX, int centerY, int radius, int color) {
    int x = 0;
    int y = radius;
    int error = 3 - 2 * radius;
    while (x <= y) {
        Graph_DrawPixel(bitmap, clip, grid, centerX + x, centerY + y, color);
        Graph_DrawPixel(bitmap, clip, grid, centerX + x, centerY - y, color);
        Graph_DrawPixel(bitmap, clip, grid, centerX - x, centerY + y, color);
        Graph_DrawPixel(bitmap, clip, grid, centerX - x, centerY - y, color);
        Graph_DrawPixel(bitmap, clip, grid, centerX + y, centerY + x, color);
        Graph_DrawPixel(bitmap, clip, grid, centerX + y, centerY - x, color);
        Graph_DrawPixel(bitmap, clip, grid, centerX - y, centerY + x, color);
        Graph_DrawPixel(bitmap, clip, grid, centerX - y, centerY - x, color);
        if (error < 0) {
            error += 4 * x + 6;
        } else {
            error += 4 * (x - y) + 10;
            --y;
        }
        ++x;
    }
}

extern "C" void __fastcall Graph_FillBitmap(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *grid, int color) {
    GraphBitmap *dest = bitmap;
    if (!dest)
        Game_Assert(238, g_graphFillBitmapFile, g_graphFillBitmapCondition);
    Graph_FillBitmapRect(dest, clip, grid, 0, 0, dest->width, dest->height, color);
}

extern "C" const char g_graphFillRectCondition[] = "bitmap";
extern "C" const char g_graphFillRectFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_graphFillRectPixelsCondition[] = "bitmap->data";
extern "C" const char g_graphFillRectPixelsFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_graphFillRectWidthCondition[] = "x_size > 0";
extern "C" const char g_graphFillRectWidthFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_graphFillRectHeightCondition[] = "y_size > 0";
extern "C" const char g_graphFillRectHeightFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";

extern "C" void __cdecl Raster_Fill(unsigned char *pixels, int rowSkip, int width, int height, int color);

extern "C" void __fastcall Graph_FillBitmapRect(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *grid, int x, int y, int width, int height, int color) {
    if (!bitmap)
        Game_Assert(251, g_graphFillRectFile, g_graphFillRectCondition);
    if (!bitmap->pixels)
        Game_Assert(252, g_graphFillRectPixelsFile, g_graphFillRectPixelsCondition);
    if (width <= 0)
        Game_Assert(253, g_graphFillRectWidthFile, g_graphFillRectWidthCondition);
    if (height <= 0)
        Game_Assert(254, g_graphFillRectHeightFile, g_graphFillRectHeightCondition);

    struct {
        int left;
        int top;
    } clipped;
    int right, bottom;
    if (clip) {
        if (x < 0)
            clipped.left = clip->x > 0 ? clip->x : 0;
        else
            clipped.left = clip->x > x ? clip->x : x;
        if (y < 0)
            clipped.top = clip->y > 0 ? clip->y : 0;
        else
            clipped.top = clip->y > y ? clip->y : y;
        if (x + width <= bitmap->width)
            right = clip->x + clip->width < x + width ? clip->x + clip->width : x + width;
        else
            right = clip->x + clip->width < bitmap->width ? clip->x + clip->width : bitmap->width;
        if (y + height <= bitmap->height)
            bottom = clip->y + clip->height < y + height ? clip->y + clip->height : y + height;
        else
            bottom = clip->y + clip->height < bitmap->height ? clip->y + clip->height : bitmap->height;
    } else {
        clipped.left = x > 0 ? x : 0;
        clipped.top = y > 0 ? y : 0;
        right = x + width < bitmap->width ? x + width : bitmap->width;
        bottom = y + height < bitmap->height ? y + height : bitmap->height;
    }

    if (clipped.left < bitmap->width && clipped.top < bitmap->height &&
        right >= 0 && bottom >= 0 && right > clipped.left && bottom > clipped.top) {
        width = right - clipped.left;
        height = bottom - clipped.top;
        Raster_Fill(bitmap->pixels + clipped.top * bitmap->width + clipped.left,
                    bitmap->width - width, width, height, color);
        if (grid)
            Graph_MarkDirtyRect(grid, clipped.left, clipped.top, width, height, 2);
    }
}

extern "C" void __fastcall Graph_ClassifyClipPoint(int left, int top, int right, int bottom,
    int x, int y, int *horizontal, int *vertical) {
    if (x < left)
        *horizontal = -1;
    else if (x >= right)
        *horizontal = 1;
    else
        *horizontal = 0;
    if (y < top)
        *vertical = -1;
    else if (y >= bottom)
        *vertical = 1;
    else
        *vertical = 0;
}

extern "C" void __fastcall Graph_BlitOpaqueRemapped(GraphBitmap *dest, const GraphClipRect *clip,
    GraphDirtyGrid *grid, int dstX, int dstY, const GraphBitmap *src, int srcX, int srcY,
    int width, int height, const unsigned char *remap);
extern "C" const char g_graphRemapWidthCondition[] = "x_size >= 0";
extern "C" const char g_graphRemapWidthFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_graphRemapHeightCondition[] = "y_size >= 0";
extern "C" const char g_graphRemapHeightFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";

extern "C" void __fastcall Graph_RemapBitmapRect(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *grid, int x, int y, int width, int height, const unsigned char *remap) {
    if (width < 0)
        Game_Assert(1018, g_graphRemapWidthFile, g_graphRemapWidthCondition);
    if (height < 0)
        Game_Assert(1019, g_graphRemapHeightFile, g_graphRemapHeightCondition);

    if (x < 0) {
        width += x;
        x = 0;
    }
    if (width <= 0)
        return;
    if (y < 0) {
        height += y;
        y = 0;
    }
    if (height <= 0)
        return;
    if (x + width > bitmap->width) {
        width = bitmap->width - x;
        if (width <= 0)
            return;
    }
    if (y + height > bitmap->height) {
        height = bitmap->height - y;
        if (height <= 0)
            return;
    }

    Graph_BlitOpaqueRemapped(bitmap, clip, grid, x, y, bitmap, x, y, width, height, remap);
}

// Independent reconstruction from GOG 2.1.0.46 RVA 0x9ef80. Diagnostic identities remain provisional.
extern "C" const char g_opaqueWidthSignFile[];
extern "C" const char g_opaqueWidthSignCondition[];
extern "C" const char g_opaqueBitmapFile[];
extern "C" const char g_opaqueBitmapCondition[];
extern "C" const char g_opaqueBitmapDataFile[];
extern "C" const char g_opaqueBitmapDataCondition[];
extern "C" const char g_opaqueSourceFile[];
extern "C" const char g_opaqueSourceCondition[];
extern "C" const char g_opaqueSourceDataFile[];
extern "C" const char g_opaqueSourceDataCondition[];
extern "C" const char g_opaqueSrcXFile[];
extern "C" const char g_opaqueSrcXCondition[];
extern "C" const char g_opaqueSrcYFile[];
extern "C" const char g_opaqueSrcYCondition[];
extern "C" const char g_opaqueSrcRightFile[];
extern "C" const char g_opaqueSrcRightCondition[];
extern "C" const char g_opaqueSrcBottomFile[];
extern "C" const char g_opaqueSrcBottomCondition[];
extern "C" const char g_opaqueDirectionFile[];
extern "C" const char g_opaqueDirectionCondition[];
extern "C" void __cdecl Raster_CopyRemapped(const unsigned char *, unsigned char *, int, int, int, int, const unsigned char *);
extern "C" void __fastcall Graph_BlitOpaqueRemapped(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *grid, int x, int y, const GraphBitmap *source, int srcX, int srcY, int width, int height, const unsigned char *remap) {
    int xDir = 1;
    int yDir = 1;
    if (width < 0)
        Game_Assert(1626, g_opaqueWidthSignFile, g_opaqueWidthSignCondition);
    if (width < 0) { width = -width; xDir = -1; }
    if (height < 0) { height = -height; yDir = -1; }
    if (!bitmap)
        Game_Assert(1637, g_opaqueBitmapFile, g_opaqueBitmapCondition);
    if (!bitmap->pixels)
        Game_Assert(1638, g_opaqueBitmapDataFile, g_opaqueBitmapDataCondition);
    if (!source)
        Game_Assert(1639, g_opaqueSourceFile, g_opaqueSourceCondition);
    if (!source->pixels)
        Game_Assert(1640, g_opaqueSourceDataFile, g_opaqueSourceDataCondition);
    if (srcX < 0)
        Game_Assert(1643, g_opaqueSrcXFile, g_opaqueSrcXCondition);
    if (srcY < 0)
        Game_Assert(1644, g_opaqueSrcYFile, g_opaqueSrcYCondition);
    if (srcX + width > source->width)
        Game_Assert(1645, g_opaqueSrcRightFile, g_opaqueSrcRightCondition);
    if (srcY + height > source->height)
        Game_Assert(1646, g_opaqueSrcBottomFile, g_opaqueSrcBottomCondition);
    int left;
    struct { int top, right, bottom; } bounds;
    if (clip) {
        left = clip->x > 0 ? clip->x : 0;
        bounds.top = clip->y > 0 ? clip->y : 0;
        bounds.right = clip->x + clip->width < bitmap->width ? clip->x + clip->width : bitmap->width;
        bounds.bottom = clip->y + clip->height < bitmap->height ? clip->y + clip->height : bitmap->height;
    } else {
        left = 0;
        bounds.top = 0;
        bounds.right = bitmap->width;
        bounds.bottom = bitmap->height;
    }

    if (left > x) {
        int delta = left - x;
        x = left;
        srcX += delta;
        width -= delta;
        if (width <= 0)
            return;
    }
    if (x + width > bounds.right) {
        width = bounds.right - x;
        if (width <= 0)
            return;
    }
    if (bounds.top > y) {
        int delta = bounds.top - y;
        y = bounds.top;
        if (yDir == 1)
            srcY += delta;
        height -= delta;
        if (height <= 0)
            return;
    }
    if (y + height > bounds.bottom) {
        if (yDir == -1)
            srcY += height - bounds.bottom + y;
        height = bounds.bottom - y;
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
        Raster_CopyRemapped(src, dest, srcSkip, destSkip, width, height, remap);
    } else {
        Game_Assert(1716, g_opaqueDirectionFile, g_opaqueDirectionCondition);
    }
    if (grid)
        Graph_MarkDirtyRect(grid, x, y, width, height, 2);
}
