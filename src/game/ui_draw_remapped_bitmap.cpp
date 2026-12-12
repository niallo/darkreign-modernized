// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1a73c0, 0x1a7532) (370 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Queue symbol: provisional_sub_1a73c0 (UiBitmap_DrawRemapped).
// Semantic symbol: ?Draw@UiBitmap@@QAEXABUUiPoint@@PBUUiRect@@@Z (UiBitmap::Draw)
//
// Draws this UiBitmap onto the active draw bitmap at pos.(x, y) with optional UiRect clip:
// - When bitmap == NULL and useRemap bit (+0x24 bit 1) is set, remaps the destination
//   rectangle via Graph_RemapBitmapRect (0x9e1a0) using paletteRemap + remapOffset.
// - When bitmap != NULL, checks transparent bit (+0x24 bit 0) and calls Graph_BlitBitmap
//   (0x9ec90) in both branches (matching the retail binary, unlike the (int, int) overload
//   at 0x1a7250 which dispatches transparent bitmaps to Graph_BlitTransparent).

#include "graph_blit.h"

extern "C" void __fastcall Graph_RemapBitmapRect(
    GraphBitmap *bitmap,
    const GraphClipRect *clip,
    GraphDirtyGrid *grid,
    int x,
    int y,
    int width,
    int height,
    const unsigned char *remap);

struct UiPoint {
    void *vtable;
    int x;
    int y;
};

struct UiRect {
    void *vtable;
    int x;
    int y;
    int width;
    int height;
};

struct OptionalClip {
    GraphClipRect rect;
    unsigned valid : 1;

    OptionalClip(const UiRect *box) {
        if (box != 0) {
            rect.x = box->x;
            rect.y = box->y;
            rect.width = box->width;
            rect.height = box->height;
            valid = 1;
        } else {
            valid = 0;
        }
    }

    operator const GraphClipRect *() const {
        return valid ? &rect : 0;
    }
};

struct UiBitmap {
    void *vtable;                       // +0x00
    int srcX;                           // +0x04
    int srcY;                           // +0x08
    int width;                          // +0x0c
    int height;                         // +0x10
    char *filenameData;                 // +0x14
    int filenameLength;                 // +0x18
    int filenameCapacity;               // +0x1c
    const GraphBitmap *bitmap;          // +0x20
    unsigned int transparent : 1;       // +0x24 bit 0
    unsigned int useRemap : 1;          // +0x24 bit 1
    const unsigned char *paletteRemap;  // +0x28
    int remapOffset;                    // +0x2c

    void Draw(const UiPoint &pos, const UiRect *clip);
};

void UiBitmap::Draw(const UiPoint &pos, const UiRect *clip) {
    if (bitmap == 0) {
        if (useRemap) {
            Graph_RemapBitmapRect(
                Graph_GetDrawBitmap(),
                OptionalClip(clip),
                0,
                pos.x,
                pos.y,
                width,
                height,
                paletteRemap + remapOffset);
        }
    } else if (transparent) {
        Graph_BlitBitmap(
            Graph_GetDrawBitmap(),
            OptionalClip(clip),
            0,
            pos.x,
            pos.y,
            bitmap,
            srcX,
            srcY,
            width,
            height);
    } else {
        Graph_BlitBitmap(
            Graph_GetDrawBitmap(),
            OptionalClip(clip),
            0,
            pos.x,
            pos.y,
            bitmap,
            srcX,
            srcY,
            width,
            height);
    }
}
