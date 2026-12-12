// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x9d310, 0x9d3cf) (191 bytes).
// Called from Graph_DrawLine (src/graph_draw_line.cpp, RVA 0x9d910) when dy < dx.
// Bresenham X-major line rasterizer on an 8-bit GraphBitmap surface.

#include "graph_draw.h"
#include <stdlib.h>

extern "C" void __fastcall Graph_LineXMajor(GraphBitmap *bitmap, const GraphClipRect *clip,
                                            GraphDirtyGrid *grid, int x1, int y1,
                                            int x2, int y2, int color) {
    (void)clip;
    (void)grid;

    if (x2 < x1) {
        int tmp = x2;
        x2 = x1;
        x1 = tmp;
        tmp = y2;
        y2 = y1;
        y1 = tmp;
    }

    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int yStep = (y2 > y1) ? 1 : -1;
    int d = 2 * dy - dx;
    int incrE = 2 * dy;
    int incrNE = 2 * (dy - dx);

    bitmap->pixels[y1 * bitmap->width + x1++] = (unsigned char)color;

    while (x1 <= x2) {
        if (d < 0) {
            d += incrE;
        } else {
            d += incrNE;
            y1 += yStep;
        }
        bitmap->pixels[y1 * bitmap->width + x1++] = (unsigned char)color;
    }
}
