// Target: GOG 2.1.0.46 DKREIGN.EXE [0x1a5d00, 0x1a5e0b) (267 bytes)
// Provisional symbol: provisional_sub_1a5d00
// Profile: vc42-squad

struct GraphBitmap;
struct GraphClipRect;
struct GraphDirtyGrid;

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
    int base;

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_4_0[4];
#endif
    int offset;
};

struct UiFont {
    void DrawText(int x, int y, const UiColor *color, const UiRect *clip, const char *text);
};

struct UiStaticTextListItem {
    unsigned char pad_04[0x18];
    int itemHeight;            // +0x1c
    unsigned char pad_20[0x8];
    const char *text;          // +0x28
    unsigned char pad_2c[0x8];
    UiFont *font;              // +0x34
    UiColor textColor;         // +0x38
    unsigned int styleFlags;   // +0x40

    virtual void Draw(const UiPoint *origin, const UiRect *clip, unsigned int flags);
};

extern "C" {
extern unsigned char *g_tacticsPalette; // RVA 0x212d38 (_g_uiBevelPalette)

GraphBitmap *__fastcall Graph_GetDrawBitmap(void); // RVA 0x9cba0
void __fastcall Graph_FillBitmapRect(
    GraphBitmap *bmp,
    const GraphClipRect *clip,
    GraphDirtyGrid *dirty,
    int x,
    int y,
    int width,
    int height,
    int color); // RVA 0x9d010
}

void UiStaticTextListItem::Draw(const UiPoint *origin, const UiRect *clip, unsigned int flags) {
    int x = clip->x + origin->x;
    int y = origin->y + clip->y;
    int width = clip->width - origin->x;
    int height = clip->height - origin->y;

    if (height > this->itemHeight) {
        height = this->itemHeight;
    }

    int right = width + x;
    int bottom = height + y;
    int left = x;
    int top = y;

    if (clip->x > x) {
        left = clip->x;
    }
    if (clip->y > y) {
        top = clip->y;
    }

    if (!(flags & 4) && bottom > top && right > left) {
        unsigned char color;
        if (this->styleFlags & 1) {
            color = (flags & 2)
                ? g_tacticsPalette[0]
                : ((flags & 1) ? g_tacticsPalette[3] : g_tacticsPalette[4]);
        } else {
            color = g_tacticsPalette[4];
        }
        Graph_FillBitmapRect(
            Graph_GetDrawBitmap(),
            0,
            0,
            left,
            top,
            right - left + 1,
            bottom - top + 1,
            color);
    }

    this->font->DrawText(x, y, &this->textColor, clip, this->text);
}
