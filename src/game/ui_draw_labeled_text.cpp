// GOG 2.1.0.46 DKREIGN.EXE RVA [0x1a8dc0, 0x1a8ed7) (279 bytes).
// Former queue name: provisional_sub_1a8dc0.
// Semantic name: Ui_DrawLabeledText (descriptive; original spelling unknown).
// Draws a bordered, filled text label box at (x, y) using the supplied font
// style and returns the bounding rectangle (with menuBoundsTable vtable).

#include "graph_draw.h"
#include "ui_frame.h"

struct UiRect {
    const void *vtable; // +0x00
    int x;              // +0x04
    int y;              // +0x08
    int width;          // +0x0c
    int height;         // +0x10
};

struct UiFontStyle {
    const unsigned char *paletteBase; // +0x00
    int paletteOffset;                // +0x04
    int fontIndex;                    // +0x08
};

struct BitmapFontSlot {
    unsigned char header[24]; // +0x00..+0x17

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_24_0[4];
#endif
    int height;               // +0x18 (0x32bff0 + 0x18 = 0x32c008)
    #ifdef DR_PORT_LP64
    unsigned char rest[808 - 32];
#else
    unsigned char rest[800 - 28];
#endif
};

struct AlternateFontInfo {
    unsigned char header[32]; // +0x00..+0x1f
    int height;               // +0x20 (0x327730 + 0x20 = 0x327750)
};

extern "C" {
extern const void *rectMethods[];          // RVA 0x1b2780 (_menuBoundsTable)
extern int g_singleByteText;                   // RVA 0x32bfe0 (_g_singleByteText)
extern BitmapFontSlot g_bitmapFontSlots[];     // RVA 0x32bff0 (_g_bitmapFontSlots)
extern AlternateFontInfo g_fontAlternateInfo;  // RVA 0x327730 (_g_fontAlternateInfo)

int __fastcall Font_MeasureText(const char *text, int fontIndex); // RVA 0x5a6b0
void __fastcall provisional_sub_5a900(int x, int y, const char *text, int maxChars,
                              int fontIndex, const unsigned char *remap,
                              const GraphClipRect *clip,
                              GraphBitmap *bitmap);               // RVA 0x5a900
void __fastcall Graph_FillBitmapRect(GraphBitmap *bitmap,
                                     const GraphClipRect *clip,
                                     GraphDirtyGrid *dirtyGrid,
                                     int x, int y, int width, int height,
                                     int color);                  // RVA 0x9d010
void __fastcall provisional_rectangle(GraphBitmap *bitmap,
                                      const GraphClipRect *clip,
                                      GraphDirtyGrid *dirtyGrid,
                                      int x, int y, int width, int height,
                                      int color);                 // RVA 0x9d1d0
}

static inline int Font_GetHeight(int fontIndex) {
    if (g_singleByteText) {
        return g_bitmapFontSlots[fontIndex].height;
    }
    return g_fontAlternateInfo.height;
}

static inline void Ui_DrawRectOutlineBox(int left, int top, int right,
                                         int bottom, int color) {
    provisional_rectangle(Graph_GetDrawBitmap(), 0, 0, left, top,
                          right - left + 1, bottom - top + 1, color);
}

static inline void Ui_FillRectBox(int left, int top, int right, int bottom,
                                  int color) {
    Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, left, top,
                         right - left + 1, bottom - top + 1, color);
}

extern "C" UiRect *__fastcall Ui_DrawLabeledText(UiRect *out, int x, int y,
                                                 const char *text,
                                                 const UiFontStyle *fontStyle) {
    int height = Font_GetHeight(fontStyle->fontIndex);
    int width = Font_MeasureText(text, fontStyle->fontIndex) + 2;
    int bottom = y + height;
    int right = x + width;

    Ui_DrawRectOutlineBox(x, y, right, bottom, g_tacticsPalette[5]);
    Ui_FillRectBox(x + 1, y + 1, right - 1, bottom - 1, g_tacticsPalette[8]);
    provisional_sub_5a900(x + 1, y + 1, text, 0, fontStyle->fontIndex,
                  fontStyle->paletteOffset + fontStyle->paletteBase,
                  0, Graph_GetDrawBitmap());

    out->vtable = rectMethods;
    out->x = x;
    out->y = y;
    out->width = width;
    out->height = height;
    return out;
}
