#ifndef DR_UI_FONT_H
#define DR_UI_FONT_H

#include "dr_types.h"
// Canonical shared UI formatted-text drawing layouts and prototypes recovered
// from GOG 2.1.0.46 DKREIGN.EXE (RVAs 0x1a68a0..0x1a6a4a).
//
// Verified against:
// - _UiFont_DrawFormatted        [0x1a68a0, 0x1a68e7) (71 B, encloses 0x1a68d0)
// - _UiFont_DrawFormattedRemapped [0x1a6970, 0x1a69f4) (admitted in src/recovery_894ef925_lane14.cpp)
// - _UiFont_DrawFormattedColored [0x1a6a00, 0x1a6a4a) (74 B, encloses 0x1a6a30)

struct UiFont {
    const unsigned char *remapBase; // +0x00: base palette-remap table pointer
    int remapOffset;                // +0x04: byte offset into remapBase
    int fontIndex;                  // +0x08: engine font slot index
};

struct UiFontRemap {
    const unsigned char *base;      // +0x00: explicit palette-remap table pointer
    int offset;                     // +0x04: byte offset into base
};

struct UiFontClip {
    const void *vtable;             // +0x00
    int x;                          // +0x04
    int y;                          // +0x08
    int width;                      // +0x0c
    int height;                     // +0x10
};

DR_I386_SIZE_CHECK(DrUiFontSizeCheck, sizeof(UiFont) == 0x0c);
DR_I386_SIZE_CHECK(DrUiFontRemapSizeCheck, sizeof(UiFontRemap) == 0x08);
DR_I386_SIZE_CHECK(DrUiFontClipSizeCheck, sizeof(UiFontClip) == 0x14);

extern "C" {
extern char g_uiFontFormatBuffer[]; // RVA 0x317658 (.bss)

void __cdecl UiFont_DrawFormatted(
    const UiFont *font,
    int x,
    int y,
    const char *format,
    ...); // RVA 0x1a68a0..0x1a68e7 (71 B)

void __cdecl UiFont_DrawFormattedRemapped(
    const UiFont *font,
    int x,
    int y,
    const UiFontRemap *remap,
    const UiFontClip *clip,
    const char *format,
    ...); // RVA 0x1a6970

void __cdecl UiFont_DrawFormattedColored(
    const UiFont *font,
    int x,
    int y,
    const UiFontRemap *remap,
    const char *format,
    ...); // RVA 0x1a6a00..0x1a6a4a (74 B)
}

#endif // DR_UI_FONT_H
