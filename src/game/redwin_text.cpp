#include "graph_blit.h"

struct RedwinFont {
    int loaded;
    unsigned char *pixels;
    unsigned short width, height;
    unsigned short glyphWidths[256];
    unsigned short glyphOffsets[256];
};

extern "C" {
extern RedwinFont g_redwinFonts[];
extern int g_singleByteText;
extern unsigned char g_paletteRemaps[];
extern const char retail_source_path_0020f0a8[], retail_source_path_0020f0e8[];
extern const char g_redwinFontLower[], g_redwinFontUpper[];
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall provisional_sub_5a900(int x, int y, const unsigned char *text, int limit,
    int index, const unsigned char *remap, const GraphClipRect *clip, GraphBitmap *dest);
}

extern "C" void __fastcall sub_188bb0(int font, int x, int y, const unsigned char *text,
                                      const GraphClipRect *clip) {
    RedwinFont *slot = &g_redwinFonts[font];
    int offset = 0;
    int origin = x;
    if (!g_singleByteText) {
        if (font < 0)
            Game_Assert(227, retail_source_path_0020f0a8, g_redwinFontLower);
        if (font >= 20)
            Game_Assert(228, retail_source_path_0020f0e8, g_redwinFontUpper);
        if (y <= 480 && y >= -64)
            provisional_sub_5a900(x, y, text, 0, font, g_paletteRemaps, clip, Graph_GetDrawBitmap());
        return;
    }
    if (!text || !slot->loaded)
        return;
    GraphBitmap atlas;
    atlas.pixels = slot->pixels;
    atlas.width = slot->width;
    atlas.height = slot->height;
    GraphBitmap *dest = Graph_GetDrawBitmap();
    unsigned char code;
    while ((code = *text++) != 0) {
        x = origin + offset;
        if (code == '\t') {
            offset -= offset % 60;
            offset += 60;
        } else if (slot->glyphWidths[code]) {
            Graph_BlitTransparent(dest, clip, 0, x, y, &atlas,
                slot->glyphOffsets[code], 0, slot->glyphWidths[code], slot->height);
            offset += slot->glyphWidths[code];
        }
    }
}

// Unclipped text sibling, decoded GOG DKREIGN.EXE RVA 0x188d10.
// Font index, x are ECX/EDX; y and text are callee-cleaned stack arguments.
// Names and the font record's original source identity remain provisional.
extern "C" void __fastcall sub_188d10(int font, int x, int y,
                                      const unsigned char *text) {
    RedwinFont *slot = &g_redwinFonts[font];
    int offset = 0;
    int origin = x;
    if (!g_singleByteText) {
        sub_188bb0(font, x, y, text, 0);
        return;
    }
    if (!text || !slot->loaded)
        return;
    GraphBitmap atlas;
    atlas.pixels = slot->pixels;
    atlas.width = slot->width;
    atlas.height = slot->height;
    GraphBitmap *dest = Graph_GetDrawBitmap();
    unsigned char code;
    while ((code = *text++) != 0) {
        x = origin + offset;
        if (code == '\t') {
            offset -= offset % 60;
            offset += 60;
        } else if (slot->glyphWidths[code]) {
            Graph_BlitTransparent(dest, 0, 0, x, y, &atlas,
                slot->glyphOffsets[code], 0, slot->glyphWidths[code], slot->height);
            offset += slot->glyphWidths[code];
        }
    }
}
