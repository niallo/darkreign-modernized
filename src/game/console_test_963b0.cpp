#include "graph_blit.h"
#include "key_event.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern "C" {
extern int g_progressRow;
extern unsigned char g_paletteRemaps[];
extern char g_consoleInput[];
extern int g_consoleInputLen;
extern char g_consoleToken[];
extern char g_consolePrompt[];

void __fastcall BackBuffer_Present();
void __fastcall Graph_FillBitmapRect(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *grid, int x, int y, int width, int height, int color);
void __fastcall provisional_sub_5a900(int x, int y, const unsigned char *text, int limit,
    int index, const unsigned char *remap, const GraphClipRect *clip, GraphBitmap *dest);
int __fastcall Engine_PumpMessages();
void __fastcall Console_ScrollUp();
void __fastcall Console_DrawLine(const char *text, int row, int includePrompt, int showCursor);
void __fastcall Console_NextToken();
}

static inline void Console_PrintLine(const char *text) {
    int i;
    int row = g_progressRow;
    char line[50];
    strncpy(line, text, sizeof(line));
    (void)strlen(text);
    int y = 96 + row * 12;
    Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, 32, y, 400, 12, 0);
    for (i = 0; line[i]; ++i) {
        unsigned char glyph[2];
        glyph[0] = (unsigned char)line[i];
        glyph[1] = 0;
        provisional_sub_5a900(32 + i * 8, y, glyph, 400, 0, g_paletteRemaps, 0, 0);
    }
    BackBuffer_Present();
    if (g_progressRow == 17) {
        Console_ScrollUp();
    } else {
        ++g_progressRow;
    }
}

static inline int Console_IsNumber(const char *token) {
    if (token[0] == '\0') {
        return 0;
    }
    int i = 0;
    while (token[i] != '\0') {
        unsigned char ch = (unsigned char)token[i++];
        if ((ch < '0' || ch > '9') && ch != '-') {
            return 0;
        }
    }
    return 1;
}

extern "C" void __fastcall provisional_sub_963b0() {
    int done = 0;
    KeyEvent ev;
    char formatted[200];

    strncpy(g_consolePrompt, "Test> ", 10);

    do {
        Console_PrintLine("");
        g_consoleInputLen = 0;
        g_consoleInput[0] = '\0';
        Console_DrawLine(g_consoleInput, g_progressRow, 1, 1);

        unsigned char ch;
        do {
            ch = 0;
            do {
                Engine_PumpMessages();
                if (Key_PeekEvent(&ev)) {
                    Key_PopEvent(&ev);
                    ch = ev.ascii;
                }
            } while (ch == 0);

            if (ch >= 0x20 && ch <= 0x7e && g_consoleInputLen < 198) {
                g_consoleInput[g_consoleInputLen++] = (char)ch;
                g_consoleInput[g_consoleInputLen] = '\0';
                Console_DrawLine(g_consoleInput, g_progressRow, 1, 1);
            } else if (ch == '\b' && g_consoleInputLen > 0) {
                g_consoleInput[--g_consoleInputLen] = '\0';
                Console_DrawLine(g_consoleInput, g_progressRow, 1, 1);
            }
        } while (ch != '\r');

        Console_DrawLine(g_consoleInput, g_progressRow, 1, 0);
        g_consoleInputLen = 0;
        if (g_progressRow == 17) {
            Console_ScrollUp();
        } else {
            ++g_progressRow;
        }

        Console_NextToken();
        while (g_consoleToken[0] != '\0') {
            if (Console_IsNumber(g_consoleToken)) {
                sprintf(formatted, "NUM:[%d]", atoi(g_consoleToken));
                Console_PrintLine(formatted);
            }
            if (g_consoleToken[0] != '\0' && !Console_IsNumber(g_consoleToken)) {
                sprintf(formatted, "STR:[%s]", g_consoleToken);
                Console_PrintLine(formatted);
                if (strcmp(g_consoleToken, "exit") == 0) {
                    done = 1;
                }
            }
            Console_NextToken();
        }
    } while (!done);
}
