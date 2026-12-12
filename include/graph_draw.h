#pragma once

#include "graph.h"

struct GraphClipRect {
    int x;
    int y;
    int width;
    int height;
};

struct GraphDirtyGrid;

extern "C" GraphBitmap *__fastcall Graph_GetDrawBitmap();
