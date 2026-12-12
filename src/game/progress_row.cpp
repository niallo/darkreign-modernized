#include "graph_blit.h"
#include <string.h>

extern "C" {
extern int g_progressRow;
extern unsigned char g_paletteRemaps[];
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_FreeSlot(void *slot);
void __fastcall BackBuffer_Present();
void __fastcall Graph_FillBitmapRect(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *grid, int x, int y, int width, int height, int color);
void __fastcall provisional_sub_5a900(int x, int y, const unsigned char *text, int limit,
    int index, const unsigned char *remap, const GraphClipRect *clip, GraphBitmap *dest);
}

extern "C" void __fastcall Progress_DrawRow(const char *text) {
    int i;
    int row = g_progressRow;
    char line[50];
    strncpy(line, text, sizeof(line));
    (void)strlen(text);
    int y = 96 + row * 12;
    Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, 32, y, 400, 12, 0);
    for (i = 0; line[i]; ++i) {
        unsigned char glyph[2];
        glyph[0] = line[i];
        glyph[1] = 0;
        provisional_sub_5a900(32 + i * 8, y, glyph, 400, 0, g_paletteRemaps, 0, 0);
    }
    BackBuffer_Present();
    if (g_progressRow == 17) {
        GraphBitmap *temp = static_cast<GraphBitmap *>(Game_Allocate(sizeof(GraphBitmap)));
        Graph_InitBitmap(temp, 400, 216, 0);
        if (temp) {
            Graph_BlitBitmap(temp, 0, 0, 0, 0, Graph_GetDrawBitmap(), 32, 108, 400, 204);
            Graph_BlitBitmap(Graph_GetDrawBitmap(), 0, 0, 32, 96, temp, 0, 0, 400, 204);
            Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, 32, 300, 400, 12, 0);
            BackBuffer_Present();
            Graph_FreeBitmap(temp);
            Game_FreeSlot(&temp);
        }
    } else {
        ++g_progressRow;
    }
}
