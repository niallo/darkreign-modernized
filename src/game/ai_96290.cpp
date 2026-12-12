// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x96290, 0x963a1) (273 bytes).
// Queue symbol: @provisional_sub_96290@16
// Semantic name: @Console_DrawLine@16

#include "graph_draw.h"
#include <string.h>

extern "C" {
extern char g_consolePrompt[];
extern unsigned char g_paletteRemaps[];

void __fastcall BackBuffer_Present();
void __fastcall Graph_FillBitmapRect(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *grid, int x, int y, int width, int height, int color);
void __fastcall provisional_sub_5a900(int x, int y, const unsigned char *text, int limit,
    int index, const unsigned char *remap, const GraphClipRect *clip, GraphBitmap *dest);
}

extern "C" void __fastcall Console_DrawLine(const char *text, int row, int includePrompt, int showCursor) {
    char line[50];
    unsigned char glyph[2];
    if (includePrompt) {
        strcpy(line, g_consolePrompt);
        strncat(line, text, sizeof(line) - strlen(g_consolePrompt));
    } else {
        strncpy(line, text, sizeof(line));
    }

    if (strlen(text) < sizeof(line) && showCursor) {
        strcat(line, "#");
    }

    int y = 96 + row * 12;
    Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, 32, y, 400, 12, 0);

    for (int i = 0; line[i]; ++i) {
        glyph[0] = static_cast<unsigned char>(line[i]);
        glyph[1] = 0;
        provisional_sub_5a900(32 + i * 8, y, glyph, 400, 0, g_paletteRemaps, 0, 0);
    }

    BackBuffer_Present();
}
