// Target: GOG 2.1.0.46 DKREIGN.EXE [0x1a5f40, 0x1a60f8) (440 bytes)
// Provisional symbol: provisional_sub_1a5f40
// Provenance: ScenarioItem::Draw (vtable 0x5b3518[2], constructed at 0x1a5e10 / 0x1a5ea0)

#include "graph_draw.h"

struct UiPoint {
    void *vtable;
    int x;
    int y;
};

struct UiRect {
    void *vtable;
    int x;
    int y;
    int width;
    int height;
};

struct UiColor {
    int colorBase;

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_4_0[4];
#endif
    int colorOffset;
};

struct UiFont {
    int colorBase;

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_4_0[4];
#endif
    int colorOffset;
    int fontIndex;

    void DrawText(int x, int y, const UiColor *color, const UiRect *clip, const char *text);
};

struct ScenarioItem {
    unsigned char pad_04[0x08];
    UiRect bounds;               // +0x0c (height at +0x1c)
    unsigned char pad_20[0x08];
    const char *text;            // +0x28
    unsigned char pad_2c[0x08];
    UiFont *disabledFont;        // +0x34
    UiColor textColor;           // +0x38
    unsigned int styleFlags;     // +0x40
    int field_44;                // +0x44
    int field_48;                // +0x48
    UiFont *normalFont;          // +0x4c
    UiFont *selectedFont;        // +0x50
    int alignment;               // +0x54 (0 = left, 1 = center, 2 = right)

    virtual void Draw(const UiPoint *origin, const UiRect *clip, unsigned int flags);
};

extern "C" {
extern unsigned char *g_tacticsPalette;

void __fastcall Graph_FillBitmapRect(GraphBitmap *bitmap, const GraphClipRect *clip,
                                     GraphDirtyGrid *grid, int x, int y,
                                     int width, int height, int color);
int __fastcall Font_MeasureText(const unsigned char *text, int index);
}

static inline unsigned char SelectItemBgColor(unsigned int flags) {
    if (flags & 2) {
        return g_tacticsPalette[0];
    }
    if (flags & 1) {
        return g_tacticsPalette[1];
    }
    return g_tacticsPalette[4];
}

void ScenarioItem::Draw(const UiPoint *origin, const UiRect *clip, unsigned int flags) {
    int clipX = clip->x;
    int originX = origin->x;
    int clipY = clip->y;
    int left = originX + clipX;
    int y = origin->y + clipY;

    int availW = clip->width - originX;
    int availH = clip->height - origin->y;
    if (this->bounds.height < availH) {
        availH = this->bounds.height;
    }

    int right = left + availW;
    int bottom = y + availH;
    int top = y;
    if (clipX > left) {
        left = clipX;
    }
    if (clipY > y) {
        top = clipY;
    }

    unsigned int transparentBg = flags & 4;
    if (!transparentBg && top < bottom && left < right) {
        unsigned char color;
        if (this->styleFlags & 1) {
            color = SelectItemBgColor(flags);
        } else {
            color = g_tacticsPalette[4];
        }
        Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0,
                             left, top, right - left + 1, bottom - top + 1,
                             color);
    }

    UiFont *font;
    if (transparentBg) {
        if (flags & 2) {
            font = this->selectedFont;
        } else if (flags & 1) {
            font = this->normalFont;
        } else {
            font = this->disabledFont;
        }
    } else {
        font = this->normalFont;
    }

    switch (this->alignment) {
    case 0:
        font->DrawText(left, y, &this->textColor, clip, this->text);
        break;
    case 1:
        font->DrawText(((right - left) / 2 -
                        Font_MeasureText(reinterpret_cast<const unsigned char *>(this->text),
                                         font->fontIndex) / 2) + left,
                       y, &this->textColor, clip, this->text);
        break;
    case 2:
        font->DrawText(right -
                       Font_MeasureText(reinterpret_cast<const unsigned char *>(this->text),
                                        font->fontIndex),
                       y, &this->textColor, clip, this->text);
        break;
    }
}
