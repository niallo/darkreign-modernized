// GOG 2.1.0.46 DKREIGN.EXE RVA 0x1adc90..0x1adda4 (276 bytes).
// Former queue name: provisional_sub_1adc90.
// Semantic identity: UiPopupWindow::Draw(const UiRect *clipRect)
// - Calls base TiPanel::Draw(clipRect) (RVA 0x1ad710).
// - When panelFlags & 0x2 is set, draws beveled title bar (if title is active),
//   centers the title text horizontally with Font_MeasureText/Font_DrawText,
//   and draws the beveled body frame below the title bar.

#include "graph_draw.h"

struct UiRect;

struct BitmapFontSlot {
    unsigned char unknownHeader[16];
    unsigned char *pixels;
    int width;
    int height;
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
extern int g_singleByteText;                    // .data RVA 0x32bfe0
extern BitmapFontSlot g_bitmapFontSlots[];      // .data RVA 0x32bff0 (+0x18 = 0x32c008)
extern AlternateFontInfo g_fontAlternateInfo;   // .data RVA 0x327730 (+0x20 = 0x327750)

int __fastcall Font_MeasureText(const unsigned char *text, int fontIndex);
void __fastcall provisional_sub_5a900(
    int x,
    int y,
    const unsigned char *text,
    int limit,
    int fontIndex,
    const unsigned char *remap,
    const GraphClipRect *clip,
    GraphBitmap *bitmap);
void __fastcall Ui_DrawBeveledRect(
    int left,
    int top,
    int right,
    int bottom,
    int style,
    int fillInterior);
}

static inline int fontHeight(int fontIndex) {
    return g_singleByteText ? g_bitmapFontSlots[fontIndex].height : g_fontAlternateInfo.height;
}

inline void FontStyle::drawText(int x, int y, const unsigned char *text) const {
    provisional_sub_5a900(
        x,
        y,
        text,
        0,
        fontIndex,
        paletteBase + paletteOffset,
        0,
        Graph_GetDrawBitmap());
}

class TiPanel {
public:
    void *vtable;                       // +0x00
    unsigned char baseLinks[0x10];      // +0x04..+0x13

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_20_0[4];
#endif
    int x;                              // +0x14
    int y;                              // +0x18
    int width;                          // +0x1c
    int height;                         // +0x20

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_36_1[4];
#endif
    unsigned char controlFields[0x24];  // +0x24..+0x47
    unsigned int panelFlags;            // +0x48
    unsigned char panelRest[0x30];      // +0x4c..+0x7b

    void Draw(const UiRect *clipRect);  // RVA 0x1ad710
};

class UiPopupWindow : public TiPanel {
public:
    FontStyle *titleFont;               // +0x7c
    const unsigned char *titleText;     // +0x80
    int titleCapacity;                  // +0x84
    int titleActive;                    // +0x88

    void Draw(const UiRect *clipRect);
};

void UiPopupWindow::Draw(const UiRect *clipRect) {
    TiPanel::Draw(clipRect);
    if (panelFlags & 2) {
        int titleBarHeight = 0;
        if (titleActive) {
            titleBarHeight = fontHeight(titleFont->fontIndex) + 8;
            Ui_DrawBeveledRect(
                x + 8,
                y + 8,
                x + width - 7,
                titleBarHeight + y + 7,
                0,
                0);
            titleFont->drawText(
                x + (width / 2 - Font_MeasureText(titleText, titleFont->fontIndex) / 2),
                y + 12,
                titleText);
        }
        Ui_DrawBeveledRect(
            x + 8,
            titleBarHeight + y + 8,
            x + width - 7,
            y + height - 7,
            0,
            0);
    }
}
