// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x3e250, 0x3e301) (177 bytes).
// Queue symbol: @provisional_sub_3e250@4 (MapView HVA animation slot release).
// Semantic name: MapView_ReleaseHvaEntry.
// Reconstructed from decoded retail disassembly and operand ledger.

#include "terrain_cache.h"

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
extern int g_mapWidth;
extern int g_mapHeight;
extern int g_mapViewColumns;
extern int g_mapViewRows;
extern int g_mapViewLeft;
extern int g_mapViewTop;
extern MapHvaEntry g_mapHvaEntries[];
extern int g_mapIdLookup[400];

MapTileCornerCode __fastcall provisional_sub_3cbf0(int x, int y);
}

static inline int Map_InBounds(int x, int y) {
    return x >= 0 && x < g_mapWidth && y >= 0 && y < g_mapHeight;
}

extern "C" void __fastcall MapView_ReleaseHvaEntry(int hvaIndex) {
    int slot = g_mapHvaEntries[hvaIndex].slot;
    // Each animation entry can now cover multiple visible water tiles.
    constexpr int period = TerrainCache::AnimationSide;
    g_mapIdLookup[slot] = -1;
    // Retain the original slot check at the last row or column of the map.
    if (slot % period >= g_mapViewColumns || slot / period >= g_mapViewRows) return;
    const int firstX = g_mapViewLeft + (slot % period - g_mapViewLeft % period + period) % period;
    const int firstY = g_mapViewTop + (slot / period - g_mapViewTop % period + period) % period;
    for (int y = firstY; y < g_mapViewTop + g_mapViewRows; y += period) {
        for (int x = firstX; x < g_mapViewLeft + g_mapViewColumns; x += period) {
            if (Map_InBounds(x, y) && !(provisional_sub_3cbf0(x, y).value & 0xffff)) {
                g_mapViewTileFlags[TerrainCache::slot(x, y)] = 0x80;
            }
        }
    }
}
