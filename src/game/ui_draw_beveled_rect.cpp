// GOG 2.1.0.46 DKREIGN.EXE RVA [0x1a89a0,0x1a8aef).
// Previously queued as provisional_sub_1a89a0. Semantic name is descriptive,
// not recovered original spelling. Styles outside 0..3 leave colors undefined
// in retail; this candidate preserves the source-level uninitialized locals,
// including its pinned VC4.2 output for out-of-range styles; all 335 bytes
// and 18 operand identities were independently verified in review-f869cdcf.
#include "graph_draw.h"
#include "ui_frame.h"
extern "C" {
void __fastcall Graph_DrawLine(GraphBitmap *, const GraphClipRect *, GraphDirtyGrid *,
                              int, int, int, int, int);
void __fastcall Graph_FillBitmapRect(GraphBitmap *, const GraphClipRect *, GraphDirtyGrid *,
                                    int, int, int, int, int);
}
extern "C" void __fastcall Ui_DrawBeveledRect(int left, int top, int right, int bottom,
                                             int style, int fillInterior) {
    int leadingColor, trailingColor, interiorColor;
    if (style == 0) {
        leadingColor = g_tacticsPalette[0];
        trailingColor = g_tacticsPalette[2];
        interiorColor = g_tacticsPalette[1];
    } else if (style == 1) {
        leadingColor = g_tacticsPalette[2];
        trailingColor = g_tacticsPalette[0];
        interiorColor = g_tacticsPalette[1];
    } else if (style == 2) {
        leadingColor = g_tacticsPalette[2];
        trailingColor = g_tacticsPalette[0];
        interiorColor = g_tacticsPalette[4];
    } else if (style == 3) {
        leadingColor = g_tacticsPalette[2];
        trailingColor = g_tacticsPalette[0];
        interiorColor = g_tacticsPalette[3];
    }
    Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, left, top, right, top, leadingColor);
    Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, left, top, left, bottom, leadingColor);
    Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, right, top, right, bottom, trailingColor);
    Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, left, bottom, right, bottom, trailingColor);
    if (fillInterior)
        Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, left + 1, top + 1,
                             right - left - 1, bottom - top - 1, interiorColor);
}
