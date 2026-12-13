// Fog.c viewport visibility mask builder at RVA 0x19600 ([0x19600, 0x19ba4), 1444 bytes).
// Queue symbol: provisional_sub_19600 (suggested @Fog_InitVisibilityTables@0).
// Retail ABI verified from entry [ecx*4 + g_teamHighVisibilityTiles] / [ecx*4 + g_teamVisibleTiles]
// and caller at RVA 0x1951f (which passes team in ECX): void __fastcall Fog_BuildViewportMasks(int team).
//
// Builds the viewport vertex visibility state table (one more vertex than tiles)
// g_fogVertexState (RVA 0x342610) from g_teamVisibleTiles[team] and g_teamHighVisibilityTiles[team],
// pads out-of-map right/bottom edges by replicating the last in-bounds vertex, reveals ground
// units visible to g_viewTeam under high-altitude visibility, and encodes the 4 corners of each
// tile into base-3 fog-tile indices in g_fogTileMask (RVA 0x33f710).

#include "terrain_cache.h"
#include "retail_strings.h"
#include "unit_full.h"

static const int FOG_VIEWPORT_MAX_X = TerrainCache::Side; // HVAX
static const int FOG_VIEWPORT_MAX_Y = TerrainCache::Side; // HVAY

extern "C" {
extern unsigned char g_fogLowEnabled;                            // RVA 0x1c9ea4
extern int g_mapViewTileX;                                    // RVA 0x1d3df8
extern int g_mapViewTileY;                                    // RVA 0x1d3dfc
extern int g_mapWidth;                                           // RVA 0x1e5a7c
extern int g_mapHeight;                                          // RVA 0x1e5a80
unsigned char g_fogTileMask[FOG_VIEWPORT_MAX_Y][FOG_VIEWPORT_MAX_X] = {};         // RVA 0x33f710
extern unsigned short **g_teamVisibleTiles[9];                   // RVA 0x3425c0
extern unsigned short **g_teamHighVisibilityTiles[9];            // RVA 0x3425e4
unsigned char g_fogVertexState[FOG_VIEWPORT_MAX_Y + 1][FOG_VIEWPORT_MAX_X + 1] = {}; // RVA 0x342610
extern int g_viewTeam;                                           // RVA 0x34d664

void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740
int __fastcall SearchViewport_GetColumns(void);                                 // RVA 0x3d040
int __fastcall SearchViewport_GetRows(void);                                    // RVA 0x3d050
SquadMember *__fastcall Unit_AtTile(int moveLevel, int x, int y);               // RVA 0x6cc50

// Externally bound retail .data strings for Fog.c lines 934..1039.
extern const char g_fogAssertCond934[];  // RVA 0x1cdb3c
extern const char g_fogAssertFile934[];  // RVA 0x1cdb50
extern const char g_fogAssertCond935[];  // RVA 0x1cdb70
extern const char g_fogAssertFile935[];  // RVA 0x1cdb84
extern const char g_fogAssertCond939[];  // RVA 0x1cdba4
extern const char g_fogAssertFile939[];  // RVA 0x1cdbb8
extern const char g_fogAssertCond940[];  // RVA 0x1cdbd8
extern const char g_fogAssertFile940[];  // RVA 0x1cdbec
extern const char g_fogAssertCond951[];  // RVA 0x1cdc0c
extern const char g_fogAssertFile951[];  // RVA 0x1cdc20
extern const char g_fogAssertCond952[];  // RVA 0x1cdc40
extern const char g_fogAssertFile952[];  // RVA 0x1cdc54
extern const char g_fogAssertCond953[];  // RVA 0x1cdc74
extern const char g_fogAssertFile953[];  // RVA 0x1cdc8c
extern const char g_fogAssertCond964[];  // RVA 0x1cdcac
extern const char g_fogAssertFile964[];  // RVA 0x1cdcc0
extern const char g_fogAssertCond965[];  // RVA 0x1cdce0
extern const char g_fogAssertFile965[];  // RVA 0x1cdcf4
extern const char g_fogAssertCond966[];  // RVA 0x1cdd14
extern const char g_fogAssertFile966[];  // RVA 0x1cdd2c
extern const char g_fogAssertCond984[];  // RVA 0x1cdd4c
extern const char g_fogAssertFile984[];  // RVA 0x1cdd60
extern const char g_fogAssertCond985[];  // RVA 0x1cdd80
extern const char g_fogAssertFile985[];  // RVA 0x1cdd94
extern const char g_fogAssertCond989[];  // RVA 0x1cddb4
extern const char g_fogAssertFile989[];  // RVA 0x1cddc8
extern const char g_fogAssertCond990[];  // RVA 0x1cdde8
extern const char g_fogAssertFile990[];  // RVA 0x1cddfc
extern const char g_fogAssertCond1033[]; // RVA 0x1cde1c
extern const char g_fogAssertFile1033[]; // RVA 0x1cde30
extern const char g_fogAssertCond1034[]; // RVA 0x1cde50
extern const char g_fogAssertFile1034[]; // RVA 0x1cde64
extern const char g_fogAssertCond1035[]; // RVA 0x1cde84
extern const char g_fogAssertFile1035[]; // RVA 0x1cde9c
extern const char g_fogAssertCond1036[]; // RVA 0x1cdebc
extern const char g_fogAssertFile1036[]; // RVA 0x1cded4
extern const char g_fogAssertCond1038[]; // RVA 0x1cdef4
extern const char g_fogAssertFile1038[]; // RVA 0x1cdf04
extern const char g_fogAssertCond1039[]; // RVA 0x1cdf24
extern const char g_fogAssertFile1039[]; // RVA 0x1cdf34
}

static inline unsigned char Fog_ClassifyTileVisibility(int tileVisibility) {
    if (tileVisibility & 0x8000) {
        return (unsigned char)(tileVisibility <= 0x8000);
    }
    if (tileVisibility > 0 && g_fogLowEnabled) {
        return 0;
    }
    return 2;
}

extern "C" void __fastcall Fog_BuildViewportMasks(int team) {
    unsigned short **highVis = g_teamHighVisibilityTiles[team];
    unsigned short **vis = g_teamVisibleTiles[team];
    int viewCols = SearchViewport_GetColumns();
    int viewRows = SearchViewport_GetRows();

    int endXUnclamped = g_mapViewTileX + viewCols + 1;
    int endX;
    if (g_mapWidth <= endXUnclamped) {
        endX = g_mapWidth;
    } else {
        endX = endXUnclamped;
    }

    int endYUnclamped = g_mapViewTileY + viewRows + 1;
    int endY = g_mapHeight;
    if (endYUnclamped < endY) {
        endY = endYUnclamped;
    }

    int i = 0;
    int y;
    for (y = g_mapViewTileY; y < endY; ++y, ++i) {
        int j = 0;
        int x;
        for (x = g_mapViewTileX; x < endX; ++x, ++j) {
            if (!(x >= 0 && x < g_mapWidth)) {
                DR_ASSERT_FILE_AT(
                    934,
                    g_fogAssertFile934, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    g_fogAssertCond934, "x>=0 && x<mapsizex");
            }
            if (!(y >= 0 && y < g_mapHeight)) {
                DR_ASSERT_FILE_AT(
                    935,
                    g_fogAssertFile935, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    g_fogAssertCond935, "y>=0 && y<mapsizey");
            }
            int tileVis = vis[y][x];
            if (!(i >= 0 && i < FOG_VIEWPORT_MAX_Y + 1)) {
                DR_ASSERT_FILE_AT(
                    939,
                    g_fogAssertFile939, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    g_fogAssertCond939, "i>=0 && i<HVAY+1");
            }
            if (!(j >= 0 && j < FOG_VIEWPORT_MAX_X + 1)) {
                DR_ASSERT_FILE_AT(
                    940,
                    g_fogAssertFile940, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    g_fogAssertCond940, "j>=0 && j<HVAX+1");
            }
            g_fogVertexState[i][j] = Fog_ClassifyTileVisibility(tileVis);
        }

        for (; x < endXUnclamped; ++x, ++j) {
            if (!(i >= 0 && i < FOG_VIEWPORT_MAX_Y + 1)) {
                DR_ASSERT_FILE_AT(
                    951,
                    g_fogAssertFile951, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    g_fogAssertCond951, "i>=0 && i<HVAY+1");
            }
            if (!(j >= 0 && j < FOG_VIEWPORT_MAX_X + 1)) {
                DR_ASSERT_FILE_AT(
                    952,
                    g_fogAssertFile952, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    g_fogAssertCond952, "j>=0 && j<HVAX+1");
            }
            if (!(j - 1 >= 0 && j - 1 < FOG_VIEWPORT_MAX_X + 1)) {
                DR_ASSERT_FILE_AT(
                    953,
                    g_fogAssertFile953, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    g_fogAssertCond953, "j-1>=0 && j-1<HVAX+1");
            }
            g_fogVertexState[i][j] = g_fogVertexState[i][j - 1];
        }
    }

    for (; i <= viewRows; ++i) {
        for (int j = 0; j <= viewCols; ++j) {
            if (!(i >= 0 && i < FOG_VIEWPORT_MAX_Y + 1)) {
                DR_ASSERT_FILE_AT(
                    964,
                    g_fogAssertFile964, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    g_fogAssertCond964, "i>=0 && i<HVAY+1");
            }
            if (!(j >= 0 && j < FOG_VIEWPORT_MAX_X + 1)) {
                DR_ASSERT_FILE_AT(
                    965,
                    g_fogAssertFile965, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    g_fogAssertCond965, "j>=0 && j<HVAX+1");
            }
            if (!(i - 1 >= 0 && i - 1 < FOG_VIEWPORT_MAX_Y + 1)) {
                DR_ASSERT_FILE_AT(
                    966,
                    g_fogAssertFile966, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    g_fogAssertCond966, "i-1>=0 && i-1<HVAY+1");
            }
            g_fogVertexState[i][j] = g_fogVertexState[i - 1][j];
        }
    }

    for (i = 0, y = g_mapViewTileY; y < endY; ++y, ++i) {
        for (int j = 0, x = g_mapViewTileX; x < endX; ++x, ++j) {
            if (!(x >= 0 && x < g_mapWidth)) {
                DR_ASSERT_FILE_AT(
                    984,
                    g_fogAssertFile984, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    g_fogAssertCond984, "x>=0 && x<mapsizex");
            }
            if (!(y >= 0 && y < g_mapHeight)) {
                DR_ASSERT_FILE_AT(
                    985,
                    g_fogAssertFile985, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    g_fogAssertCond985, "y>=0 && y<mapsizey");
            }
            int highTileVis = highVis[y][x];
            if (!(i >= 0 && i < FOG_VIEWPORT_MAX_Y + 1)) {
                DR_ASSERT_FILE_AT(
                    989,
                    g_fogAssertFile989, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    g_fogAssertCond989, "i>=0 && i<HVAY+1");
            }
            if (!(j >= 0 && j < FOG_VIEWPORT_MAX_X + 1)) {
                DR_ASSERT_FILE_AT(
                    990,
                    g_fogAssertFile990, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    g_fogAssertCond990, "j>=0 && j<HVAX+1");
            }
            unsigned char highState = Fog_ClassifyTileVisibility(highTileVis);
            if (g_fogVertexState[i][j] != 0 && highState == 0) {
                SquadMember *unit = Unit_AtTile(0, x, y);
                if (unit && unit->visibleToTeam[g_viewTeam]) {
                    g_fogVertexState[i][j] = 0;
                    if (i > 0)
                        g_fogVertexState[i - 1][j] = 0;
                    if (i < viewRows)
                        g_fogVertexState[i + 1][j] = 0;
                    if (j > 0)
                        g_fogVertexState[i][j - 1] = 0;
                    if (j < viewCols)
                        g_fogVertexState[i][j + 1] = 0;
                }
            }
        }
    }

    for (i = 0; i < viewRows; ++i) {
        for (int j = 0; j < viewCols; ++j) {
            int cornerTL = g_fogVertexState[i][j];
            int cornerTR = g_fogVertexState[i][j + 1];
            int cornerBR = g_fogVertexState[i + 1][j + 1];
            int cornerBL = g_fogVertexState[i + 1][j];

            if (!(i >= 0 && i < FOG_VIEWPORT_MAX_X + 1)) {
                DR_ASSERT_FILE_AT(
                    1033,
                    g_fogAssertFile1033, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    g_fogAssertCond1033, "i>=0 && i<HVAX+1");
            }
            if (!(j >= 0 && j < FOG_VIEWPORT_MAX_Y + 1)) {
                DR_ASSERT_FILE_AT(
                    1034,
                    g_fogAssertFile1034, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    g_fogAssertCond1034, "j>=0 && j<HVAY+1");
            }
            if (!(i + 1 >= 0 && i + 1 < FOG_VIEWPORT_MAX_X + 1)) {
                DR_ASSERT_FILE_AT(
                    1035,
                    g_fogAssertFile1035, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    g_fogAssertCond1035, "i+1>=0 && i+1<HVAX+1");
            }
            if (!(j + 1 >= 0 && j + 1 < FOG_VIEWPORT_MAX_Y + 1)) {
                DR_ASSERT_FILE_AT(
                    1036,
                    g_fogAssertFile1036, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    g_fogAssertCond1036, "j+1>=0 && j+1<HVAY+1");
            }
            if (!(i >= 0 && i < FOG_VIEWPORT_MAX_X)) {
                DR_ASSERT_FILE_AT(
                    1038,
                    g_fogAssertFile1038, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    g_fogAssertCond1038, "i>=0 && i<HVAX");
            }
            if (!(j >= 0 && j < FOG_VIEWPORT_MAX_Y)) {
                DR_ASSERT_FILE_AT(
                    1039,
                    g_fogAssertFile1039, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    g_fogAssertCond1039, "j>=0 && j<HVAY");
            }

            g_fogTileMask[i][j] = (unsigned char)((((cornerTL * 3 + cornerTR) * 3) + cornerBR) * 3 + cornerBL);
        }
    }
}
