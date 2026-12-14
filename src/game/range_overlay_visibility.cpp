#include "game_tables.h"
#include "part_type.h"
#include "range_overlay.h"
#include <algorithm>
#include <climits>
#include <cstdlib>

extern "C" {
extern int altitude[67][20];
extern unsigned **g_distanceRows;
}

namespace ranges {
void Source::add(const PartType *part) {
    if (!part)
        return;
    for (int i = 0; i < std::min(4, part->weaponCount) && count < 12; ++i) {
        auto w = part->weapons[i].weapon;
        if (!w || w->hasSelfDestruct || w->maxRangeTiles < 0)
            continue;
        // Tfweapon: ground point, ground unit and building are distinct flags.
        bool ground = w->canShootGround || w->unknown9f[0] || w->unknown9f[1];
        if (ground || w->canShootFlyers)
            weapons[count++] = {w->minRangeTiles, w->maxRangeTiles, ground, bool(w->canShootFlyers),
                                bool(w->unknown9f[2])};
    }
}
int Source::offset(int tx, int ty) const {
    tx -= left;
    ty -= top;
    return tx >= 0 && tx < width && ty >= 0 && ty < height ? offsets[ty * width + tx] : 0;
}
int Coverage::at(int dx, int dy) const {
    return std::max(std::abs(dx), std::abs(dy)) <= radius ? tiles[index(dx, dy)] : 0;
}
bool Coverage::update(const Source &next, int limit, int (*sample)(int, int)) {
    int r = std::clamp(next.sight, 0, 19);
    for (int i = 0; i < next.count; ++i)
        r = std::max(r, next.weapons[i].maximum);
    r = std::min(r, limit);
    bool changed = radius != r || source != next;
    source = next;
    radius = r;
    heights.resize((2 * r + 1) * (2 * r + 1));
    for (int y = -r; y <= r; ++y)
        for (int x = -r; x <= r; ++x) {
            int h = sample(next.x + x, next.y + y);
            if (h >= 0 && next.placement) {
                int i = next.x + x - next.left, j = next.y + y - next.top;
                if (i >= 0 && i < next.width && j >= 0 && j < next.height)
                    h = next.projected[j * next.width + i];
            }
            auto &old = heights[index(x, y)];
            changed |= old != h;
            old = h;
        }
    if (changed)
        evaluate();
    return changed;
}

// Line.c 6c430 has deliberately asymmetric tie breaks. The first unknown
// sample invalidates the prediction even if the far endpoint is visible.
static int line(const Coverage &c, int dx, int dy, int z, int end) {
    int w = std::abs(dx), h = std::abs(dy);
    if (w <= 1 && h <= 1)
        return Clear;
    int slope = (end - z) * 10000 / int(g_distanceRows[h][w]);
    int x = 0, y = 0, error = 0;
    for (int i = 0; i <= std::max(w, h); ++i) {
        int ground = c.heights[c.index(dx < 0 ? -x : x, dy < 0 ? -y : y)];
        if (ground < 0)
            return Unknown;
        if (z * 100 + slope * int(g_distanceRows[y][x]) / 100 < ground * 100)
            return Blocked;
        if (w > h) {
            if ((error += h) > w) {
                error -= w;
                ++y;
            }
            ++x;
        } else {
            if ((error += w) > 0) {
                error -= h;
                ++x;
            }
            ++y;
        }
    }
    return Clear;
}

// Fog_AddCoverage and Fog_AddBuildingCoverageAt, low plane only. INT_MAX
// propagates through exactly the same dependencies as the maximum slope.
static void vision(Coverage &c, int z) {
    const auto &s = c.source;
    int r = std::clamp(s.sight, 0, 19);
    if (!r)
        return;
    c.tiles[c.index(0, 0)] |= Sight;
    for (int q = 0; q < 4; ++q) {
        const auto &table = q < 2 ? g_fogShadowIndexTableA : g_fogShadowIndexTableB;
        auto cells = q < 2 ? g_fogShadowCellIndicesA.data() : g_fogShadowCellIndicesB.data();
        int low[400], shadow[400];
        for (int a = 0; a < r; ++a)
            for (int b = 0; a * a + b * b < r * r; ++b) {
                int x = q == 0 ? b : q == 1 ? -a : q == 2 ? -b : a;
                int y = q == 0 ? a : q == 1 ? b : q == 2 ? -a : -b;
                int i = a * 20 + b, j = c.index(x, y), d = std::max(a, b);
                int h = c.heights[j] == -2 ? 0 : c.heights[j], k = h + 33 - z;
                if (s.mode == BuildingMode)
                    k -= s.offset(s.x + x, s.y + y);
                bool known = h >= 0 && k >= 0 && k < 66;
                low[i] = known ? altitude[k][d] : INT_MAX;
                auto span = table[a][b];
                auto path = cells + span.start;
                int horizon = i ? shadow[path[0]] : low[0];
                for (int t = 1; t < span.count; ++t)
                    horizon = std::max(horizon, low[path[t]]);
                shadow[i] = horizon;
                if (b && known && altitude[k + 1][d] >= horizon)
                    c.tiles[j] |= Sight;
            }
    }
}

void Coverage::evaluate() {
    tiles.assign(heights.size(), 0);
    int h = heights[index(0, 0)];
    int z = source.mode == 0   ? 16
            : source.mode == 4 ? 0
                               : h + (source.mode == BuildingMode ? source.modifier : 1);
    if (h >= 0)
        vision(*this, z);
    for (int n = 0; n < source.count; ++n) {
        const auto &w = source.weapons[n];
        int r = std::min(radius, std::max(0, w.maximum));
        for (int y = -r; y <= r; ++y)
            for (int x = -r; x <= r; ++x) {
                // checkShot with zero range adjustment, in half tiles.
                long long distance = 4LL * (x * x + y * y);
                if (distance > (2LL * w.maximum + 1) * (2LL * w.maximum + 1))
                    continue;
                int j = index(x, y);
                auto &mask = tiles[j];
                for (int air = 0; air <= 1; ++air) {
                    if (!(air ? w.air : w.ground))
                        continue;
                    int end = air ? 16 : heights[j] + 1;
                    bool known = h >= 0 && heights[j] >= 0;
                    long long minimum = 2LL * w.minimum + (known && end == z);
                    if (distance < minimum * minimum) {
                        mask |= air ? AirDead : Dead;
                        continue;
                    }
                    mask |= air ? Air : Ground;
                    int result = !known ? Unknown : w.indirect ? Clear : line(*this, x, y, z, end);
                    if (!air)
                        mask |= result;
                    else
                        mask |= result == Clear ? AirClear : result == Blocked ? AirBlocked : AirUnknown;
                }
            }
    }
}
} // namespace ranges
