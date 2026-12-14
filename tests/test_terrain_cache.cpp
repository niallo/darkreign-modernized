// Exercise the actual terrain ring, animated tile lookup, mask builder, strip
// compositor and rasterizer with synthetic map cells and indexed art.
#include "battle_camera.h"
#include "graph_blit.h"
#include "map_element.h"
#include "terrain_cache.h"
#include "unit_full.h"
#include <cassert>
#include <initializer_list>
#include <cstring>

namespace {
constexpr int MapSide = 192;
int span = BattleSize;
int renders;
MapElement map[MapSide][MapSide];
unsigned short low[MapSide][MapSide], high[MapSide][MapSide];
unsigned short *lowRows[MapSide], *highRows[MapSide];
unsigned char terrain[TerrainCache::Pixels * TerrainCache::Pixels];
unsigned char tile[24 * 24];
unsigned char frame[BattleMaxWidth * (BattleMaxSpan + 32)];
GraphBitmap target;
GraphClipRect clip;
SquadMember scout;
}

int BattleSpan() { return span; }

struct MapHvaEntry {
    int slot;
    unsigned char frame;
    unsigned char timer;
    unsigned char pad[2];
};

extern "C" {
int g_mapWidth = MapSide, g_mapHeight = MapSide, g_viewTeam;
int g_mapViewTileX, g_mapViewTileY, g_mapViewRemainderX, g_mapViewRemainderY;
int g_mapViewLeft = -1, g_mapViewTop, g_mapViewRight, g_mapViewBottom;
int g_mapViewColumns, g_mapViewRows, g_mapViewMode, g_mapViewRedraw;
int g_mapViewCosts[] = {128, 32, 8, 2, 1};
int g_mapHvaActiveCount, g_mapHvaRate, g_mapHvaEnabled, g_mapHvaCursor, g_mapHvaState;
int g_mapHvaOrder[400], g_mapIdLookup[400];
MapHvaEntry g_mapHvaEntries[80];
unsigned char g_mapViewTileFlags[TerrainCache::Slots];
unsigned char g_paletteShadeBytes[1];
GraphBitmap g_terrainBitmap{terrain, 1, TerrainCache::Pixels, TerrainCache::Pixels};
GraphBitmap g_mapViewTileBitmap{tile, 1, 24, 24};
GraphDirtyGrid *g_graphActiveDirtyGrid;
const GraphClipRect *g_graphWorldClip = &clip;
unsigned short **g_teamVisibleTiles[9] = {lowRows};
unsigned short **g_teamHighVisibilityTiles[9] = {highRows};
unsigned char *fogtiles[2][81];
unsigned char g_fogLowEnabled = 1, g_fogHighEnabled = 1, g_bypassTileVisibility;
extern unsigned char g_fogTileMask[TerrainCache::Side][TerrainCache::Side];

void __fastcall provisional_sub_3dee0();
void __fastcall MapView_InvalidateTileRect(int, int, int, int);
void __fastcall MapView_ReleaseHvaEntry(int);
void __fastcall Fog_DrawViewport(int);
void __fastcall Fog_BuildViewportMasks(int);

int __fastcall SearchViewport_GetRows() { return g_mapViewRows; }
int __fastcall SearchViewport_GetColumns() { return g_mapViewColumns; }
GraphBitmap *__fastcall Graph_GetDrawBitmap() { return &target; }
void __fastcall Graph_MarkDirtyRect(GraphDirtyGrid *, int, int, int, int, int) { assert(false); }
void __fastcall Game_Assert(int, const char *, const char *) { assert(false); }
void __fastcall Save_RegisterBlock(int, void *, int, unsigned) { assert(false); }
void __fastcall Random_SetClockSeed(unsigned);
void __fastcall Random_SetLevelSeed(unsigned);
unsigned __fastcall Random_NextClockSeeded(unsigned);
unsigned __fastcall Random_NextLevelSeeded(unsigned);
unsigned __fastcall Random_Advance(unsigned);
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *, int) {
    assert(x >= 0 && x < g_mapWidth && y >= 0 && y < g_mapHeight);
    return &map[y][x];
}
SquadMember *__fastcall Unit_AtTile(int, int x, int y) {
    return x == g_mapWidth - 1 && y == g_mapHeight - 1 ? &scout : nullptr;
}
int __fastcall MapTile_IsVisible(int x, int y, int) { return low[y][x] == 0x8001; }
unsigned __fastcall provisional_sub_3cbf0(int x, int y) { return map[y][x].words[2]; }
unsigned __fastcall provisional_sub_3cd80(int x, int y) { return map[y][x].words[3]; }
void __fastcall provisional_sub_a620(int, int, unsigned char *) {}
int __fastcall Tile_RenderTileBitmap(GraphBitmap *bitmap, unsigned level, unsigned code) {
    assert(level == 0);
    ++renders;
    std::memset(bitmap->pixels, (code & 255) + ((code >> 21) & 7), 24 * 24);
    return 4;
}
}

static unsigned char &pixel(int x, int y) {
    return frame[(y + 32) * target.width + x];
}

static void draw(int size, int x, int y) {
    span = size;
    clip = {0, 32, BattleSpanX(), span};
    target = {frame, 1, (BattleSpanX() + 1) & ~1, span + 32};
    g_mapViewTileX = x / 24;
    g_mapViewTileY = y / 24;
    g_mapViewRemainderX = x % 24;
    g_mapViewRemainderY = y % 24;
    renders = 0;
    g_mapViewRedraw = 1;
    std::memset(frame, 0xee, sizeof(frame));
    provisional_sub_3dee0();
    assert(g_mapViewMode && frame[32 * target.width - 1] == 0xee);
}

static void checkTerrain(int size, int x, int y) {
    draw(size, x, y);
    for (int row = 0; row < size; ++row) {
        for (int col = 0; col < BattleSpanX(); ++col) {
            assert(pixel(col, row) == map[(row + y) / 24][(col + x) / 24].words[3]);
        }
        if (BattleSpanX() % 2) assert(pixel(BattleSpanX(), row) == 0xee);
    }
}

static void checkFog(unsigned short visibility, int mask) {
    for (auto &row : low)
        for (auto &cell : row) cell = visibility;
    std::memset(frame, 42, sizeof(frame));
    Fog_DrawViewport(0);
    for (int y = 0; y < g_mapViewRows; ++y)
        for (int x = 0; x < g_mapViewColumns; ++x) assert(g_fogTileMask[y][x] == mask);
    for (int y = 0; y < span; ++y) {
        for (int x = 0; x < BattleSpanX(); ++x) {
            const bool dark = mask == 80 || (mask == 40 &&
                ((x + g_mapViewRemainderX + y + g_mapViewRemainderY) % 2));
            assert(pixel(x, y) == (dark ? 0 : 42));
        }
    }
    assert(frame[32 * target.width - 1] == 42);
}

static void checkAnimationParity(int size) {
    // One animation expires this frame, consuming exactly one clock draw.
    // Exercise the real random streams and assert the level RNG is untouched.
    Random_SetClockSeed(101);
    Random_SetLevelSeed(229);
    g_mapHvaEnabled = g_mapHvaActiveCount = 1;
    g_mapHvaRate = 2;
    g_mapHvaCursor = 399;
    g_mapHvaOrder[399] = 5;
    g_mapHvaEntries[0] = {0, 7, 1, {}};
    g_mapIdLookup[0] = 0;
    draw(size, TerrainCache::Pixels - 1, TerrainCache::Pixels - 1);
    assert(g_mapHvaCursor == 0 && g_mapIdLookup[0] == -1 && g_mapIdLookup[5] == 0);
    assert(Random_NextClockSeeded(~0u) == Random_Advance(Random_Advance(101)));
    assert(Random_NextLevelSeeded(~0u) == Random_Advance(229));
    g_mapIdLookup[5] = -1;
    g_mapHvaEnabled = 0;
}

static void checkFogBoundary() {
    // A world-space vertical visibility boundary between columns 84 and 85.
    // Two half-width runs meet within the transition tile. A one-pixel
    // camera offset exercises clipping of both the first and last strips.
    unsigned char transition[24 * 3];
    for (int y = 0; y < 24; ++y) {
        transition[y * 3] = 12;
        transition[y * 3 + 1] = 0x80 | 12;
        transition[y * 3 + 2] = 0xc0;
    }
    fogtiles[0][24] = transition; // TL, TR, BR, BL = 0, 2, 2, 0
    for (auto &row : low)
        for (int x = 0; x < MapSide; ++x) row[x] = x <= 84 ? 0x8001 : 0;
    for (int size : {448, 673, 896, BattleMaxSpan}) {
        const int origin = 84 * 24 + 12 - size / 2;
        draw(size, origin, 24 * 50 + 1);
        std::memset(frame, 42, sizeof(frame));
        Fog_DrawViewport(0);
        for (int y = 0; y < size; ++y) {
            for (int x = 0; x < size; ++x)
                assert(pixel(x, y) == (x < size / 2 ? 42 : 0));
            if (size % 2) assert(pixel(size, y) == 42);
        }
    }
    fogtiles[0][24] = nullptr;
}

int main() {
    std::memset(g_mapIdLookup, -1, sizeof(g_mapIdLookup));
    for (int y = 0; y < MapSide; ++y) {
        lowRows[y] = low[y];
        highRows[y] = high[y];
        for (int x = 0; x < MapSide; ++x) {
            low[y][x] = 0x8001;
            map[y][x].words[3] = map[y][x].words[2] = (x + 7 * y) % 250 + 1;
        }
    }
    unsigned char strips[3][48];
    for (int i = 0; i < 3; ++i) {
        fogtiles[0][i * 40] = strips[i];
        for (int j = 0; j < 24; ++j) {
            strips[i][2 * j] = (i << 6) | 24;
            strips[i][2 * j + 1] = 0xc0;
        }
    }

    const int seam = TerrainCache::Pixels - 1;
    checkTerrain(448, seam, seam);
    checkTerrain(673, seam, seam);
    checkTerrain(896, seam, seam);
    checkTerrain(BattleMaxSpan, seam, seam);
    checkTerrain(BattleMaxSpan, seam, seam);
    assert(renders == 0);
    checkTerrain(BattleMaxSpan, seam + 1, seam);
    assert(renders == g_mapViewRows);
    MapView_InvalidateTileRect(111, 111, 111, 111);
    checkTerrain(BattleMaxSpan, seam + 1, seam);
    assert(renders == 1);

    // A visible terrain edit refreshes the four sharing tiles across the seam.
    // A hidden edit must keep the last terrain seen by this viewer.
    low[TerrainCache::Side][TerrainCache::Side] = 0;
    ++map[TerrainCache::Side][TerrainCache::Side].words[2];
    MapView_InvalidateTileRect(TerrainCache::Side, TerrainCache::Side, TerrainCache::Side, TerrainCache::Side);
    checkTerrain(BattleMaxSpan, seam, seam);
    assert(map[TerrainCache::Side][TerrainCache::Side].words[2] != map[TerrainCache::Side][TerrainCache::Side].words[3]);
    low[TerrainCache::Side][TerrainCache::Side] = 0x8001;
    checkTerrain(BattleMaxSpan, seam, seam);
    assert(renders == 4);

    // The same animation slot repeats across three periods in each dimension.
    for (int y = TerrainCache::Side; y <= TerrainCache::Side + 40; y += 20)
        for (int x = TerrainCache::Side; x <= TerrainCache::Side + 40; x += 20) map[y][x].words[2] = 0;
    g_mapIdLookup[0] = 0;
    g_mapHvaEntries[0].frame = 5;
    draw(BattleMaxSpan, seam, seam);
    for (int y = TerrainCache::Side; y <= TerrainCache::Side + 40; y += 20)
        for (int x = TerrainCache::Side; x <= TerrainCache::Side + 40; x += 20) assert(pixel(x*24 - seam, y*24 - seam) == 5);
    MapView_ReleaseHvaEntry(0);
    checkTerrain(BattleMaxSpan, seam, seam);
    assert(renders == 9);

    checkFogBoundary();
    for (int size : {448, 673, 896, BattleMaxSpan}) {
        checkAnimationParity(size);
        draw(size, seam, seam);
        checkFog(0, 80);
        checkFog(0x8000, 40);
        checkFog(0x8001, 0);
        const int edge = MapSide * 24 - size;
        draw(size, edge, edge);
        checkFog(0, 80);
        checkFog(0x8000, 40);
        checkFog(0x8001, 0);
    }

    // High-altitude vision alone must not reveal an invisible ground unit.
    high[MapSide - 1][MapSide - 1] = 0x8001;
    checkFog(0, 80);
    scout.visibleToTeam[0] = 1;
    Fog_BuildViewportMasks(0);
    assert(g_fogTileMask[g_mapViewRows - 1][g_mapViewColumns - 1] == 6); // Only the diagonal padded vertex stays black.
    assert(g_fogTileMask[0][0] == 80);

    battleLayout = {854};
    for (int size : {448, 673, 896, BattleMaxSpan}) {
        checkAnimationParity(size);
        checkTerrain(size, seam, seam);
        checkFog(0, 80);
        checkFog(0x8000, 40);
        checkFog(0x8001, 0);
        for (int x : {0, MapSide * 24 - BattleSpanX()})
            for (int y : {0, MapSide * 24 - size}) checkTerrain(size, x, y);
    }
    g_mapWidth = 16;
    g_mapHeight = 12;
    draw(BattleSize, 0, 0);
    assert(pixel(383, 287) == map[11][15].words[3]);
    assert(pixel(384, 287) == 0 && pixel(383, 288) == 0);
    checkFog(0, 80);
}
