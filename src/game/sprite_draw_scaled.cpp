// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x60a20, 0x60b23) (259 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Source unit: D:\Dev\Projects\DarkReign\Tfovl.c (called by Tfovl_ReadOverlayDefinition
// at RVA 0x6109f and by the overlay sprite reloader at RVA 0x61b2c).
// Queue symbol: @provisional_sub_60a20@4
// Semantic symbol: @OverlayType_BuildPreviewBitmap@4
//
// Renders frame 0 of type->sprite (+0x15c) into a temporary GraphBitmap of size
// (spriteWidth, spriteHeight) (+0x168, +0x16c), computes a uniform 8.8 fixed-point
// downscale factor to fit within a 54x40 preview box, allocates type->bitmap (+0x144)
// at the scaled dimensions, blits the temporary bitmap scaled into type->bitmap, and
// frees the temporary bitmap.
//
// Struct layout matches include/overlay_type.h (size 0x180) with fields +0x15c (sprite),
// +0x168 (spriteWidth), and +0x16c (spriteHeight) named from retail evidence.

#include "graph.h"
#include "graph_draw.h"
#include "graph_fill.h"
#include "sprite.h"

struct HealthExplosion;

struct OverlayType {
    unsigned char header[0x104]; // +0x000..+0x103
    char name[64];               // +0x104..+0x143
    GraphBitmap bitmap;          // +0x144..+0x153
    dr_uptr reserved154[2];     // +0x154..+0x15b
    Sprite *sprite;              // +0x15c
    HealthExplosion *explosions; // +0x160
    int index;                   // +0x164
    int spriteWidth;             // +0x168
    int spriteHeight;            // +0x16c
    int level;                   // +0x170
    unsigned hitpoints;          // +0x174
    unsigned reserved178;        // +0x178
    unsigned flags;              // +0x17c
};

extern "C" {
extern unsigned char g_paletteRemaps[]; // SLIB_DAT RVA 0x36a000

int __fastcall Sprite_GetFormat(const Sprite *sprite);
unsigned char *__fastcall Sprite_GetFrameData(Sprite *sprite, int frame, int rotation);
void __fastcall Graph_DrawPackedSprite(
    GraphBitmap *bitmap,
    const GraphClipRect *clip,
    GraphDirtyGrid *dirtyGrid,
    int x,
    int y,
    const unsigned char *frameData,
    int width,
    int height,
    const unsigned char *paletteRemap,
    int format,
    int flags);
void __fastcall Graph_BlitScaled(
    GraphBitmap *bitmap,
    const GraphClipRect *clip,
    GraphDirtyGrid *dirtyGrid,
    int destX,
    int destY,
    int destWidth,
    int destHeight,
    const GraphBitmap *source,
    int srcX,
    int srcY,
    int srcWidth,
    int srcHeight);
}

extern "C" void __fastcall OverlayType_BuildPreviewBitmap(OverlayType *type) {
    GraphBitmap tempBitmap;
    int scale;
    int scaleY;
    int width;
    int height;
    int scaledWidth;
    int scaledHeight;

    Graph_InitBitmap(&tempBitmap, type->spriteWidth, type->spriteHeight, 0);
    Graph_FillBitmap(&tempBitmap, 0, 0, 0);
    Graph_DrawPackedSprite(
        &tempBitmap,
        0,
        0,
        0,
        0,
        Sprite_GetFrameData(type->sprite, 0, 0),
        type->spriteWidth,
        type->spriteHeight,
        g_paletteRemaps,
        Sprite_GetFormat(type->sprite),
        0);

    width = type->spriteWidth;
    height = type->spriteHeight;

    scale = 256;
    if (width > 54) {
        scale = ((54 << 8) + 128) / width;
    }

    scaleY = 256;
    if (height > 40) {
        scaleY = ((40 << 8) + 128) / height;
    }

    if (scaleY < scale) {
        scale = scaleY;
    }

    scaledWidth = (scale * width) >> 8;
    scaledHeight = (scale * height) >> 8;

    Graph_InitBitmap(&type->bitmap, scaledWidth, scaledHeight, 0);
    Graph_BlitScaled(
        &type->bitmap,
        0,
        0,
        0,
        0,
        scaledWidth,
        scaledHeight,
        &tempBitmap,
        0,
        0,
        type->spriteWidth,
        type->spriteHeight);
    Graph_FreeBitmap(&tempBitmap);
}
