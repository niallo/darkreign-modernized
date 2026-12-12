// Recovered from GOG 2.1.0.46 DKREIGN.EXE span [0x1ae320, 0x1ae433) (275 bytes).
// Queue symbol: provisional_sub_1ae320
// Semantic identity: TiSlider::Draw(int) — draws the slider/scrollbar track
// outline and interior fill, updates and draws the movable thumb (horizontal or
// vertical) when its range is non-zero, and delegates to TiControl::Draw(int).

#include "graph_draw.h"
#include "ui_frame.h"

extern "C" void __fastcall provisional_rectangle(
    GraphBitmap *, const GraphClipRect *, GraphDirtyGrid *,
    int, int, int, int, int);

extern "C" void __fastcall Graph_FillBitmapRect(
    GraphBitmap *, const GraphClipRect *, GraphDirtyGrid *,
    int, int, int, int, int);

extern "C" void __fastcall Ui_DrawButtonFace(
    int left, int top, int right, int bottom, int selected, int highlighted);

static inline void Ui_DrawOutline(int left, int top, int right, int bottom,
                                  unsigned char color) {
    provisional_rectangle(Graph_GetDrawBitmap(), 0, 0, left, top,
                          right - left + 1, bottom - top + 1, color);
}

static inline void Ui_FillInterior(int left, int top, int right, int bottom,
                                   unsigned char color) {
    Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, left + 1, top + 1,
                         right - left - 1, bottom - top - 1, color);
}

struct TiNode {
    void *next;         // +0x04
    void *children;     // +0x08
    unsigned int node0c;// +0x0c
};

struct TiPoint {
    void *pointVtable;  // +0x10
    int x;              // +0x14
    int y;              // +0x18
};

class TiControl {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1c();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2c();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void UpdateThumb(); // +0x3c

    TiNode node;                    // +0x04..+0x0f
    TiPoint origin;                 // +0x10..+0x1b


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_28_0[4];
#endif
    int width;                      // +0x1c
    int height;                     // +0x20
    unsigned int controlFlags;      // +0x24 (bit 0x400 = highlighted)
    unsigned char controlRest[0x20];// +0x28..+0x47

    void Draw(int drawFlags);       // RVA 0x19ffb0 (?Draw@TiControl@@QAEXH@Z)
};

class TiSlider : public TiControl {
public:
    unsigned char sliderPad48[0x0c];// +0x48..+0x53
    int *rangePtr;                  // +0x54
    int thumbLength;                // +0x58
    int slider5c;                   // +0x5c
    int thumbOffset;                // +0x60
    unsigned char thumbPressed;     // +0x64
    unsigned char sliderPad65[0x1b];// +0x65..+0x7f
    int orientation;                // +0x80 (0 = horizontal, 1 = vertical)

    void Draw(int drawFlags);
};

void TiSlider::Draw(int drawFlags) {
    int left = origin.x;
    int right = left + width;
    int top = origin.y;
    int bottom = top + height;

    Ui_DrawOutline(left, top, right, bottom, g_tacticsPalette[5]);
    Ui_FillInterior(left, top, right, bottom, g_tacticsPalette[3]);

    if (*rangePtr != 0) {
        UpdateThumb();
        switch (orientation) {
        case 0:
            Ui_DrawButtonFace(
                thumbOffset + origin.x,
                origin.y,
                thumbLength + origin.x + thumbOffset,
                height + origin.y,
                thumbPressed,
                (controlFlags & 0x400) >> 10);
            break;
        case 1:
            Ui_DrawButtonFace(
                origin.x,
                thumbOffset + origin.y,
                width + origin.x,
                thumbLength + origin.y + thumbOffset,
                thumbPressed,
                (controlFlags & 0x400) >> 10);
            break;
        }
    }

    TiControl::Draw(drawFlags);
}
