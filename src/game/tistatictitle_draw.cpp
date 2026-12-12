// GOG 2.1.0.46 DKREIGN.EXE RVA 0x1a8060..0x1a824e.
// Former queue name: provisional_sub_1a8060. Semantic class name inferred
// from StaticTitle strings, constructor/vtable and frame/title draw behavior.
#include "graph_draw.h"

// Same source-supported layouts as src/font.cpp and src/tistatic_draw.cpp.
// Canonical header promotion is reserved for the integration parent.
struct BitmapFontSlot {
    unsigned char unknownHeader[16];
    unsigned char *pixels;
    int width, height;
    unsigned char glyphWidths[256];
    unsigned short glyphOffsets[256];
    unsigned char alternateColor;
    unsigned char unknownTail[3];
};
struct AlternateFontInfo {
    unsigned char unknownHeader[32];
    int height;
};
struct FontStyle {
    const unsigned char *paletteBase;
    int paletteOffset;
    int fontIndex;
    void drawText(int x, int y, const unsigned char *text) const;
};
extern "C" {
extern int g_singleByteText;
extern BitmapFontSlot g_bitmapFontSlots[];
extern AlternateFontInfo g_fontAlternateInfo;
// RVA 0x212d38 is a pointer slot, NOT the string "(-a" detected by clues.
extern unsigned char *g_tacticsPalette;
int __fastcall Font_MeasureText(const unsigned char *text, int fontIndex);
// Semantic alias for admitted provisional_sub_5a900, RVA 0x5a900.
void __fastcall provisional_sub_5a900(int x, int y, const unsigned char *text,
    int limit, int fontIndex, const unsigned char *remap,
    const GraphClipRect *clip, GraphBitmap *bitmap);
void __fastcall Graph_FillBitmapRect(GraphBitmap *bitmap,
    const GraphClipRect *clip, GraphDirtyGrid *dirty,
    int x, int y, int width, int height, int color);
// RVA 0x1a89a0: fastcall rectangle bevel, last argument fills interior.
void __fastcall Ui_DrawBeveledRect(int left, int top, int right,
    int bottom, int style, int fillInterior);
}
inline void FontStyle::drawText(int x, int y, const unsigned char *text) const {
    provisional_sub_5a900(x, y, text, 0, fontIndex, paletteBase + paletteOffset,
        0, Graph_GetDrawBitmap());
}
static inline int fontHeight(int index) {
    return g_singleByteText ? g_bitmapFontSlots[index].height : g_fontAlternateInfo.height;
}
static inline void fillRect(int left, int top, int right, int bottom, int color) {
    Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, left, top,
        right - left + 1, bottom - top + 1, color);
}
class TiStaticTitle {
public:
    virtual void Draw(int unused);
    unsigned char unknownBase[0x10];
    int x, y, width, height;
    unsigned char unknownControl[0x24];
    const unsigned char *text;
    int textCapacity;
    int textActive;
    FontStyle *fontStyle;
    int alignment;
};
void TiStaticTitle::Draw(int /*unused*/) {
    int top = y + fontHeight(fontStyle->fontIndex) / 2 - 1;
    int left = x;
    int right = x + width;
    int bottom = y + height;
    Ui_DrawBeveledRect(left, top, right, bottom, 1, 0);
    Ui_DrawBeveledRect(left + 1, top + 1, right - 1, bottom - 1, 0, 0);
    fillRect(x + 8, y, x + Font_MeasureText(text, fontStyle->fontIndex) + 10,
        y + fontHeight(fontStyle->fontIndex), g_tacticsPalette[1]);
    if (textActive) {
        switch (alignment) {
        case 0:
            fontStyle->drawText(x + 10, y, text);
            break;
        case 1: {
            const unsigned char *label = text;
            int drawY = y;
            int drawX = width / 2 - Font_MeasureText(label, fontStyle->fontIndex) / 2 + x;
            fontStyle->drawText(drawX, drawY, label);
            break;
        }
        case 2: {
            const unsigned char *label = text;
            int drawY = y;
            int drawX = x - Font_MeasureText(label, fontStyle->fontIndex) + width - 10;
            fontStyle->drawText(drawX, drawY, label);
            break;
        }
        }
    }
}
