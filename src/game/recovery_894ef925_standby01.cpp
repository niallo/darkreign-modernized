// GOG 2.1.0.46 DKREIGN.EXE; vc42-squad.
// Local ABI views follow ui_image_draw.cpp and ui_1b0150.cpp. Shared-header
// promotion is outside this worker's file authority. Unknown storage stays opaque.
#include "graph_blit.h"
extern "C" {
void __fastcall Graph_RemapBitmapRect(GraphBitmap *, const GraphClipRect *, GraphDirtyGrid *, int, int, int, int, const unsigned char *);
void __fastcall provisional_rectangle(GraphBitmap *, const GraphClipRect *, GraphDirtyGrid *, int, int, int, int, int);
void __fastcall Graph_FillBitmapRect(GraphBitmap *, const GraphClipRect *, GraphDirtyGrid *, int, int, int, int, int);
extern unsigned char *g_tacticsPalette; // pointer slot RVA 0x212d38, not a string
}
struct UiPoint { const void *vtable; int x, y; };
struct UiImage {
    const void *vtable;
    int srcX, srcY, width, height;
    unsigned char reserved[12];
    const GraphBitmap *bitmap;
    unsigned int flags;
    const unsigned char *remapBase;
    int remapOffset;
    void DrawSized(const UiPoint *position, const UiPoint *size);
};
// RVA 0x1a7120; queue provenance provisional_sub_1a7120.
void UiImage::DrawSized(const UiPoint *position, const UiPoint *size) {
    if (bitmap == 0) {
        if (flags & 2)
            // Retail deliberately supplies position->x twice.
            Graph_RemapBitmapRect(Graph_GetDrawBitmap(), 0, 0, position->x, position->x,
                                  size->x, size->y, remapBase + remapOffset);
    } else if (flags & 1) {
        Graph_BlitTransparent(Graph_GetDrawBitmap(), 0, 0, position->x, position->y,
                              bitmap, srcX, srcY, size->x, size->y);
    } else {
        Graph_BlitBitmap(Graph_GetDrawBitmap(), 0, 0, position->x, position->y,
                         bitmap, srcX, srcY, size->x, size->y);
    }
}
// RVAs 0x1a8d00 / 0x1a8d60; queue provenance provisional_sub_1a8d00/1a8d60.
// Callbacks retain four unused stack arguments: retail cleanup is ret 20.
extern "C" void __fastcall UiScrollbar_DrawVerticalThumb(int x, int y, int extent, int, int, int, int) {
    provisional_rectangle(Graph_GetDrawBitmap(), 0, 0, x, y, 13, extent + 1, g_tacticsPalette[5]);
    Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, x + 1, y + 1, 11, extent - 1, g_tacticsPalette[3]);
}
extern "C" void __fastcall UiScrollbar_DrawHorizontalThumb(int x, int y, int extent, int, int, int, int) {
    provisional_rectangle(Graph_GetDrawBitmap(), 0, 0, x, y, extent + 1, 13, g_tacticsPalette[5]);
    Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, x + 1, y + 1, extent - 1, 11, g_tacticsPalette[3]);
}
struct UiControl {
    void *vtable;
    UiControl *nextSibling, *firstChild, *parent;
};
struct UiManager {
    void *vtable;
    UiControl *rootControl;
    UiControl *FindControlAtPoint(UiPoint *, UiControl *);
    UiControl *FindControlAtPoint(UiPoint *);
    int IsAncestorOf(UiControl *, UiControl *);
};
// RVA 0x1b01f0; queue provenance provisional_sub_1b01f0.
UiControl *UiManager::FindControlAtPoint(UiPoint *point) {
    return FindControlAtPoint(point, rootControl);
}
// RVA 0x1b0c10; queue provenance provisional_sub_1b0c10.
// ECX is unused. Walk strict ancestors (the starting control is excluded).
int UiManager::IsAncestorOf(UiControl *control, UiControl *ancestor) {
    UiControl *cursor = control->parent;
    while (cursor) {
        if (cursor == ancestor) return 1;
        cursor = cursor->parent;
    }
    return 0;
}
