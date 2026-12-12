// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x9d3d0, 0x9d480) (176 bytes).
// Called from Graph_DrawLine (src/graph_draw_line.cpp, RVA 0x9d910) when dy >= dx.
// Bresenham Y-major line rasterizer on an 8-bit GraphBitmap surface.

#include "graph_draw.h"
#include <stdlib.h>

extern "C" void __fastcall Graph_LineYMajor(GraphBitmap *bitmap, const GraphClipRect *clip,
                                            GraphDirtyGrid *grid, int x1, int y1,
                                            int x2, int y2, int color) {
    (void)clip;
    (void)grid;

    if (y2 < y1) {
        int tmp = x2;
        x2 = x1;
        x1 = tmp;
        tmp = y2;
        y2 = y1;
        y1 = tmp;
    }

    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int xStep = (x2 > x1) ? 1 : -1;
    int d = 2 * dx - dy;
    int incrE = 2 * dx;
    int incrNE = 2 * (dx - dy);

    bitmap->pixels[y1++ * bitmap->width + x1] = (unsigned char)color;

    while (y1 <= y2) {
        if (d < 0) {
            d += incrE;
        } else {
            d += incrNE;
            x1 += xStep;
        }
        bitmap->pixels[y1++ * bitmap->width + x1] = (unsigned char)color;
    }
}
