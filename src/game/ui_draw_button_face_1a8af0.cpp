// GOG 2.1.0.46 DKREIGN.EXE RVA [0x1a8af0, 0x1a8b93).
// Queue symbol: @Ui_DrawButtonFace@24. Semantic name; original spelling and
// source unit are unknown. No receiver: ECX/EDX are left/top.
#include "graph_draw.h"
#include "ui_frame.h"

extern "C" void __fastcall provisional_rectangle(
    GraphBitmap *, const GraphClipRect *, GraphDirtyGrid *,
    int, int, int, int, int);

static inline void Ui_DrawOutline(int left, int top, int right, int bottom,
                                  unsigned char color) {
    provisional_rectangle(Graph_GetDrawBitmap(), 0, 0, left, top,
                          right - left + 1, bottom - top + 1, color);
}

extern "C" void __fastcall Ui_DrawButtonFace(
    int left, int top, int right, int bottom, int selected, int highlighted) {
    int outlineColor = highlighted
        ? (selected ? g_tacticsPalette[7] : g_tacticsPalette[6])
        : g_tacticsPalette[5];
    Ui_DrawOutline(left, top, right, bottom, (unsigned char)outlineColor);
    Ui_DrawBeveledRect(left + 1, top + 1, right - 1, bottom - 1, selected, 0);
    Ui_DrawBeveledRect(left + 2, top + 2, right - 2, bottom - 2, selected, 1);
}
