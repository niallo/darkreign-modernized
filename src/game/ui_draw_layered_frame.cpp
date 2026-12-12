// GOG 2.1.0.46 DKREIGN.EXE RVA [0x1a8ba0,0x1a8cf8).
// Former queue name: provisional_sub_1a8ba0. Proposed semantic name;
// original spelling and source unit are unknown. No receiver: ECX/EDX are x/y.
#include "graph_draw.h"
#include "ui_frame.h"

extern "C" void __fastcall provisional_rectangle(GraphBitmap *,
    const GraphClipRect *, GraphDirtyGrid *, int, int, int, int, int);

static inline void TiUtils_Outline(int left, int top, int right, int bottom,
                                  int color) {
    provisional_rectangle(Graph_GetDrawBitmap(), 0, 0, left, top,
                          right - left + 1, bottom - top + 1, color);
}

// Integer geometry follows the pinned VC4.2 32-bit wrapping arithmetic.
// Do not cache palette values across drawing calls: they may change globals.
extern "C" void __fastcall Ui_DrawLayeredFrame(
    int left, int top, int right, int bottom, int fillInterior, int outerOutline) {
    int inset = 0;
    if (outerOutline) {
        TiUtils_Outline(left, top, right, bottom, g_tacticsPalette[5]);
        inset = 1;
    } else {
        --right;
        --bottom;
    }
    Ui_DrawBeveledRect(left + inset, top + inset, right - inset, bottom - inset,
                      g_tacticsPalette[4], 0);
    ++inset;
    TiUtils_Outline(left + inset, top + inset, right - inset, bottom - inset,
                    g_tacticsPalette[1]);
    ++inset;
    TiUtils_Outline(left + inset, top + inset, right - inset, bottom - inset,
                    g_tacticsPalette[1]);
    inset += 2;
    TiUtils_Outline(left + inset, top + inset, right - inset, bottom - inset,
                    g_tacticsPalette[4]);
    --inset;
    Ui_DrawBeveledRect(left + inset, top + inset, right - inset, bottom - inset,
                      2, fillInterior);
}
