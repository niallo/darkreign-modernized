// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1a6810, 0x1a6899) (137 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Queue provenance: _provisional_font_printf_1a6810; bound semantic name _EditorFont_DrawFormatted.
// Note: Physically resides in the UiFont formatted-draw cluster ([0x1a6790..0x1a6a50]);
// variadic member/C ABI passes font pointer at [ebp+0x8] with caller stack cleanup (__cdecl).

#include <stdarg.h>
#include <stdio.h>
#include "graph_draw.h"

struct UiRect {
    const void *vtable;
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

struct UiFont {
    const unsigned char *remapBase; // +0x00
    int remapOffset;                // +0x04
    int fontIndex;                  // +0x08
};

extern "C" {
// Uninitialized .data scratch buffer at RVA 0x317658, shared by the UiFont formatted-draw helpers.
extern char g_uiFontFormatBuffer[];

// Semantic alias for claimed @provisional_sub_5a900@32 (RVA 0x5a900).
void __fastcall provisional_sub_5a900(
    int x,
    int y,
    const unsigned char *text,
    int limit,
    int fontIndex,
    const unsigned char *remap,
    const GraphClipRect *clip,
    GraphBitmap *dest);
}

extern "C" void __cdecl EditorFont_DrawFormatted(
    const UiFont *font,
    int x,
    int y,
    const UiRect *clip,
    const char *format,
    ...) {
    va_list args;
    va_start(args, format);
    vsprintf(g_uiFontFormatBuffer, format, args);
    va_end(args);

    OptionalClip clipBox(clip);
    const GraphClipRect *clipRect = clipBox;
    GraphBitmap *dest = Graph_GetDrawBitmap();
    provisional_sub_5a900(
        x,
        y,
        reinterpret_cast<const unsigned char *>(g_uiFontFormatBuffer),
        0,
        font->fontIndex,
        font->remapBase + font->remapOffset,
        clipRect,
        dest);
}
