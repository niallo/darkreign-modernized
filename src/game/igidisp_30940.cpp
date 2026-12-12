extern "C" unsigned char g_paletteRgb555[0x8000];
// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x30940, 0x30b2e) (494 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Igidisp.c (lines 5083 and 5092).
// Queue symbol: sub_30940; semantic name: Igidisp_DrawTerrainOverlay
// (original symbol name unresolved).

#include <stdio.h>
#include "graph_draw.h"
#include "map_element.h"
#include "retail_strings.h"

extern "C" {
extern int g_mapViewTileX;                  // RVA 0x1d3df8
extern int g_mapViewTileY;                  // RVA 0x1d3dfc
extern int g_mapViewRemainderX;             // RVA 0x1d3e00
extern int g_mapViewRemainderY;             // RVA 0x1d3e04
extern int g_mapWidth;                      // RVA 0x1e5a7c
extern int g_mapHeight;                     // RVA 0x1e5a80
extern const GraphClipRect *g_graphWorldClip; // RVA 0x1f4440
extern unsigned char g_paletteRemaps[];     // RVA 0x36a000
  // RVA 0x397d00
 // RVA 0x39011f
       // RVA 0x3904e0

// Externally bound retail .data strings from Igidisp.c:
extern const char g_igiTerrainOverlayFirstPath[];  // RVA 0x1d134c (retail_source_path_001d134c)
extern const char g_igiTerrainOverlaySecondPath[]; // RVA 0x1d1370 (retail_source_path_001d1370)
extern const char g_igiTerrainIndexFormat[];       // RVA 0x1d1394 ("%d")

int __fastcall SearchViewport_GetColumns(); // RVA 0x3d040
int __fastcall SearchViewport_GetRows();    // RVA 0x3d050
int __fastcall Font_MeasureText(const char *text, int fontIndex); // RVA 0x5a6b0
void __fastcall provisional_sub_5a900(int x, int y, const unsigned char *text, int limit,
                              int fontIndex, const unsigned char *paletteRemap,
                              const GraphClipRect *clip, GraphBitmap *dest); // RVA 0x5a900
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line); // RVA 0x6c9c0
void __fastcall provisional_rectangle(GraphBitmap *bitmap, const GraphClipRect *clip,
                                      GraphDirtyGrid *dirty, int x, int y,
                                      int width, int height, int color); // RVA 0x9d1d0
}

extern "C" void __fastcall Igidisp_DrawTerrainOverlay() {
    GraphBitmap *bitmap = Graph_GetDrawBitmap();
    char label[32];

    for (int row = 0; row <= SearchViewport_GetRows(); ++row) {
        for (int column = 0; column <= SearchViewport_GetColumns(); ++column) {
            int mapX = g_mapViewTileX + column;
            int mapY = g_mapViewTileY + row;
            int screenX = column * 24 - g_mapViewRemainderX - 12;
            int screenY = row * 24 - g_mapViewRemainderY + 20;

            if (mapX < 0 || mapX >= g_mapWidth || mapY < 0 || mapY >= g_mapHeight)
                continue;

            int terrainType = (unsigned short)((Line_MapElementAt(
                mapX, mapY,
                DR_STR(g_igiTerrainOverlayFirstPath, "D:\\Dev\\Projects\\DarkReign\\Igidisp.c"),
                5083)->words[6] & 0x3e0) >> 5);

            int color;
            switch (terrainType) {
            case 2:
                color = g_paletteRgb555[0x3e0];
                break;
            case 3:
                color = g_paletteRgb555[0x7c00];
                break;
            case 5:
                color = g_paletteRgb555[0x1f];
                break;
            case 31:
                if (Line_MapElementAt(
                        mapX, mapY,
                        DR_STR(g_igiTerrainOverlaySecondPath, "D:\\Dev\\Projects\\DarkReign\\Igidisp.c"),
                        5092)->words[2] & 0xf) {
                    continue;
                }
                color = g_paletteRgb555[0x3e0];
                break;
            default:
                color = 0;
                break;
            }

            sprintf(label, DR_STR(g_igiTerrainIndexFormat, "%d"), terrainType);
            provisional_sub_5a900(screenX + 12 - Font_MeasureText(label, 1) / 2,
                          screenY + 4, (const unsigned char *)label, 0, 1,
                          g_paletteRemaps, g_graphWorldClip, 0);
            provisional_rectangle(bitmap, g_graphWorldClip, 0,
                                  screenX, screenY, 24, 24, color);
        }
    }
}
