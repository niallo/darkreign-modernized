// GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x28fb0, 0x2905c) (172 bytes).
// Queue symbol: provisional_sub_28fb0.
// IgiDisp_DrawBeveledBox is a descriptive name, not a recovered original symbol.
// Draws a 1-pixel beveled border (top/left color 0x44, right/bottom color 0x42)
// and fills the interior rectangle (x + 1, y + 1, width - 2, height - 2) with color 0.
#include "graph_draw.h"

extern "C" {
void __fastcall Graph_FillBitmapRect(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *dirty, int x, int y, int width, int height, int color); // RVA 0x9d010 (@Graph_FillBitmapRect@32)
void __fastcall Graph_DrawLine(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *dirty, int x1, int y1, int x2, int y2, int color); // RVA 0x9d750 (@Graph_DrawLine@32)
}

extern "C" void __fastcall IgiDisp_DrawBeveledBox(int x, int y, int width, int height) {
    int right = x + width - 1;
    int bottom = y + height - 1;

    Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, x, y, right, y, 0x44);
    Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, x, y, x, bottom, 0x44);
    Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, right, y, right, bottom, 0x42);
    Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, x, bottom, right, bottom, 0x42);
    Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, x + 1, y + 1, width - 2, height - 2, 0);
}
