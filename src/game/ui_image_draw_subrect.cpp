// Recovered from GOG 2.1.0.46 DKREIGN.EXE span [0x1a71c0, 0x1a7247) (135 bytes).
// Queue/provisional symbol: ?drawSubRect@ProvisionalImage_1a6ff0@@QAEXPBUTiPoint@@00@Z
// Semantic symbol: ?DrawSubRect@UiImage@@QAEXPBUTiPoint@@00@Z
// Draws a sub-rectangle of a UiImage's source bitmap at destPos with dimensions
// srcSize and source offset srcOffset (added to srcX, srcY), selecting either
// Graph_BlitTransparent (flags bit 0) or Graph_BlitBitmap.

#include "graph_blit.h"

struct TiPoint {
    const void **vtable; // +0x00 (RVA 0x1b26a8)
    int x;               // +0x04
    int y;               // +0x08
};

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

    void DrawSubRect(const TiPoint *destPos, const TiPoint *srcSize, const TiPoint *srcOffset);
};

void UiImage::DrawSubRect(const TiPoint *destPos, const TiPoint *srcSize, const TiPoint *srcOffset) {
    if (bitmap != 0) {
        if ((flags & 1) != 0) {
            Graph_BlitTransparent(Graph_GetDrawBitmap(), 0, 0,
                                  destPos->x, destPos->y,
                                  bitmap,
                                  srcX + srcOffset->x, srcY + srcOffset->y,
                                  srcSize->x, srcSize->y);
        } else {
            Graph_BlitBitmap(Graph_GetDrawBitmap(), 0, 0,
                             destPos->x, destPos->y,
                             bitmap,
                             srcX + srcOffset->x, srcY + srcOffset->y,
                             srcSize->x, srcSize->y);
        }
    }
}
