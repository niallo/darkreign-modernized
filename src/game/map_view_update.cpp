#include "battle_camera.h"
#include "terrain_cache.h"
#include "map_element.h"
#include <algorithm>
#include <limits>

static_assert(TerrainCache::viewTiles(BattleMaxWidth) <= TerrainCache::Side);

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern int g_mapViewMode;
extern int g_viewTeam;
extern int g_mapViewColumns, g_mapViewRows;
extern int g_mapViewLeft, g_mapViewRight, g_mapViewTop, g_mapViewBottom;
extern int g_mapViewCosts[];
extern int g_mapIdLookup[400];
extern const char retail_source_path_001d444c[];
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
int __fastcall MapTile_IsVisible(int x, int y, int team);
unsigned __fastcall provisional_sub_3cbf0(int x, int y);
int __fastcall MapView_RenderTile(int x, int y, int column, int row, int mode);
}

static inline void updateVisibleTile(int x, int y, int left, int top, unsigned char &flag) {
    MapElement *tile = Line_MapElementAt(x, y, retail_source_path_001d444c, 969);
    if (tile->words[2] != tile->words[3] && MapTile_IsVisible(x, y, g_viewTeam)) {
        tile->words[3] = tile->words[2];
        const int prevX = x > left ? x - 1 : x;
        const int prevY = y > top ? y - 1 : y;
        g_mapViewTileFlags[TerrainCache::slot(prevX, prevY)] = 0x80;
        g_mapViewTileFlags[TerrainCache::slot(x, prevY)] = 0x80;
        g_mapViewTileFlags[TerrainCache::slot(prevX, y)] = 0x80;
        flag = 0x80;
        g_mapViewMode = 0;
    }
}

extern "C" void __fastcall provisional_sub_3e400(int left, int top, int mode) {
    const int span = BattleSpan();
    const int extent = TerrainCache::viewTiles(span);
    // A partially updated viewport skips *all* subsequent world drawing.
    // Keep retail refinement at 1:1, but complete each zoom frame in one pass.
    const bool zoom = BattleSpanX() != BattleSize;
    const int budget = zoom ? std::numeric_limits<int>::max() : g_mapViewCosts[0] * 80;
    int cost = 0;
    left = std::max(0, left);
    top = std::max(0, top);
    const int columns = std::clamp(g_mapWidth - left, 0, TerrainCache::viewTiles(BattleSpanX()));
    const int rows = std::clamp(g_mapHeight - top, 0, extent);
    const int right = left + columns;
    const int bottom = top + rows;
    g_mapViewMode = 1;
    for (int y = top; y < bottom; ++y) {
        for (int x = left; x < right; ++x) {
            unsigned char &flag = g_mapViewTileFlags[TerrainCache::slot(x, y)];
            if (y < g_mapViewTop || y >= g_mapViewBottom ||
                x < g_mapViewLeft || x >= g_mapViewRight) {
                flag = mode | 0x80;
            }
            if ((zoom && flag) ||
                (g_mapIdLookup[TerrainCache::animationSlot(x, y)] != -1 &&
                 !(provisional_sub_3cbf0(x, y) & 0xffff))) {
                flag = 0x80;
            }
            if (flag & 0x80) g_mapViewMode = 0;
            updateVisibleTile(x, y, left, top, flag);
        }
    }
    if (!g_mapViewMode) {
        for (int y = top; y < bottom && cost <= budget; ++y) {
            for (int x = left; x < right; ++x) {
                int flag = g_mapViewTileFlags[TerrainCache::slot(x, y)];
                if (flag & 0x80) {
                    const int quality = MapView_RenderTile(x, y, x % TerrainCache::Side,
                                                          y % TerrainCache::Side, flag & 0x7f);
                    cost += g_mapViewCosts[quality];
                    if (cost > budget) break;
                }
            }
        }
        if (cost <= budget) g_mapViewMode = 1;
    }
    g_mapViewColumns = columns;
    g_mapViewRows = rows;
    g_mapViewLeft = left;
    g_mapViewRight = right;
    g_mapViewTop = top;
    g_mapViewBottom = bottom;
}
