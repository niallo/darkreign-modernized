// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0x288f0, 0x289e1) (241 bytes).
// Semantic symbol: Igidisp_DrawHorizontalBar (@Igidisp_DrawHorizontalBar@36);
// queue symbol: @provisional_sub_288f0@36 (Igidisp.c; sibling of
// Igidisp_DrawVerticalBar at RVA 0x28800).
// Draws a 1-pixel black-bordered horizontal progress/status bar on the current
// draw bitmap, filling the clamped proportional left segment with fillColor and
// the remaining interior width with palette index 14.

#include "graph_draw.h"

extern "C" {
void __fastcall provisional_rectangle(GraphBitmap *bitmap, const GraphClipRect *clip,
                                      GraphDirtyGrid *dirty, int x, int y,
                                      int width, int height, int color); // RVA 0x9d1d0
void __fastcall Graph_FillBitmapRect(GraphBitmap *bitmap, const GraphClipRect *clip,
                                     GraphDirtyGrid *dirty, int x, int y,
                                     int width, int height, int color);  // RVA 0x9d010
}

extern "C" void __fastcall Igidisp_DrawHorizontalBar(
    int x, int y, int width, int height, int value, int maxValue,
    int minFill, int fillColor, const GraphClipRect *clip) {
    int fillWidth;

    maxValue = (maxValue > 0) ? maxValue : 0;
    value = (value > 0) ? value : 0;
    value = (maxValue < value) ? maxValue : value;

    provisional_rectangle(Graph_GetDrawBitmap(), clip, 0, x, y, width, height, 0);

    width -= 2;
    height -= 2;
    if (width <= 0 || height <= 0) {
        return;
    }

    x++;
    y++;

    if (maxValue > 0) {
        fillWidth = (value * width) / maxValue;
        if (value > 0) {
            fillWidth = (fillWidth > 1) ? fillWidth : 1;
        }
        fillWidth = (fillWidth > minFill) ? fillWidth : minFill;
    } else {
        fillWidth = 0;
    }

    if (fillWidth > 0) {
        Graph_FillBitmapRect(Graph_GetDrawBitmap(), clip, 0, x, y,
                             fillWidth, height, fillColor);
    }
    if (fillWidth < width) {
        Graph_FillBitmapRect(Graph_GetDrawBitmap(), clip, 0, x + fillWidth, y,
                             width - fillWidth, height, 14);
    }
}
