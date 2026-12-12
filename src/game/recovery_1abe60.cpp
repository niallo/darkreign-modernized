#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA 0x1abe60 (95 bytes).
// Queue symbol: provisional_sub_1abe60.
// Fills dirty rect with UI bevel palette entry 4 when non-null, then invalidates
// children and redraws.

extern "C" void* __fastcall Graph_GetDrawBitmap();
extern "C" void __fastcall Graph_FillBitmapRect(
    void* bitmap,
    int flags,
    int unused0,
    int x,
    int y,
    int width,
    int height,
    int color);

extern "C" unsigned char* g_tacticsPalette; // RVA 0x212d38

struct UiDirtyRect {
    int unused00;
    int x;      // +0x04
    int y;      // +0x08
    int width;  // +0x0c
    int height; // +0x10
};

struct UiWindow {
    void InvalidateChildrenAndRedraw(int dirtyRect);
    void ClearAndRedraw(UiDirtyRect* dirtyRect);
};

void UiWindow::ClearAndRedraw(UiDirtyRect* dirtyRect) {
    if (dirtyRect != 0) {
        int x = dirtyRect->x;
        int y = dirtyRect->y;
        int right = dirtyRect->width + x - 1;
        int bottom = dirtyRect->height + y - 1;
        int color = g_tacticsPalette[4];
        Graph_FillBitmapRect(
            Graph_GetDrawBitmap(),
            0,
            0,
            x,
            y,
            right - x + 1,
            bottom - y + 1,
            color);
    }
    InvalidateChildrenAndRedraw((dr_iptr)dirtyRect);
}
