#include "game_error.h"
#include "graph_fill.h"

struct MinimapBounds {
    unsigned short x, y, width, height;
};

extern "C" {
extern int g_mapWidth, g_mapHeight;
extern GraphBitmap g_overviewTerrain, g_overviewBitmap;
extern MinimapBounds minimapBounds;
extern GraphClipRect minimapClip;
extern int minimapOffsetX, minimapOffsetY;
extern const char retail_source_path_001d10a8[], retail_source_path_001d10e4[];
extern const char terrainBufferError[], overlayBufferError[];
int __fastcall provisional_sub_add0(int x, int y);
}

extern "C" void __fastcall Minimap_Initialize() {
    if (!Graph_InitBitmap(&g_overviewTerrain, g_mapWidth, g_mapHeight, 0)) {
        g_errorFile = retail_source_path_001d10a8;
        g_errorLine = 2395;
        Game_Error(3, terrainBufferError);
    }
    if (!Graph_InitBitmap(&g_overviewBitmap, g_mapWidth, g_mapHeight, 0)) {
        g_errorFile = retail_source_path_001d10e4;
        g_errorLine = 2400;
        Game_Error(3, overlayBufferError);
    }

    minimapBounds.width = g_mapWidth < 130 ? g_mapWidth : 130;
    minimapBounds.height = g_mapHeight < 127 ? g_mapHeight : 127;
    minimapBounds.x = 453 + (130 - minimapBounds.width) / 2;
    minimapBounds.y = 348 + (127 - minimapBounds.height) / 2;
    minimapClip.x = minimapBounds.x;
    minimapClip.y = minimapBounds.y;
    minimapClip.width = minimapBounds.width;
    minimapClip.height = minimapBounds.height;
    minimapOffsetX = 0;
    minimapOffsetY = 0;

    int x, y;
    for (x = 0; x < g_mapWidth; ++x) {
        for (y = 0; y < g_mapHeight; ++y) {
            g_overviewTerrain.pixels[y * g_mapWidth + x] = (unsigned char)provisional_sub_add0(x, y);
        }
    }
    Graph_FillBitmap(&g_overviewBitmap, 0, 0, 0);
}
