// Retail RVA: 0x299b0 (size 53 B)
// Queue symbol: @IgiDisp_DrawListTextItem@32

#include "graph_draw.h"

extern "C" unsigned char g_paletteRemaps[];
extern "C" void __fastcall provisional_sub_5a900(
    int x, int y, const unsigned char *text, int limit, int font,
    const unsigned char *remap, const GraphClipRect *clip, GraphBitmap *dest);

extern "C" void __fastcall IgiDisp_DrawListTextItem(
    int, int itemX, int itemY, char *text, void *, int, int isSelected,
    const GraphClipRect *clip) {
    if (text) {
        provisional_sub_5a900(itemX + 2, itemY, reinterpret_cast<const unsigned char *>(text),
                              0, isSelected == 0, g_paletteRemaps, clip, nullptr);
    }
}
