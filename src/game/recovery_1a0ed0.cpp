// GOG 2.1.0.46 DKREIGN.EXE [0x1a0ed0, 0x1a0f6e) (158 bytes).
// Queue provisional symbol: provisional_sub_1a0ed0.
// UI widget helper: clips a selection/cursor rectangle against the widget's bounds (+0x10 base)
// and fills it on the current draw bitmap with color 0, adjusting bottom Y when g_singleByteText == 0.

struct UiPoint {
    void *vtable;
    int x;
    int y;
};

struct UiBounds {
    void *vtable;
    int x;
    int y;
    int width;
    int height;
};

struct ClipRect {
    int x;
    int y;
    int width;
    int height;
};

extern "C" {
extern unsigned int g_singleByteText; // 0x32bfe0
void *__fastcall Graph_GetDrawBitmap(void); // 0x9cba0
void __fastcall Graph_FillBitmapRect(
    void *bitmap,
    const ClipRect *clipRect,
    int color,
    int x,
    int y,
    int width,
    int height,
    int flags); // 0x9d010
}

class UiSelectionWidget {
public:
    unsigned char pad0[0x10];
    UiBounds bounds;

    void ClearSelectionRect(const UiPoint *startPt, const UiPoint *endPt);
};

void UiSelectionWidget::ClearSelectionRect(const UiPoint *startPt, const UiPoint *endPt) {
    const UiBounds *b = this ? &this->bounds : 0;
    ClipRect clip;
    clip.x = b->x;
    clip.y = b->y;
    clip.width = b->width + 1;
    clip.height = b->height + 1;

    int yAdjust = (g_singleByteText < 1) ? 1 : 0;
    int fillX = startPt->x;
    int fillY = startPt->y;
    int fillW = endPt->x - fillX + 1;
    int fillH = (endPt->y - yAdjust) - fillY + 1;

    Graph_FillBitmapRect(
        Graph_GetDrawBitmap(),
        &clip,
        0,
        fillX,
        fillY,
        fillW,
        fillH,
        0);
}
