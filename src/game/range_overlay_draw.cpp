#include "battle_camera.h"
#include "graph_draw.h"
#include "range_legend.h"
#include <algorithm>
#include <climits>

extern "C" {
extern GraphRgb g_graphPalette[256];
extern int g_mapViewX, g_mapViewY, g_mapWidth, g_mapHeight;
extern GraphClipRect *g_graphWorldClip;
}
namespace ranges {
int nearest(int r, int g, int b) {
    int best = INT_MAX, result = 0;
    for (int i = 1; i < 255; ++i) {
        auto p = g_graphPalette[i];
        int x = r - p.red, y = g - p.green, z = b - p.blue;
        int error = x * x + y * y + z * z;
        if (error < best) {
            best = error;
            result = i;
        }
    }
    return result;
}
namespace {
struct Canvas {
    GraphBitmap &bmp;
    int left, top, right, bottom;
    const Source *ghost;
    Ink colors{};
    void dot(int x, int y, int color) {
        if (x >= left && x < right && y >= top && y < bottom)
            bmp.pixels[y * bmp.width + x] = color;
    }
    void tile(int x, int y, int mask, int edges[4], bool outline) {
        if (x < 0 || x >= g_mapWidth || y < 0 || y >= g_mapHeight)
            return;
        if (ghost && x >= ghost->left && x < ghost->left + ghost->width && y >= ghost->top &&
            y < ghost->top + ghost->height)
            return;
        int l = BattleScreenX(x * 24 - 12 - g_mapViewX), t = BattleScreenY(y * 24 + 20 - g_mapViewY);
        int r = BattleScreenX(x * 24 + 12 - g_mapViewX), b = BattleScreenY(y * 24 + 44 - g_mapViewY);
        const auto &[green, blue, cyan, red, amber] = colors;
        bool ground = mask & Ground, air = mask & Air;
        if (!outline) {
            bool blocked = (mask & Blocked) && !(mask & (Clear | Unknown));
            bool high = (mask & AirBlocked) && !(mask & (AirClear | AirUnknown));
            // Prioritize the ground prediction where layers overlap. Keep
            // the air perimeter independent of ground obstruction.
            int ink = ground ? ((mask & Clear) ? green
                                : blocked      ? red
                                               : 0)
                             : ((mask & AirClear) ? blue
                                : high            ? red
                                                  : 0);
            if (ink)
                stipple(*this, l, t, r, b, ink, ink == red);
        }
        for (int k = 0; k < 4; ++k) {
            int other = edges[k];
            bool outer = ground && !(other & Ground);
            bool sky = air && !(other & Air);
            bool sight = !outline && (mask & Sight) && !(other & Sight);
            if (!outer && !sky && !sight)
                continue;
            // Interior minima only belong on the union. Another member
            // can cover an individual unit's dead zone.
            if (outline && (other & Dead))
                outer = false;
            if (outline && (other & AirDead))
                sky = false;
            bool dead = outer && (other & Dead);
            for (int a = 0; a < (k < 2 ? r - l : b - t); ++a) {
                int i = k < 2 ? l + a : k == 2 ? l : r - 1;
                int j = k < 2 ? k == 0 ? t : b - 1 : t + a;
                if (outer && (!dead || dash(a, false)))
                    dot(i, j, dead ? amber : green);
                if (sky && dash(a, true))
                    dot(i, j, (other & AirDead) ? amber : blue);
                if (sight) {
                    int sx = i + (k == 2 ? 1 : k == 3 ? -1 : 0), sy = j + (k == 0 ? 1 : k == 1 ? -1 : 0);
                    sightDot(*this, sx, sy, a, k < 2, cyan);
                }
            }
        }
    }
};
} // namespace
void paint(const std::vector<Coverage> &sources, size_t count, bool individual, const Source *ghost) {
    auto bmp = Graph_GetDrawBitmap();
    if (!bmp || !bmp->pixels)
        return;
    Canvas c{*bmp, 0, 32, std::min(BattleWidth(), bmp->width), std::min(32 + BattleSize, bmp->height), ghost};
    if (auto clip = g_graphWorldClip) {
        c.left = std::max(c.left, clip->x);
        c.top = std::max(c.top, clip->y);
        c.right = std::min(c.right, clip->x + clip->width);
        c.bottom = std::min(c.bottom, clip->y + clip->height);
    }
    // Keep one neighboring tile on every side to avoid false viewport edges.
    constexpr int side = (BattleMaxWidth + 23) / 24 + 6;
    int grid[side][side]{};
    int ox = g_mapViewX / 24 - 2, oy = g_mapViewY / 24 - 2, n = BattleTiles() + 6, columns = BattleTilesX() + 6;
    for (size_t i = 0; i < count; ++i) {
        auto &s = sources[i];
        int cx = s.source.x - ox, cy = s.source.y - oy;
        for (int y = std::max(0, cy - s.radius); y <= std::min(n - 1, cy + s.radius); ++y)
            for (int x = std::max(0, cx - s.radius); x <= std::min(columns - 1, cx + s.radius); ++x) {
                int dx = x - cx, dy = y - cy, m = s.at(dx, dy);
                grid[y][x] |= m;
                if (individual && (m & (Ground | Air))) {
                    int edges[] = {s.at(dx, dy - 1), s.at(dx, dy + 1), s.at(dx - 1, dy), s.at(dx + 1, dy)};
                    c.tile(x + ox, y + oy, m, edges, true);
                }
            }
    }
    for (int y = 1; y < n - 1; ++y)
        for (int x = 1; x < columns - 1; ++x) {
            if (!grid[y][x])
                continue;
            int edges[] = {grid[y - 1][x], grid[y + 1][x], grid[y][x - 1], grid[y][x + 1]};
            c.tile(x + ox, y + oy, grid[y][x], edges, false);
        }
}
} // namespace ranges
