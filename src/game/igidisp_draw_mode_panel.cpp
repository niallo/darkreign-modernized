// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// RVA [0x30c40, 0x3117c) (1340 bytes), queue symbol @IgiDisp_DrawModePanel@4.
// Source unit: D:\Dev\Projects\DarkReign\Igidisp.c (line 5297).
// Profile: vc42-squad.
// Draws the active right-hand MFD mode panel (cases 1..6: main/minimap,
// orders, trails, build/construction, communications, and options/system),
// reporting a fatal error on an unknown mode index.

#include "graph_blit.h"
#include "retail_strings.h"

struct BitmapInput {
    const char *name;
    unsigned short width;
    unsigned short height;
    unsigned flags;
};

struct IgiZoneRect {
    int id;
    int secondId;
    int type;
    unsigned short x1;
    unsigned short y1;
#ifdef DR_PORT_LP64
    unsigned char raw[136 - 0x10];
#else
    unsigned char raw[0x74 - 0x10];
#endif
};

extern "C" {
extern const char *g_errorFile;                 // RVA 0x318ac4
extern int g_errorLine;                         // RVA 0x318ac8
extern int g_singleByteText;                    // RVA 0x32bfe0
extern GraphBitmap g_igiInterfaceBitmaps[29];   // RVA 0x33f4b0
extern BitmapInput provisional_bitmapInputs[29];       // RVA 0x1d076c
extern const char *g_igiTextEntries[48];        // RVA 0x343bf0
extern IgiZoneRect zones[98];                   // RVA 0x343dac
extern unsigned char g_igiOrdersTab;            // RVA 0x347168
extern unsigned char g_igiTrailsTab;            // RVA 0x347293
extern unsigned char g_paletteRemaps[4][256];   // RVA 0x36a000

// Externally bound retail .data strings from Igidisp.c:
extern const char g_igiDispSourcePath[];        // RVA 0x1d1398 ("D:\\Dev\\Projects\\DarkReign\\Igidisp.c")
extern const char g_igiUnknownMfdModeFormat[];  // RVA 0x1d13bc ("Unknown mfd mode [%d]")

void __cdecl Game_Error(int level, const char *fmt, ...); // RVA 0x809b0
void __fastcall Graph_FillBitmapRect(GraphBitmap *dest, const GraphClipRect *clip,
                                     GraphDirtyGrid *dirtyGrid, int x, int y,
                                     int width, int height, int color); // RVA 0x9d010
void __fastcall Igidisp_DrawInterfaceBitmap(int bitmapIndex, int x, int y); // RVA 0x289f0
void __fastcall Igidisp_DrawBasicAdvancedTabs(int activeTab); // RVA 0x30b90
int __fastcall Font_MeasureText(const char *text, int fontIndex); // RVA 0x5a6b0
void __fastcall provisional_sub_5a900(int x, int y, const char *text, int limit,
                              int fontIndex, const unsigned char *paletteRemap,
                              const GraphClipRect *clip, GraphBitmap *dest); // RVA 0x5a900
int __fastcall Font_GetHeight(int fontIndex); // RVA 0x5abf0
}

static inline void DrawPanelBackground(void) {
    Graph_BlitBitmap(
        Graph_GetDrawBitmap(),
        0,
        0,
        448,
        64,
        &g_igiInterfaceBitmaps[7],
        0,
        0,
        provisional_bitmapInputs[7].width,
        provisional_bitmapInputs[7].height);
}

static inline void DrawSectionHeader(int y, const char *label) {
    int x = 639 - provisional_bitmapInputs[8].width;
    Igidisp_DrawInterfaceBitmap(8, x, y);
    provisional_sub_5a900(x + 5, y - 3, label, 0, 1, g_paletteRemaps[2], 0, 0);
}

extern "C" void __fastcall IgiDisp_DrawModePanel(int mode) {
    switch (mode) {
    case 1:
        Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, 448, 64, 192, 250, 0);
        Graph_BlitBitmap(
            Graph_GetDrawBitmap(),
            0,
            0,
            448,
            314,
            &g_igiInterfaceBitmaps[15],
            0,
            0,
            provisional_bitmapInputs[15].width,
            provisional_bitmapInputs[15].height);
        break;

    case 2:
        DrawPanelBackground();
        Igidisp_DrawBasicAdvancedTabs(g_igiOrdersTab);
        DrawSectionHeader(100, g_igiTextEntries[11]);
        DrawSectionHeader(172, g_igiTextEntries[12]);
        if (g_igiOrdersTab) {
            provisional_sub_5a900(475, 246, g_igiTextEntries[41], 0, 1, g_paletteRemaps[0], 0, 0);
            provisional_sub_5a900(g_singleByteText ? 490 : 475, 265, g_igiTextEntries[42], 0, 1, g_paletteRemaps[0], 0, 0);
            provisional_sub_5a900(g_singleByteText ? 486 : 487, 278, g_igiTextEntries[43], 0, 1, g_paletteRemaps[0], 0, 0);
            provisional_sub_5a900(476, 298, g_igiTextEntries[44], 0, 1, g_paletteRemaps[0], 0, 0);
        }
        break;

    case 3:
        DrawPanelBackground();
        Igidisp_DrawBasicAdvancedTabs(g_igiTrailsTab);
        if (g_igiTrailsTab) {
            int titleY = zones[0x3f].y1 - Font_GetHeight(1) - 2;
            int titleX = 544 - Font_MeasureText(g_igiTextEntries[5], 0) / 2;
            provisional_sub_5a900(titleX, titleY, g_igiTextEntries[5], 0, 0, g_paletteRemaps[0], 0, 0);
            provisional_sub_5a900(
                zones[0x41].x1,
                zones[0x41].y1 - Font_GetHeight(0) - 2,
                g_igiTextEntries[6],
                0,
                1,
                g_paletteRemaps[0],
                0,
                0);
            provisional_sub_5a900(
                zones[0x42].x1,
                zones[0x42].y1 - Font_GetHeight(0) - 2,
                g_igiTextEntries[7],
                0,
                1,
                g_paletteRemaps[0],
                0,
                0);
        }
        break;

    case 4:
        DrawPanelBackground();
        Graph_BlitBitmap(
            Graph_GetDrawBitmap(),
            0,
            0,
            448,
            74,
            &g_igiInterfaceBitmaps[24],
            0,
            0,
            provisional_bitmapInputs[24].width,
            provisional_bitmapInputs[24].height);
        Graph_BlitBitmap(
            Graph_GetDrawBitmap(),
            0,
            0,
            464,
            221,
            &g_igiInterfaceBitmaps[23],
            0,
            0,
            provisional_bitmapInputs[23].width,
            provisional_bitmapInputs[23].height);
        DrawSectionHeader(76, g_igiTextEntries[8]);
        break;

    case 5:
        DrawPanelBackground();
        Graph_BlitBitmap(
            Graph_GetDrawBitmap(),
            0,
            0,
            474,
            105,
            &g_igiInterfaceBitmaps[28],
            0,
            0,
            provisional_bitmapInputs[28].width,
            provisional_bitmapInputs[28].height);
        DrawSectionHeader(81, g_igiTextEntries[10]);
        break;

    case 6:
        DrawPanelBackground();
        DrawSectionHeader(83, g_igiTextEntries[13]);
        DrawSectionHeader(228, g_igiTextEntries[14]);
        break;

    default:
        g_errorFile = DR_STR(g_igiDispSourcePath, "D:\\Dev\\Projects\\DarkReign\\Igidisp.c");
        g_errorLine = 5297;
        Game_Error(4, DR_STR(g_igiUnknownMfdModeFormat, "Unknown mfd mode [%d]"), mode);
        break;
    }
}
