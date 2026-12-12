// Reconstruction of decoded GOG 2.1.0.46 DKREIGN.EXE
// RVA [0x30b90, 0x30c32) (162 bytes) from D:\Dev\Projects\DarkReign\Igidisp.c.
// Semantic symbol: @Igidisp_DrawBasicAdvancedTabs@4 (formerly provisional_sub_30b90).

#include "graph_blit.h"

extern "C" {
extern GraphBitmap g_igiBasicAdvancedTabBitmap;    // 0x33f550 (basadv.bmp, 384x32, slot 10 of 0x33f4b0)
extern const unsigned char *g_igiBasicTabLabel;    // 0x343c2c
extern const unsigned char *g_igiAdvancedTabLabel; // 0x343c30
extern unsigned char g_paletteRemaps[];            // 0x36a000 (row 6 at 0x36a600)

void __fastcall provisional_sub_5a900(int x, int y, const unsigned char *text, int limit,
    int font, const unsigned char *remap, const GraphClipRect *clip, GraphBitmap *dest);
}

extern "C" void __fastcall Igidisp_DrawBasicAdvancedTabs(int advancedMode) {
    Graph_BlitBitmap(Graph_GetDrawBitmap(), 0, 0, 448, 64,
        &g_igiBasicAdvancedTabBitmap, advancedMode ? 192 : 0, 0, 192, 32);

    int basicX = advancedMode ? 14 : 13;
    int basicY = advancedMode ? 14 : 11;
    int advX = advancedMode ? 112 : 113;
    int advY = advancedMode ? 13 : 14;

    provisional_sub_5a900(448 + basicX, 64 + basicY, g_igiBasicTabLabel, 0, 1,
        g_paletteRemaps + 6 * 256, 0, 0);
    provisional_sub_5a900(448 + advX, 64 + advY, g_igiAdvancedTabLabel, 0, 1,
        g_paletteRemaps + 6 * 256, 0, 0);
}
