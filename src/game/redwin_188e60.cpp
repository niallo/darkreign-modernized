// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA [0x188e60, 0x188e84) (36 bytes).
// Queue provenance: sub_188e60.
// Semantic name: Redwin_DrawControlOutline (draws a RedWin control's outline rectangle in the given color).

#include "graph_draw.h"
#include "redwin_control.h"

extern "C" {
void __fastcall provisional_rectangle(GraphBitmap *, const GraphClipRect *,
    GraphDirtyGrid *, int x, int y, int width, int height, int color);

void __fastcall Redwin_DrawControlOutline(const RedwinControl *control, int color) {
    provisional_rectangle(Graph_GetDrawBitmap(), 0, 0,
        control->drawX, control->drawY, control->drawWidth, control->drawHeight, color);
}
}
