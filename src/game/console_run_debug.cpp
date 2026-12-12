// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x95b80, 0x961db) (1627 bytes).
// Queue symbol: provisional_sub_95b80
// Semantic name: @Console_RunDebugLoop@0

#include "graph_draw.h"
#include "key_event.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern "C" {
extern char g_consoleInput[];
extern int g_consoleInputLen;
extern char g_consoleToken[];
extern int g_progressRow;
extern char g_consolePrompt[];
extern unsigned char g_paletteRemaps[];

int __fastcall Engine_PumpMessages();
void __fastcall BackBuffer_Present();
void __fastcall Graph_FillBitmapRect(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *grid, int x, int y, int width, int height, int color);
void __fastcall provisional_rectangle(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *grid, int x, int y, int width, int height, int color);
void __fastcall provisional_sub_5a900(int x, int y, const unsigned char *text, int limit,
    int index, const unsigned char *remap, const GraphClipRect *clip, GraphBitmap *dest);
void __fastcall Credits_RunSequence();
void __fastcall provisional_sub_95380();
void __fastcall Console_NextToken();
int __fastcall Console_IsNumber();
void __fastcall Console_ScrollUp();
void __fastcall Console_DrawLine(const char *text, int row, int includePrompt, int showCursor);
}

static inline void Console_AdvanceRow() {
    if (g_progressRow == 17) {
        Console_ScrollUp();
    } else {
        ++g_progressRow;
    }
}

static inline void Console_PrintRow(const char *text) {
    Console_DrawLine(text, g_progressRow, 0, 0);
    Console_AdvanceRow();
}

static inline void Console_PrintRowDirect(const char *text) {
    char line[50];
    unsigned char glyph[2];
    int row = g_progressRow;
    strncpy(line, text, sizeof(line));
    (void)strlen(text);
    int y = 96 + row * 12;
    Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, 32, y, 400, 12, 0);
    for (int i = 0; line[i]; ++i) {
        glyph[0] = static_cast<unsigned char>(line[i]);
        glyph[1] = 0;
        provisional_sub_5a900(32 + i * 8, y, glyph, 400, 0, g_paletteRemaps, 0, 0);
    }
    BackBuffer_Present();
    Console_AdvanceRow();
}

static inline int Console_IsTokenNumberInline() {
    if (g_consoleToken[0] == '\0') {
        return 0;
    }
    int i = 0;
    while (g_consoleToken[i] != '\0') {
        unsigned char ch = static_cast<unsigned char>(g_consoleToken[i++]);
        if ((ch < '0' || ch > '9') && ch != '-') {
            return 0;
        }
    }
    return 1;
}

extern "C" void __fastcall Console_RunDebugLoop() {
    int exitRequested = 0;
    KeyEvent ev;

    g_progressRow = 0;

    for (int row = 0; row < 18; ++row) {
        Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, 32, 96 + row * 12, 400, 12, 0);
    }
    provisional_rectangle(Graph_GetDrawBitmap(), 0, 0, 31, 95, 402, 218, 10);

    strncpy(g_consolePrompt, "> ", 10);
    Console_PrintRow("Debug Console");
    Console_PrintRow("Type exit to exit");

    strncpy(g_consolePrompt, "Console> ", 10);
    Console_PrintRow("");

    do {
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

            if (ch >= 0x20 && ch <= 0x7e) {
                if (g_consoleInputLen < 198) {
                    g_consoleInput[g_consoleInputLen++] = static_cast<char>(ch);
                    g_consoleInput[g_consoleInputLen] = '\0';
                    Console_DrawLine(g_consoleInput, g_progressRow, 1, 1);
                }
            } else if (ch == '\b') {
                if (g_consoleInputLen > 0) {
                    g_consoleInput[--g_consoleInputLen] = '\0';
                    Console_DrawLine(g_consoleInput, g_progressRow, 1, 1);
                }
            }
        } while (ch != '\r');

        Console_DrawLine(g_consoleInput, g_progressRow, 1, 0);
        g_consoleInputLen = 0;
        Console_AdvanceRow();

        Console_NextToken();

        if (strcmp(g_consoleToken, "ai") == 0) {
            Credits_RunSequence();
            strncpy(g_consolePrompt, "Console> ", 10);
            Console_PrintRow("");
        } else if (strcmp(g_consoleToken, "test") == 0) {
            int testDone = 0;
            char formatted[200];

            strncpy(g_consolePrompt, "Test> ", 10);
            do {
                Console_PrintRow("");
                provisional_sub_95380();
                Console_NextToken();
                while (g_consoleToken[0] != '\0') {
                    if (Console_IsTokenNumberInline()) {
                        sprintf(formatted, "NUM:[%d]", atoi(g_consoleToken));
                        Console_PrintRow(formatted);
                    }
                    if (g_consoleToken[0] != '\0' && !Console_IsNumber()) {
                        sprintf(formatted, "STR:[%s]", g_consoleToken);
                        Console_PrintRow(formatted);
                        if (strcmp(g_consoleToken, "exit") == 0) {
                            testDone = 1;
                        }
                    }
                    Console_NextToken();
                }
            } while (!testDone);

            strncpy(g_consolePrompt, "Console> ", 10);
            Console_PrintRowDirect("");
        } else if (strcmp(g_consoleToken, "exit") == 0 || strcmp(g_consoleToken, "bye") == 0) {
            exitRequested = 1;
        } else if (strcmp(g_consoleToken, "") != 0) {
            Console_PrintRowDirect("Command not recognised");
            Console_PrintRowDirect("");
        }
    } while (!exitRequested);
}
