// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x3e310, 0x3e3f1) (225 bytes).
// Queue symbol: @provisional_sub_3e310@20 (MapView tile render and blit).
// Semantic name: MapView_RenderTile.
// Reconstructed from decoded retail disassembly and operand ledger.

#include "terrain_cache.h"
#include "graph_blit.h"

struct MapHvaEntry {
    int slot;
    unsigned char frame;
    unsigned char timer;
    unsigned char pad[2];
};

union MapTileCornerCode {
    unsigned value;
    struct {
        unsigned topLeft : 4;
        unsigned topRight : 4;
        unsigned bottomRight : 4;
        unsigned bottomLeft : 4;
        unsigned mode : 2;
        unsigned variation : 3;
        unsigned animFrame : 3;
    } bits;
};

extern "C" {
extern int g_viewTeam;
extern MapHvaEntry g_mapHvaEntries[];
extern int g_mapIdLookup[400];
extern GraphBitmap g_mapViewTileBitmap;
extern GraphBitmap g_terrainBitmap;

int __fastcall MapTile_IsVisible(int x, int y, int team);
MapTileCornerCode __fastcall provisional_sub_3cbf0(int x, int y);
MapTileCornerCode __fastcall provisional_sub_3cd80(int x, int y);
int __fastcall Tile_RenderTileBitmap(GraphBitmap *bitmap, int detailLevel, MapTileCornerCode tileCode);
void __fastcall provisional_sub_a620(int x, int y, unsigned char *pixels);
}

extern "C" int __fastcall MapView_RenderTile(int x, int y, int col, int row, int detailLevel) {
    MapTileCornerCode tileCode;
    if (MapTile_IsVisible(x, y, g_viewTeam)) {
        tileCode = provisional_sub_3cbf0(x, y);
    } else {
        tileCode = provisional_sub_3cd80(x, y);
    }

    int slot = col + row * TerrainCache::Side;
    int hvaIndex = g_mapIdLookup[TerrainCache::animationSlot(x, y)];
    unsigned animFrame = 0;
    if (hvaIndex != -1) {
        animFrame = g_mapHvaEntries[hvaIndex].frame;
    }
    tileCode.bits.animFrame = animFrame;

    int quality = Tile_RenderTileBitmap(&g_mapViewTileBitmap, detailLevel, tileCode);
    g_mapViewTileFlags[slot] = 0;
    if (quality != 4) {
        g_mapViewTileFlags[slot] = (unsigned char)quality;
    }

    provisional_sub_a620(x, y, g_mapViewTileBitmap.pixels);
    Graph_BlitBitmap(
        &g_terrainBitmap,
        0,
        0,
        col * 24,
        row * 24,
        &g_mapViewTileBitmap,
        0,
        0,
        g_mapViewTileBitmap.width,
        g_mapViewTileBitmap.height);
    return quality;
}
