// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// RVA [0x289f0, 0x28a3a) (74 bytes), queue symbol provisional_sub_289f0.
// Semantic symbol: @Igidisp_DrawInterfaceBitmap@12 (Igidisp.c; sibling of
// Igidisp_DrawHorizontalBar at 0x288f0).
// Profile: vc42-squad.
// Blits an indexed interface bitmap from g_igiInterfaceBitmaps onto the current
// draw bitmap at (x, y) using dimensions from g_igiBitmapInputs[bitmapIndex].

#include "graph_blit.h"

struct BitmapInput {
    const char *name;
    unsigned short width;
    unsigned short height;
    unsigned flags;
};

extern "C" {
extern GraphBitmap g_igiInterfaceBitmaps[29]; // RVA 0x33f4b0
extern BitmapInput provisional_bitmapInputs[29];     // RVA 0x1d076c
}

extern "C" void __fastcall Igidisp_DrawInterfaceBitmap(int bitmapIndex, int x, int y) {
    Graph_BlitBitmap(
        Graph_GetDrawBitmap(),
        0,
        0,
        x,
        y,
        &g_igiInterfaceBitmaps[bitmapIndex],
        0,
        0,
        provisional_bitmapInputs[bitmapIndex].width,
        provisional_bitmapInputs[bitmapIndex].height);
}
