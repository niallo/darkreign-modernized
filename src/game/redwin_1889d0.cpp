// LP64 override for src/redwin_1889d0.cpp (RVA 0x1889d0, Redwin_LoadFont).
// Uses uint32_t for the on-disk RedwinPixelChunk header (tag, size, reserved).
#include <stdint.h>
#include "dr_types.h"

struct RedwinFont {
    void *resource;
    unsigned char *pixels;
    unsigned short width;
    unsigned short height;
    unsigned short glyphWidths[256];
    unsigned short glyphOffsets[256];
};

DR_I386_SIZE_CHECK(RedwinFontSizeCheck, sizeof(RedwinFont) == 0x40c);

struct RedwinPixelChunk {
    uint32_t tag;
    uint32_t size;
    uint32_t reserved;
    unsigned short width;
    unsigned short height;
};

DR_I386_SIZE_CHECK(RedwinPixelChunkSizeCheck, sizeof(RedwinPixelChunk) == 0x10);

extern "C" {
void __fastcall Game_FreeSlot(void *slot);
void * __fastcall Redwin_LoadResource(const char *name,
                                      unsigned long extTag,
                                      void *existing);
void * __fastcall Redwin_FindChunk(void *resource,
                                   unsigned long chunkTag);

extern int g_singleByteText;
extern RedwinFont g_redwinFonts[20];
}

static inline void Redwin_UnloadFont(int font) {
    if (g_singleByteText != 0 && g_redwinFonts[font].resource != 0) {
        Game_FreeSlot(&g_redwinFonts[font].resource);
        g_redwinFonts[font].resource = 0;
    }
}

extern "C" void __fastcall Redwin_LoadFont(int font, const char *name) {
    if (!g_singleByteText) {
        return;
    }

    RedwinFont *slot = &g_redwinFonts[font];
    if (slot->resource != 0) {
        Redwin_UnloadFont(font);
    }

    slot->resource = Redwin_LoadResource(name, '.FLT', 0);
    if (slot->resource == 0) {
        return;
    }

    RedwinPixelChunk *pixelChunk =
        (RedwinPixelChunk *)Redwin_FindChunk(slot->resource, 'PIXL');
    if (pixelChunk == 0) {
        Redwin_UnloadFont(font);
        return;
    }

    unsigned char *pixels = (unsigned char *)(pixelChunk + 1);
    slot->pixels = pixels;
    slot->width = pixelChunk->width;
    slot->height = pixelChunk->height;

    unsigned char separator = *pixels++;
    int x = 1;
    for (int i = 0; i < 256; ++i) {
        slot->glyphOffsets[i] = (unsigned short)x;
        while (x < slot->width && *pixels++ != separator) {
            ++x;
        }
        slot->glyphWidths[i] = (unsigned short)(x - slot->glyphOffsets[i]);
        if (x < slot->width) {
            ++x;
        }
    }
}
