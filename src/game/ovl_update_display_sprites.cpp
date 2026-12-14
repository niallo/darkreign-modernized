#include "battle_camera.h"
#include "anim.h"
#include "sortdisp.h"

// Retail RVA 0x753d0 (150 bytes), formerly provisional_sub_753d0.
// Source unit: D:\Dev\Projects\DarkReign\Ovl.c (called from 0x75d18).
// Updates an overlay's primary and optional secondary SortDisplayElement
// sprites/frames when the overlay intersects the 456x456 map viewport
// and is not hidden by fog.

struct Overlay {
    unsigned flags;                      // +0x00
    SortDisplayElement *display;         // +0x04
    SortDisplayElement *secondaryDisplay;// +0x08
    AnimIterator primaryAnim;            // +0x0c .. +0x2b
    AnimIterator secondaryAnim;          // +0x2c .. +0x4b
    int typeIndex;                       // +0x4c
    unsigned pad50[3];                   // +0x50 .. +0x5b
    int width;                           // +0x5c
    int height;                          // +0x60
    int frame;                           // +0x64
    int pixelX;                          // +0x68
    int pixelY;                          // +0x6c
    unsigned pad70[4];                   // +0x70 .. +0x7f
    unsigned char hiddenByFog;           // +0x80
};

extern "C" {
extern int g_mapViewX; // RVA 0x1d3df0 (_g_mapViewX)
extern int g_mapViewY; // RVA 0x1d3df4 (_g_mapViewY)
void __fastcall SortDisplay_SetSprite(SortDisplayElement *element, Sprite *sprite);
}

extern "C" void __fastcall Ovl_UpdateDisplaySprites(Overlay *overlay) {
    int screenY = overlay->pixelY - g_mapViewY;
    int screenX = overlay->pixelX - g_mapViewX;

    if (screenX + overlay->width > 0 && screenX < BattleSpanX() + 8 &&
        screenY > 0 && screenY - overlay->height < BattleSpan() + 8 &&
        !overlay->hiddenByFog) {
        if (overlay->typeIndex != -1) {
            if (!overlay->primaryAnim.finished) {
                SortDisplay_SetSprite(overlay->display, overlay->primaryAnim.sprite);
                SortDisplay_SetFrame(overlay->display, (unsigned)overlay->primaryAnim.spriteFrame);
            }

            if (!overlay->secondaryAnim.finished && overlay->secondaryDisplay) {
                SortDisplay_SetSprite(overlay->secondaryDisplay, overlay->secondaryAnim.sprite);
                SortDisplay_SetFrame(overlay->secondaryDisplay, (unsigned)overlay->secondaryAnim.spriteFrame);
            }
        } else {
            SortDisplay_SetFrame(overlay->display, (unsigned)overlay->frame);
        }
    }
}
