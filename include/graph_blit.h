#pragma once

#include "graph_draw.h"

extern "C" {
void __fastcall Graph_BlitBitmap(GraphBitmap *dest, const GraphClipRect *clip,
    GraphDirtyGrid *dirtyGrid, int dstX, int dstY, const GraphBitmap *src, int srcX, int srcY, int width, int height);
void __fastcall Graph_BlitTransparent(GraphBitmap *dest, const GraphClipRect *clip,
    GraphDirtyGrid *dirtyGrid, int dstX, int dstY, const GraphBitmap *src, int srcX, int srcY, int width, int height);
void __fastcall Graph_BlitRemapped(GraphBitmap *dest, const GraphClipRect *clip,
    GraphDirtyGrid *dirtyGrid, int dstX, int dstY, const GraphBitmap *src, int srcX, int srcY, int width, int height,
    const unsigned char *remap);
}
