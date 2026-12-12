// Reconstruction of decoded GOG 2.1.0.46 DKREIGN.EXE
// RVA [0x28800, 0x288e6) (230 bytes) from D:\Dev\Projects\DarkReign\Igidisp.c.
// Semantic symbol: @Igidisp_DrawVerticalBar@32.

#include "graph_draw.h"

extern "C" {
void __fastcall provisional_rectangle(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *dirtyGrid, int x, int y, int width, int height, int color);
void __fastcall Graph_FillBitmapRect(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *dirtyGrid, int x, int y, int width, int height, int color);
}

static inline int MaxInt(int a, int b) {
    return a > b ? a : b;
}

static inline int MinInt(int a, int b) {
    return a < b ? a : b;
}

extern "C" void __fastcall Igidisp_DrawVerticalBar(
    int x,
    int y,
    int width,
    int height,
    int value,
    int maxValue,
    int color,
    const GraphClipRect *clip)
{
    maxValue = MaxInt(maxValue, 0);
    value = MinInt(MaxInt(value, 0), maxValue);

    provisional_rectangle(Graph_GetDrawBitmap(), clip, 0, x, y, width, height, 0);

    height -= 2;
    width -= 2;
    if (width > 0 && height > 0) {
        ++x;
        ++y;

        int fillHeight;
        if (maxValue > 0) {
            fillHeight = (value * height) / maxValue;
            if (value > 0) {
                fillHeight = MaxInt(fillHeight, 1);
            }
        } else {
            fillHeight = 0;
        }

        if (fillHeight > 0) {
            Graph_FillBitmapRect(Graph_GetDrawBitmap(), clip, 0,
                x, y + (height - fillHeight), width, fillHeight, color);
        }
        if (fillHeight < height) {
            Graph_FillBitmapRect(Graph_GetDrawBitmap(), clip, 0,
                x, y, width, height - fillHeight, 14);
        }
    }
}
