// GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x28ec0,0x28fb0) (240 bytes).
// Queue symbol: @IgiDisp_DrawSelectionMarker@20 (descriptive name, not recovered original spelling).
#include "graph_draw.h"

extern "C" {
void __fastcall Graph_DrawLine(GraphBitmap *bitmap, const GraphClipRect *clip, GraphDirtyGrid *dirty,
                               int x1, int y1, int x2, int y2, int color);
void __fastcall Graph_DrawPixel(GraphBitmap *bitmap, const GraphClipRect *clip, GraphDirtyGrid *dirty,
                                int x, int y, int color);
void __fastcall Graph_FillBitmapRect(GraphBitmap *bitmap, const GraphClipRect *clip, GraphDirtyGrid *dirty,
                                     int x, int y, int width, int height, int color);
}

extern "C" void __fastcall IgiDisp_DrawSelectionMarker(int x, int y, int width, int height, int color)
{
    int right = x + width - 1;
    int bottom = y + height - 1;

    Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, x, y, right, y, 7);
    Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, x, y, x, bottom, 7);
    Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, right, y, right, bottom, 12);
    Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, x, bottom, right, bottom, 12);
    Graph_DrawPixel(Graph_GetDrawBitmap(), 0, 0, x, bottom, 9);
    Graph_DrawPixel(Graph_GetDrawBitmap(), 0, 0, right, y, 9);
    Graph_DrawPixel(Graph_GetDrawBitmap(), 0, 0, right, bottom, 14);
    Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, x + 1, y + 1, width - 2, height - 2, color);
}
