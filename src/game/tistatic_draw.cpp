// Recovered from GOG 2.1.0.46 DKREIGN.EXE span 0x1a7ae0..0x1a7ca2 (450 bytes).
// Provisional symbol: provisional_sub_1a7ae0
// Semantic identity: TiStatic::Draw(int) — IfTactics static text/image control draw method
// (vtable entry at file offset 0x1b16b8, adjacent to "StaticTitle" at 0x1a7e35).

#include "graph_draw.h"

struct FontStyle {
    const unsigned char *paletteBase; // +0x00
    int paletteOffset;                // +0x04
    int fontIndex;                    // +0x08

    void drawText(int drawX, int drawY, const unsigned char *str) const;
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
extern unsigned char *g_tacticsPalette;       // RVA 0x212d38
extern int g_singleByteText;                  // RVA 0x32bfe0
extern BitmapFontSlot g_bitmapFontSlots[];    // RVA 0x32bff0
extern AlternateFontInfo g_fontAlternateInfo; // RVA 0x327730

int __fastcall Font_MeasureText(const unsigned char *text, int fontIndex);
void __fastcall provisional_sub_5a900(
    int x, int y, const unsigned char *text, int limit,
    int fontIndex, const unsigned char *remap,
    const GraphClipRect *clip, GraphBitmap *bitmap);
void __fastcall Graph_FillBitmapRect(
    GraphBitmap *bitmap, const GraphClipRect *clip, GraphDirtyGrid *dirty,
    int x, int y, int width, int height, int color);
}

inline void FontStyle::drawText(int drawX, int drawY, const unsigned char *str) const {
    provisional_sub_5a900(
        drawX,
        drawY,
        str,
        0,
        fontIndex,
        paletteBase + paletteOffset,
        0,
        Graph_GetDrawBitmap());
}

struct ProvisionalImage_1a6ff0 {
    unsigned char header[0x20]; // +0x00..+0x1f
    void *bitmap;               // +0x20 (control +0x78)
    unsigned int flags;         // +0x24 (control +0x7c)
    unsigned char tail[0x08];   // +0x28..+0x2f (total size 0x30)

    void draw(int x, int y);    // RVA 0x1a6ff0 (__thiscall, ret 0x8)
};

static inline void fillSolidRect(int x0, int y0, int x1, int y1, int color) {
    Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, x0, y0, x1 - x0 + 1, y1 - y0 + 1, color);
}

static inline int getFontHeight(int fontIndex) {
    return g_singleByteText ? g_bitmapFontSlots[fontIndex].height : g_fontAlternateInfo.height;
}

class TiStatic {
public:
    virtual void Draw(int unusedArg);

    unsigned char baseFields[0x10]; // +0x04..+0x13
    int x;                          // +0x14
    int y;                          // +0x18
    int width;                      // +0x1c
    int height;                     // +0x20
    unsigned int controlFlags;      // +0x24 (bit 0x2000 = visible)
    unsigned char controlRest[0x20];// +0x28..+0x47
    const unsigned char *text;      // +0x48
    int textCapacity;               // +0x4c
    int textActive;                 // +0x50
    FontStyle *fontStyle;           // +0x54
    ProvisionalImage_1a6ff0 image;  // +0x58..+0x87
    unsigned int staticFlags;       // +0x88 (bit 0x1 = fill background)
    int alignment;                  // +0x8c (0 = left, 1 = center, 2 = right)
};

void TiStatic::Draw(int /*unusedArg*/) {
    if ((controlFlags & 0x2000) == 0) {
        return;
    }

    if (image.bitmap != 0 || (image.flags & 2) != 0) {
        image.draw(x, y);
    }

    if ((staticFlags & 1) != 0) {
        fillSolidRect(x, y, x + width, y + height, g_tacticsPalette[1]);
    }

    if (textActive != 0) {
        switch (alignment) {
        case 0:
            fontStyle->drawText(x, y, text);
            break;
        case 1: {
            int fontHeight = getFontHeight(fontStyle->fontIndex);
            int drawY = (height / 2 - fontHeight / 2) + y;
            int drawX = (width / 2 - Font_MeasureText(text, fontStyle->fontIndex) / 2) + x;
            fontStyle->drawText(drawX, drawY, text);
            break;
        }
        case 2: {
            int drawX = (x - Font_MeasureText(text, fontStyle->fontIndex)) + width;
            fontStyle->drawText(drawX, y, text);
            break;
        }
        }
    }
}
