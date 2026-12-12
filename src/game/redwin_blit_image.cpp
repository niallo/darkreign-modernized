// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x188e10, 0x188e5f) (79 bytes).
// Queue provisional symbol: provisional_sub_188e10.
// Sits in the Redwin drawing cluster immediately before Redwin_DrawControlOutline (0x188e60).
// Wraps an inline RedwinImage header (width at +0x0c, height at +0x0e, pixels at +0x10)
// into a stack GraphBitmap and blits the requested sub-rectangle to the current draw bitmap.

#include "graph_blit.h"

struct RedwinImage {
    unsigned char header[0x0c];
    unsigned short width;    // +0x0c
    unsigned short height;   // +0x0e
    unsigned char pixels[1]; // +0x10
};

extern "C" void __fastcall Redwin_BlitImage(
    RedwinImage *image,
    int dstX,
    int dstY,
    int width,
    int height,
    int srcX,
    int srcY)
{
    GraphBitmap srcBitmap;
    srcBitmap.pixels = image->pixels;
    srcBitmap.width = image->width;
    srcBitmap.height = image->height;
    Graph_BlitBitmap(
        Graph_GetDrawBitmap(),
        0,
        0,
        dstX,
        dstY,
        &srcBitmap,
        srcX,
        srcY,
        width,
        height);
}
