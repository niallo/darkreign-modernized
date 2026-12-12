#pragma once

#include "graph_draw.h"

extern "C" void __fastcall Graph_FillBitmap(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *dirtyGrid, int color);
