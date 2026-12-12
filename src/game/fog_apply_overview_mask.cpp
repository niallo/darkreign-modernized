// Fog.c overview map visibility mask applier at RVA 0x19bb0 ([0x19bb0, 0x19c6b), 187 bytes).
// Queue symbol: @Fog_ApplyOverviewMask@12 (semantic alias already bound at RVA 0x19bb0).
// Retail ABI verified from caller at RVA 0x2c006 (passes &overviewBitmap in ECX,
// shade level 0x10 in EDX, and view team on stack; callee exits with RET 4):
// void __fastcall Fog_ApplyOverviewMask(GraphBitmap *mapBitmap, int shadeLevel, int team).
//
// Validates mapBitmap, its pixel buffer, and that its dimensions match g_mapWidth x g_mapHeight
// (Fog.c lines 1125-1128), then applies the team's visibility plane via Raster_ApplyVisibility
// using the 256-byte shade row at g_paletteShadeTable + (shadeLevel << 8).

#include "graph.h"
#include "retail_strings.h"

extern "C" {
extern unsigned char *g_paletteShadeTable;     // RVA 0x1c2e7c
extern int g_mapWidth;                         // RVA 0x1e5a7c (mapsizex)
extern int g_mapHeight;                        // RVA 0x1e5a80 (mapsizey)
extern unsigned short **g_teamVisibleTiles[9]; // RVA 0x3425c0

extern const char g_fogOverviewBitmapCondition[]; // RVA 0x1cdf54: "mapbitmap"
extern const char g_fogOverviewBitmapFile[];      // RVA 0x1cdf60: "D:\\Dev\\Projects\\DarkReign\\Fog.c"
extern const char g_fogOverviewPixelsCondition[]; // RVA 0x1cdf80: "mapbitmap->data"
extern const char g_fogOverviewPixelsFile[];      // RVA 0x1cdf90: "D:\\Dev\\Projects\\DarkReign\\Fog.c"
extern const char g_fogOverviewWidthCondition[];  // RVA 0x1cdfb0: "mapbitmap->x_size == mapsizex"
extern const char g_fogOverviewWidthFile[];       // RVA 0x1cdfd0: "D:\\Dev\\Projects\\DarkReign\\Fog.c"
extern const char g_fogOverviewHeightCondition[]; // RVA 0x1cdff0: "mapbitmap->y_size == mapsizey"
extern const char g_fogOverviewHeightFile[];      // RVA 0x1ce010: "D:\\Dev\\Projects\\DarkReign\\Fog.c"

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __cdecl Raster_ApplyVisibility(unsigned char *dest, int stride, int x, int y, int width, int height,
    const unsigned short *seeing, int seeingPitch, const unsigned char *shades);

void __fastcall Fog_ApplyOverviewMask(GraphBitmap *mapBitmap, int shadeLevel, int team) {
    if (!mapBitmap)
        DR_ASSERT_FILE_AT(1125, g_fogOverviewBitmapFile, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
            g_fogOverviewBitmapCondition, "mapbitmap");
    if (!mapBitmap->pixels)
        DR_ASSERT_FILE_AT(1126, g_fogOverviewPixelsFile, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
            g_fogOverviewPixelsCondition, "mapbitmap->data");
    if (mapBitmap->width != g_mapWidth)
        DR_ASSERT_FILE_AT(1127, g_fogOverviewWidthFile, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
            g_fogOverviewWidthCondition, "mapbitmap->x_size == mapsizex");
    if (mapBitmap->height != g_mapHeight)
        DR_ASSERT_FILE_AT(1128, g_fogOverviewHeightFile, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
            g_fogOverviewHeightCondition, "mapbitmap->y_size == mapsizey");

    Raster_ApplyVisibility(
        mapBitmap->pixels,
        mapBitmap->width,
        0,
        0,
        mapBitmap->width,
        mapBitmap->height,
        g_teamVisibleTiles[team][0],
        g_mapWidth * 2,
        g_paletteShadeTable + (shadeLevel << 8));
}
}
