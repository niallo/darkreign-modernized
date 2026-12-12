// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0x76410, 0x76449) (57 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Ovl.c.
// Queue symbol: @Ovl_CreateAtTile@36.
// Profile: vc42-squad.
//
// Converts tile coordinates (tileX, tileY) to pixel coordinates (24 px/tile)
// and forwards to Ovl_CreateAtPixels.

#include "overlay.h"
#include "sprite.h"

extern "C" Overlay *__fastcall Ovl_CreateAtPixels(
    int typeIndex, unsigned id, int palette, unsigned level,
    Sprite *image, unsigned first, unsigned second,
    int pixelX, int pixelY); // RVA 0x76040 (@Ovl_CreateAtPixels@36)

extern "C" Overlay *__fastcall Ovl_CreateAtTile(
    int typeIndex, unsigned id, int palette, unsigned level,
    Sprite *image, unsigned first, unsigned second,
    int tileX, int tileY) {
    return Ovl_CreateAtPixels(
        typeIndex, id, palette, level, image, first, second,
        tileX * 24, tileY * 24);
}
