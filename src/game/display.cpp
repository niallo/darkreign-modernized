#include "terrain_cache.h"
#include "graph.h"
#include "game_error.h"

extern "C" {
GraphBitmap g_terrainBitmap;

extern const char g_displayInitFile[] = "D:\\Dev\\Projects\\DarkReign\\Display.c";
extern const char g_displayInitFormat[] = "Unable to initialise video mode";
extern const char g_displayTerrainFile[] = "D:\\Dev\\Projects\\DarkReign\\Display.c";
extern const char g_displayTerrainFormat[] = "Unable to create terrain buffer";
}

extern "C" void __fastcall Display_Initialize() {
    if (!Graph_Initialize()) {
        g_errorFile = g_displayInitFile;
        g_errorLine = 34;
        Game_Error(4, g_displayInitFormat);
    }
}

extern "C" void __fastcall Display_Shutdown() {
    Graph_Shutdown();
}

extern "C" void __fastcall Display_CreateTerrainBuffer() {
    if (!Graph_InitBitmap(&g_terrainBitmap, TerrainCache::Pixels, TerrainCache::Pixels, 0)) {
        g_errorFile = g_displayTerrainFile;
        g_errorLine = 51;
        Game_Error(4, g_displayTerrainFormat);
    }
}

extern "C" void __fastcall Display_FreeTerrainBuffer() {
    Graph_FreeBitmap(&g_terrainBitmap);
}
