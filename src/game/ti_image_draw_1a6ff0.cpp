// Recovered from GOG 2.1.0.46 DKREIGN.EXE span [0x1a6ff0, 0x1a7079) (137 bytes).
// Queue/provisional symbol: ?draw@ProvisionalImage_1a6ff0@@QAEXHH@Z
// Semantic symbol: ?Draw@UiImage@@QAEXHH@Z (already bound at RVA 0x1a6ff0).
// Draws a UI image at (x, y): if a source bitmap is attached, blits either
// transparently (flags bit 0) or opaquely from (srcX, srcY, width, height);
// otherwise, if flags bit 1 is set, applies a palette remap rectangle at (x, y).

#include "graph_blit.h"

extern "C" {
void __fastcall Graph_RemapBitmapRect(GraphBitmap *bitmap,
                                      const GraphClipRect *clip,
                                      GraphDirtyGrid *dirty, int x, int y,
                                      int width, int height,
                                      const unsigned char *remap);
}

struct UiImage {
    const void *vtable;              // +0x00
    int srcX;                        // +0x04
    int srcY;                        // +0x08
    int width;                       // +0x0c
    int height;                      // +0x10
    unsigned char reserved[0x0c];    // +0x14..+0x1f
    const GraphBitmap *bitmap;       // +0x20
    unsigned int flags;              // +0x24 (bit 0: transparent, bit 1: remap)
    const unsigned char *remapBase;  // +0x28
    int remapOffset;                 // +0x2c

    void Draw(int x, int y);
};

void UiImage::Draw(int x, int y) {
    if (bitmap == 0) {
        if ((flags & 2) != 0) {
            Graph_RemapBitmapRect(Graph_GetDrawBitmap(), 0, 0, x, y,
                                  width, height, remapBase + remapOffset);
        }
    } else if ((flags & 1) != 0) {
        Graph_BlitTransparent(Graph_GetDrawBitmap(), 0, 0, x, y,
                              bitmap, srcX, srcY, width, height);
    } else {
        Graph_BlitBitmap(Graph_GetDrawBitmap(), 0, 0, x, y,
                         bitmap, srcX, srcY, width, height);
    }
}
