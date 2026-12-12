#include "graph_draw.h"

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x294c0..0x295f9.
// Former queue name: provisional_sub_294c0. Semantic names are proposed.
extern "C" {
int __fastcall Font_MeasureText(const unsigned char *text, int font);
int __fastcall Font_GetHeight(int font);
// Proposed semantic alias for the admitted text renderer at RVA 0x5a900.
void __fastcall provisional_sub_5a900(int x, int y, const unsigned char *text, int limit,
    int font, const unsigned char *remap, const GraphClipRect *clip, GraphBitmap *bitmap);
void __fastcall Graph_DrawLine(GraphBitmap *, const GraphClipRect *, GraphDirtyGrid *,
    int x1, int y1, int x2, int y2, int color);
void __fastcall Graph_FillBitmapRect(GraphBitmap *, const GraphClipRect *, GraphDirtyGrid *,
    int x, int y, int width, int height, int color);
// RVA 0x66c60 marks byte +0x16 in every node of the list at RVA 0x346a14.
// The list's original subsystem identity remains unreviewed.
void __fastcall IgiZone_MarkAllActiveDirty();
extern unsigned char g_paletteRemaps[]; // Existing owner RVA 0x36a000.
// Proposed names describe this routine's writes, not established original names.
extern unsigned char g_igiModePanelDirty; // RVA 0x346f90.
extern unsigned char g_igiBackdropDirty; // RVA 0x346f91.
}

extern "C" void __fastcall Igidisp_DrawLeaderLabel(int anchorX, int anchorY,
    int endpointX, const unsigned char *text) {
    int width = Font_MeasureText(text, 1) + 6;
    int height = Font_GetHeight(1) + 4;
    int right = anchorX - 1;
    // VC4.2's signed division matches retail truncation toward zero.
    int top = anchorY - height / 2;
    int bottom = height - height / 2 + anchorY - 1;
    int left = anchorX - width;
    Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, left, top, right, top, 0x44);
    Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, left, top, left, bottom, 0x44);
    Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, right, top, right, bottom, 0x42);
    Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, left, bottom, right, bottom, 0x42);
    Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0,
        left + 1, top + 1, width - 2, height - 2, 0);
    provisional_sub_5a900(left + 3, top + 2, text, 0, 1, g_paletteRemaps + 3 * 256, 0, 0);
    Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, anchorX, anchorY, endpointX, anchorY, 0x42);
    IgiZone_MarkAllActiveDirty();
    g_igiModePanelDirty = 1;
    g_igiBackdropDirty = 1;
}
