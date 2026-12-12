#include "graph_draw.h"
#include <stdlib.h>

extern "C" {
extern const char g_lineBitmap[];
extern const char g_lineBitmapFile[];
extern const char g_lineData[];
extern const char g_lineDataFile[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall Graph_ClipEndpoints(int *x1, int *y1, int *x2, int *y2,
                                   int left, int top, int right, int bottom);
void __fastcall Graph_MarkDirtyRect(GraphDirtyGrid *grid, int x, int y,
                                    int width, int height, int state);
void __fastcall Graph_DrawPixel(GraphBitmap *bitmap, const GraphClipRect *clip,
                                GraphDirtyGrid *grid, int x, int y, int color);
void __cdecl Raster_Vertical(unsigned char *pixels, int pitch, int count, int color);
void __cdecl Raster_Horizontal(unsigned char *pixels, int count, int color);
void __fastcall Graph_LineXMajor(GraphBitmap *bitmap, const GraphClipRect *clip,
                                 GraphDirtyGrid *grid, int x1, int y1, int x2, int y2, int color);
void __fastcall Graph_LineYMajor(GraphBitmap *bitmap, const GraphClipRect *clip,
                                 GraphDirtyGrid *grid, int x1, int y1, int x2, int y2, int color);
}

extern "C" void __fastcall Graph_DrawLine(GraphBitmap *bitmap, const GraphClipRect *clip,
                                          GraphDirtyGrid *grid, int x1, int y1,
                                          int x2, int y2, int color) {
    if (!bitmap)
        Game_Assert(569, g_lineBitmapFile, g_lineBitmap);
    if (!bitmap->pixels)
        Game_Assert(570, g_lineDataFile, g_lineData);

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

    if (!Graph_ClipEndpoints(&x1, &y1, &x2, &y2, left, top, right, bottom))
        return;

    int dx = abs(x1 - x2);
    int dy = abs(y1 - y2);

    if (grid)
        Graph_MarkDirtyRect(grid, x2 < x1 ? x2 : x1, y2 < y1 ? y2 : y1, dx + 1, dy + 1, 2);

    if (x2 == x1) {
        if (y2 == y1) {
            Graph_DrawPixel(bitmap, clip, grid, x1, y1, color);
        } else {
            int yStart = y1;
            int yEnd = y2;
            if (yStart > yEnd) {
                int tmp = yEnd;
                yEnd = yStart;
                yStart = tmp;
            }
            Raster_Vertical(bitmap->pixels + yStart * bitmap->width + x1,
                            bitmap->width, yEnd - yStart + 1, color);
        }
    } else if (y2 == y1) {
        int xStart = x1;
        int xEnd = x2;
        if (xStart > xEnd) {
            int tmp = xEnd;
            xEnd = xStart;
            xStart = tmp;
        }
        Raster_Horizontal(bitmap->pixels + y1 * bitmap->width + xStart,
                          xEnd - xStart + 1, color);
    } else if (dy < dx) {
        Graph_LineXMajor(bitmap, clip, grid, x1, y1, x2, y2, color);
    } else {
        Graph_LineYMajor(bitmap, clip, grid, x1, y1, x2, y2, color);
    }
}
