// GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x29060, 0x290b6) (86 bytes).
// IgiDisp_DrawFramedText is descriptive, not a recovered original symbol name.
// Called from RVA 0xad96c to draw a framed map-screenshot label at (x, y).
#include "graph_draw.h"

extern "C" {
extern unsigned char g_paletteRemaps[]; // SLIB_DAT RVA 0x36a000 (_g_paletteRemaps)

int __fastcall Font_GetHeight(int fontIndex); // RVA 0x5abf0 (@Font_GetHeight@4)
int __fastcall Font_MeasureText(const char *text, int fontIndex); // RVA 0x5a6b0 (@Font_MeasureText@8)
void __fastcall IgiDisp_DrawSelectionMarker(int x, int y, int width, int height, int color); // RVA 0x28ec0 (@IgiDisp_DrawSelectionMarker@20)
void __fastcall provisional_sub_5a900(int x, int y, const char *text, int limit,
    int fontIndex, const unsigned char *remap, const GraphClipRect *clip,
    GraphBitmap *dest); // RVA 0x5a900 (@Font_DrawText@32, semantic alias for @provisional_sub_5a900@32)
}

extern "C" void __fastcall IgiDisp_DrawFramedText(int x, int y, const char *text) {
    IgiDisp_DrawSelectionMarker(
        x,
        y,
        Font_MeasureText(text, 1) + 6,
        Font_GetHeight(1) + 4,
        0);
    provisional_sub_5a900(x + 3, y + 2, text, 0, 0, g_paletteRemaps, 0, 0);
}
