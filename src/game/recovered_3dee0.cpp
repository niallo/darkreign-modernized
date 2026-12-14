#include "battle_camera.h"
#include "terrain_cache.h"
#include <algorithm>
#include <stdlib.h>
#include "graph_blit.h"
#include "graph_fill.h"

struct MapHvaEntry {
    int slot;
    unsigned char frame;
    unsigned char timer;
    unsigned char pad[2];
};

extern "C" {
extern int g_mapViewTileX;
extern int g_mapViewTileY;
extern int g_mapViewRemainderX;
extern int g_mapViewRemainderY;
extern int g_mapViewColumns;
extern int g_mapViewRows;
extern int g_mapViewLeft;
extern int g_mapViewTop;
extern int g_mapHvaState;
extern int g_mapViewMode;
extern int g_mapViewRedraw;
extern int g_mapHvaCursor;
extern int g_mapHvaActiveCount;
extern int g_mapHvaRate;
extern int g_mapHvaEnabled;

extern MapHvaEntry g_mapHvaEntries[];
extern int g_mapIdLookup[400];
extern int g_mapHvaOrder[400];

extern GraphDirtyGrid *g_graphActiveDirtyGrid;
extern const GraphClipRect *g_graphWorldClip;
extern GraphBitmap g_terrainBitmap;

void __fastcall MapView_ReleaseHvaEntry(int index);
int __fastcall MapView_RenderTile(int x, int y, int column, int row, int mode);
void __fastcall provisional_sub_3e400(int left, int top, int mode);
unsigned __fastcall Random_NextClockSeeded(unsigned limit);
}

extern "C" void __fastcall provisional_sub_3dee0() {
    if (g_mapHvaEnabled) {
        for (int i = 0; i < g_mapHvaActiveCount; ++i) {
            g_mapHvaEntries[i].timer--;
            if (g_mapHvaEntries[i].timer == 0) {
                g_mapHvaEntries[i].frame++;
                g_mapHvaEntries[i].timer = (unsigned char)g_mapHvaRate;
                if (g_mapHvaEntries[i].frame == 8) {
                    MapView_ReleaseHvaEntry(i);
                    g_mapHvaEntries[i].slot = g_mapHvaOrder[g_mapHvaCursor++];
                    g_mapHvaEntries[i].frame = 0;
                    g_mapHvaEntries[i].timer = (unsigned char)(Random_NextClockSeeded(8) + g_mapHvaRate);
                    g_mapIdLookup[g_mapHvaEntries[i].slot] = i;
                    if (g_mapHvaCursor == 400) {
                        g_mapHvaCursor = 0;
                    }
                }
            }
        }
    }

    unsigned dist = (unsigned)(abs(g_mapViewTileX - g_mapViewLeft) + abs(g_mapViewTileY - g_mapViewTop));
    int mode;
    if (g_mapViewRedraw) {
        mode = 0;
    } else {
        mode = -2;
        while (dist != 0) {
            dist >>= 1;
            ++mode;
        }
        if (mode <= 0) {
            mode = 0;
        }
        if (mode >= 2) {
            mode = 2;
        }
    }

    provisional_sub_3e400(g_mapViewTileX, g_mapViewTileY, mode);

    if (g_mapViewMode) {
        g_mapViewRedraw = 0;
        const int span = BattleSpan();
        int refined = 0;
        int checked = 0;
        while (BattleSpanX() == BattleSize && refined < 80 && checked < 400) {
            int slot = g_mapHvaOrder[g_mapHvaState];
            int dx = slot % 20;
            int dy = slot / 20;
            int x = g_mapViewLeft + dx;
            int y = g_mapViewTop + dy;
            int col = x % TerrainCache::Side;
            int row = y % TerrainCache::Side;
            if (dx < g_mapViewColumns && dy < g_mapViewRows &&
                (g_mapViewTileFlags[TerrainCache::slot(x, y)] & 0x7f) > 0) {
                MapView_RenderTile(x, y, col, row, 0);
                ++refined;
            }
            ++g_mapHvaState;
            if (g_mapHvaState >= 400) {
                g_mapHvaState = 0;
            }
            ++checked;
        }

        // Up to four contiguous blits when the world crosses the ring seams.
        constexpr int side = TerrainCache::Side;
        const int srcX = (g_mapViewTileX % side) * TerrainCache::Tile + g_mapViewRemainderX;
        const int srcY = (g_mapViewTileY % side) * TerrainCache::Tile + g_mapViewRemainderY;
        const int width = std::min(BattleSpanX(), g_mapViewColumns * TerrainCache::Tile - g_mapViewRemainderX);
        const int height = std::min(span, g_mapViewRows * TerrainCache::Tile - g_mapViewRemainderY);
        const int w1 = std::min(width, TerrainCache::Pixels - srcX);
        const int h1 = std::min(height, TerrainCache::Pixels - srcY);
        const int wrapW = width - w1;
        const int wrapH = height - h1;
        const int dstY2 = h1 + 32;

        // On tiny custom maps even the classic camera may not fit. Keep
        // uncovered pixels black also when the player has disabled fog.
        if (width < BattleSpanX() || height < span)
            Graph_FillBitmap(Graph_GetDrawBitmap(), g_graphWorldClip, g_graphActiveDirtyGrid, 0);

        if (w1 > 0 && h1 > 0) {
            Graph_BlitBitmap(Graph_GetDrawBitmap(), g_graphWorldClip, g_graphActiveDirtyGrid,
                0, 32, &g_terrainBitmap, srcX, srcY, w1, h1);
        }
        if (wrapW > 0 && h1 > 0) {
            Graph_BlitBitmap(Graph_GetDrawBitmap(), g_graphWorldClip, g_graphActiveDirtyGrid,
                w1, 32, &g_terrainBitmap, 0, srcY, wrapW, h1);
        }
        if (w1 > 0 && wrapH > 0) {
            Graph_BlitBitmap(Graph_GetDrawBitmap(), g_graphWorldClip, g_graphActiveDirtyGrid,
                0, dstY2, &g_terrainBitmap, srcX, 0, w1, wrapH);
        }
        if (wrapW > 0 && wrapH > 0) {
            Graph_BlitBitmap(Graph_GetDrawBitmap(), g_graphWorldClip, g_graphActiveDirtyGrid,
                w1, dstY2, &g_terrainBitmap, 0, 0, wrapW, wrapH);
        }
    }
}
