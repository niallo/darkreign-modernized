// Recovered from GOG 2.1.0.46 DKREIGN.EXE span 0x1a8500..0x1a867e (382 bytes).
// Provisional symbol: provisional_sub_1a8500
// Semantic identity: TiDynamicText::Draw(int) — IfTactics dynamic text/image control draw method
// (vtable entry at RVA 0x1b35e8 / file offset 0x1b1be8 in vtable 0x1b35c0, between TiStatic and TiUtils).

#include "graph_draw.h"

struct FontStyle {
    const unsigned char *paletteBase; // +0x00
    int paletteOffset;                // +0x04
    int fontIndex;                    // +0x08

    void drawText(int drawX, int drawY, const unsigned char *str) const;
};

extern "C" {
extern unsigned char *g_tacticsPalette; // RVA 0x212d38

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

struct DynamicTextBuffer {
    const unsigned char *text; // +0x00 (control +0x4c)
    int capacity;              // +0x04 (control +0x50)
    int active;                // +0x08 (control +0x54)
};

typedef void (__fastcall *DynamicTextUpdateFn)(DynamicTextBuffer *buffer);

struct ProvisionalImage_1a6ff0 {
    unsigned char header[0x20]; // +0x00..+0x1f
    void *bitmap;               // +0x20 (control +0x7c)
    unsigned int flags;         // +0x24 (control +0x80)
    unsigned char tail[0x08];   // +0x28..+0x2f (total size 0x30)

    void draw(int x, int y);    // RVA 0x1a6ff0 (__thiscall, ret 0x8)
};

static inline void fillSolidRect(int x0, int y0, int x1, int y1, int color) {
    Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, x0, y0, x1 - x0 + 1, y1 - y0 + 1, color);
}

class TiDynamicText {
public:
    virtual void Draw(int unusedArg);

    unsigned char baseFields[0x10];   // +0x04..+0x13
    int x;                            // +0x14
    int y;                            // +0x18
    int width;                        // +0x1c
    int height;                       // +0x20
    unsigned char controlRest[0x24];  // +0x24..+0x47
    FontStyle *fontStyle;             // +0x48
    DynamicTextBuffer textBuffer;     // +0x4c..+0x57
    DynamicTextUpdateFn updateText;   // +0x58
    ProvisionalImage_1a6ff0 image;    // +0x5c..+0x8b
    unsigned int drawFlags;           // +0x8c (bit 0x1 = fill background)
    int alignment;                    // +0x90 (0 = left, 1 = center, 2 = right)
};

void TiDynamicText::Draw(int /*unusedArg*/) {
    if ((drawFlags & 1) != 0) {
        fillSolidRect(x, y, x + width, y + height, g_tacticsPalette[1]);
    }

    if (image.bitmap != 0 || (image.flags & 2) != 0) {
        image.draw(x, y);
    }

    updateText(&textBuffer);

    if (textBuffer.active != 0) {
        switch (alignment) {
        case 0:
            fontStyle->drawText(x, y, textBuffer.text);
            break;
        case 1: {
            const unsigned char *text = textBuffer.text;
            int drawY = y;
            int drawX = (width / 2 - Font_MeasureText(text, fontStyle->fontIndex) / 2) + x + 1;
            fontStyle->drawText(drawX, drawY, text);
            break;
        }
        case 2: {
            const unsigned char *text = textBuffer.text;
            int drawY = y;
            int textWidth = Font_MeasureText(text, fontStyle->fontIndex);
            int drawX = (x - textWidth) + width;
            fontStyle->drawText(drawX, drawY, text);
            break;
        }
        }
    }
}
