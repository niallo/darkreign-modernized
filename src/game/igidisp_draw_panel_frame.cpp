#include "game_report.h"
#include "graph_blit.h"
#include "retail_strings.h"
#include "sdl_video.h"

extern "C" {
void __fastcall Graph_FillBitmapRect(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *grid, int x, int y, int width, int height, int color);
void __fastcall Graph_RemapBitmapRect(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *grid, int x, int y, int width, int height, const unsigned char *remap);

extern const char retail_source_path_001d0b48[];
extern const char g_igidispUnknownIbbType[];
extern GraphBitmap g_igidispPanelBackgroundBitmap;
extern GraphBitmap g_igidispPanelBorderBitmap;
extern unsigned char g_paletteRemaps[25 * 256];
}

/*
 * Igidisp_DrawPanelFrame (D:\Dev\Projects\DarkReign\Igidisp.c)
 * Retail RVA 0x29770, size 553 bytes.
 */
extern "C" void __fastcall Igidisp_DrawPanelFrame(int x1, int y1, int x2, int y2, int backgroundType) {
    int width = x2 - x1;
    int height = y2 - y1;
    int innerX = x1 + 3;
    int innerY = y1 + 3;
    int innerWidth = width - 6;
    int innerHeight = height - 6;
    if (backgroundType != 0)
        dr_sdl_video_world_panel(innerX, innerY, x2 - 3, y2 - 3);

    switch (backgroundType) {
    case 0:
        break;
    case 1:
        Graph_RemapBitmapRect(Graph_GetDrawBitmap(), 0, 0, innerX, innerY, innerWidth, innerHeight,
            g_paletteRemaps + 11 * 256);
        break;
    case 2:
        Graph_BlitBitmap(Graph_GetDrawBitmap(), 0, 0, innerX, innerY, &g_igidispPanelBackgroundBitmap,
            0, 0, innerWidth, innerHeight);
        break;
    case 3:
        Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, innerX, innerY, innerWidth, innerHeight, 0);
        break;
    default:
        g_reportFile = DR_STR(retail_source_path_001d0b48, "D:\\Dev\\Projects\\DarkReign\\Igidisp.c");
        g_reportLine = 956;
        Game_Report(2, DR_STR(g_igidispUnknownIbbType, "Unknown IBB type"));
        break;
    }

    int offset;
    for (offset = 24; offset < width - 24; offset += 24) {
        Graph_BlitTransparent(Graph_GetDrawBitmap(), 0, 0, x1 + offset, y1,
            &g_igidispPanelBorderBitmap, 0, 96, 24, 24);
        Graph_BlitTransparent(Graph_GetDrawBitmap(), 0, 0, x1 + offset, y2 - 24,
            &g_igidispPanelBorderBitmap, 0, 168, 24, 24);
    }

    for (offset = 24; offset < height - 24; offset += 24) {
        Graph_BlitTransparent(Graph_GetDrawBitmap(), 0, 0, x1, y1 + offset,
            &g_igidispPanelBorderBitmap, 0, 120, 24, 24);
        Graph_BlitTransparent(Graph_GetDrawBitmap(), 0, 0, x2 - 24, y1 + offset,
            &g_igidispPanelBorderBitmap, 0, 144, 24, 24);
    }

    Graph_BlitTransparent(Graph_GetDrawBitmap(), 0, 0, x1, y1,
        &g_igidispPanelBorderBitmap, 0, 0, 24, 24);
    Graph_BlitTransparent(Graph_GetDrawBitmap(), 0, 0, x2 - 24, y1,
        &g_igidispPanelBorderBitmap, 0, 24, 24, 24);
    Graph_BlitTransparent(Graph_GetDrawBitmap(), 0, 0, x1, y2 - 24,
        &g_igidispPanelBorderBitmap, 0, 48, 24, 24);
    Graph_BlitTransparent(Graph_GetDrawBitmap(), 0, 0, x2 - 24, y2 - 24,
        &g_igidispPanelBorderBitmap, 0, 72, 24, 24);
}
