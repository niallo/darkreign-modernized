#pragma once

#include "graph.h"

extern "C" {
unsigned __fastcall Pcx_LoadBitmap(const char *root, const char *name, GraphBitmap *bitmap,
    int expectedWidth, int expectedHeight);
unsigned __fastcall Pcx_ShowFullscreen(const char *root, const char *name);
unsigned __fastcall Pcx_LoadBitmapAnySize(const char *root, const char *name, GraphBitmap *bitmap);
}
