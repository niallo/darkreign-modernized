#include "graph_blit.h"
#include "key_event.h"
#include <string.h>

extern "C" {
extern char g_consoleInput[200];
extern int g_consoleInputLen;
extern int g_progressRow;
extern char g_consolePrompt[];
extern unsigned char g_paletteRemaps[];

int __fastcall Engine_PumpMessages();
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_FreeSlot(void *slot);
void __fastcall BackBuffer_Present();
void __fastcall Graph_FillBitmapRect(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *grid, int x, int y, int width, int height, int color);
void __fastcall provisional_sub_5a900(int x, int y, const unsigned char *text, int limit,
    int index, const unsigned char *remap, const GraphClipRect *clip, GraphBitmap *dest);
}

static inline void drawConsoleInputLine(int showCursor) {
    int i;
    int row = g_progressRow;
    char line[50];
    strcpy(line, g_consolePrompt);
    strncat(line, g_consoleInput, sizeof(line) - strlen(g_consolePrompt));
    if (strlen(g_consoleInput) < sizeof(line) && showCursor) {
        strcat(line, "#");
    }
    int y = 96 + row * 12;
    Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, 32, y, 400, 12, 0);
    for (i = 0; line[i]; ++i) {
        unsigned char glyph[2];
        glyph[0] = static_cast<unsigned char>(line[i]);
        glyph[1] = 0;
        provisional_sub_5a900(32 + i * 8, y, glyph, 400, 0, g_paletteRemaps, 0, 0);
    }
    BackBuffer_Present();
}

extern "C" void __fastcall provisional_sub_95380() {
    g_consoleInputLen = 0;
    g_consoleInput[0] = '\0';
    drawConsoleInputLine(1);

    unsigned char ch;
    do {
        ch = 0;
        do {
            Engine_PumpMessages();
            KeyEvent evt;
            if (Key_PeekEvent(&evt)) {
                Key_PopEvent(&evt);
                ch = evt.ascii;
            }
        } while (ch == 0);

        if (ch >= 32 && ch <= 126) {
            if (g_consoleInputLen < 198) {
                g_consoleInput[g_consoleInputLen++] = static_cast<char>(ch);
                g_consoleInput[g_consoleInputLen] = '\0';
                drawConsoleInputLine(1);
            }
        } else if (ch == 8) {
            if (g_consoleInputLen > 0) {
                g_consoleInput[--g_consoleInputLen] = '\0';
                drawConsoleInputLine(1);
            }
        }
    } while (ch != 13);

    drawConsoleInputLine(0);
    g_consoleInputLen = 0;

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
