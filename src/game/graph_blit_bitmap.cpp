#include "graph_blit.h"

// Independent reconstruction of GOG 2.1.0.46 decoded RVA 0x9ec90.
// Signed arithmetic and address calculation are verified only under vc42-squad.
extern "C" void __fastcall Game_Assert(int, const char *, const char *);
extern "C" void __fastcall Graph_MarkDirtyRect(GraphDirtyGrid *, int, int, int, int, int);
extern "C" void __cdecl Raster_Copy(const unsigned char *, unsigned char *, int, int, int, int);
extern "C" const char g_graphBlitWidthFile[];
extern "C" const char g_graphBlitWidthCondition[];
extern "C" const char g_graphBlitDestinationFile[];
extern "C" const char g_graphBlitDestinationCondition[];
extern "C" const char g_graphBlitDestinationPixelsFile[];
extern "C" const char g_graphBlitDestinationPixelsCondition[];
extern "C" const char g_graphBlitSourceFile[];
extern "C" const char g_graphBlitSourceCondition[];
extern "C" const char g_graphBlitSourcePixelsFile[];
extern "C" const char g_graphBlitSourcePixelsCondition[];
extern "C" const char g_graphBlitSourceXFile[];
extern "C" const char g_graphBlitSourceXCondition[];
extern "C" const char g_graphBlitSourceYFile[];
extern "C" const char g_graphBlitSourceYCondition[];
extern "C" const char g_graphBlitSourceWidthFile[];
extern "C" const char g_graphBlitSourceWidthCondition[];
extern "C" const char g_graphBlitSourceHeightFile[];
extern "C" const char g_graphBlitSourceHeightCondition[];
extern "C" const char g_graphBlitHorizontalMirrorFile[];
extern "C" const char g_graphBlitHorizontalMirrorCondition[];

extern "C" void __fastcall Graph_BlitBitmap(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *grid, int x, int y, const GraphBitmap *source, int srcX, int srcY, int width, int height) {
    int xDir = 1;
    int yDir = 1;
    if (width < 0)
        Game_Assert(1503, g_graphBlitWidthFile, g_graphBlitWidthCondition);
    if (width < 0) { width = -width; xDir = -1; }
    if (height < 0) { height = -height; yDir = -1; }
    if (!bitmap)
        Game_Assert(1514, g_graphBlitDestinationFile, g_graphBlitDestinationCondition);
    if (!bitmap->pixels)
        Game_Assert(1515, g_graphBlitDestinationPixelsFile, g_graphBlitDestinationPixelsCondition);
    if (!source)
        Game_Assert(1516, g_graphBlitSourceFile, g_graphBlitSourceCondition);
    if (!source->pixels)
        Game_Assert(1517, g_graphBlitSourcePixelsFile, g_graphBlitSourcePixelsCondition);
    if (srcX < 0)
        Game_Assert(1520, g_graphBlitSourceXFile, g_graphBlitSourceXCondition);
    if (srcY < 0)
        Game_Assert(1521, g_graphBlitSourceYFile, g_graphBlitSourceYCondition);
    if (srcX + width > source->width)
        Game_Assert(1522, g_graphBlitSourceWidthFile, g_graphBlitSourceWidthCondition);
    if (srcY + height > source->height)
        Game_Assert(1523, g_graphBlitSourceHeightFile, g_graphBlitSourceHeightCondition);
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
        Raster_Copy(src, dest, srcSkip, destSkip, width, height);
    } else {
        Game_Assert(1593, g_graphBlitHorizontalMirrorFile, g_graphBlitHorizontalMirrorCondition);
    }
    if (grid)
        Graph_MarkDirtyRect(grid, x, y, width, height, 2);
}
