#include "battle_camera.h"
#include "building_full.h"
#include "display.h"
#include "display_menu.h"
#include "map_element.h"
#include "range_legend.h"
#include "unit.h"
#include "unit_part.h"
#include "unit_type.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>

struct UnitListNode {
    UnitId id;
    UnitListNode *next;
};
extern "C" {
extern int g_mapWidth, g_mapHeight, g_viewTeam, g_igiCapturedZone, g_igiOrderMode;
extern int g_gridBuildingTypeCount;
extern BuildingType *g_gridBuildingTypes;
extern unsigned short g_igiSelectedBuildingIndex, g_igiMouseTileX, g_igiMouseTileY;
extern Building *g_igiSelectedBuilding;
extern UnitList g_igiSelectedUnits;
extern unsigned **g_distanceRows;
extern MapElement **g_mapElementRows;
extern unsigned short **g_teamVisibleTiles[9];
extern unsigned char g_bypassTileVisibility, g_fogHighEnabled, g_fogLowEnabled;
bool dr_range_key();
bool dr_range_focused();
}

namespace ranges {
namespace {
bool inside(int x, int y) {
    return x >= 0 && y >= 0 && x < g_mapWidth && y < g_mapHeight;
}
int sample(int x, int y) {
    if (!inside(x, y))
        return -2;
    // Even explored tiles may have changed under fog (Ovl_ApplyOverlayEffect).
    if (!g_bypassTileVisibility && (g_fogLowEnabled || g_fogHighEnabled)) {
        auto plane = g_teamVisibleTiles[g_viewTeam];
        if (!plane || plane[y][x] <= 0x8000)
            return -1;
    }
    return g_mapElementRows[y][x].words[6] & 31;
}

// UnitId_GetUnit clears stale handles. Inspect a copy without calling it.
const SquadMember *friendly(UnitId id) {
    auto u = id.unit;
    return u && id.id != -1 && u->id == id.id && u->type && u->teamIndex == g_viewTeam && (u->flags & 2) &&
                   u->health > 0 && inside(u->x, u->y)
               ? u
               : nullptr;
}
struct Footprint {
    const char *name;
    short width, height;
    const unsigned char *pairs;
};
Source building(const BuildingType &t, int x, int y, bool placement) {
    Source s{};
    s.left = x;
    s.top = y;
    s.width = t.width;
    s.height = t.height;
    s.x = x + t.width / 2;
    s.y = y + t.height / 2;
    s.mode = BuildingMode;
    s.modifier = int((t.high22c & 15) ^ 8) - 8;
    s.placement = placement;
    auto map = static_cast<const Footprint *>(t.effects);
    // Ovl_ApplyOverlayEffect first adds signed height deltas, then levels
    // cells with a missing terrain corner to the highest affected cell.
    // Building fog separately subtracts the original unsigned offset.
    int highest = 0;
    bool complete = true;
    for (int j = 0; j < t.height; ++j)
        for (int i = 0; i < t.width; ++i) {
            int n = j * t.width + i;
            int h = sample(x + i, y + j);
            s.projected[n] = h;
            if (!map || !map->pairs || i >= map->width || j >= map->height)
                continue;
            auto pair = map->pairs + 2 * (j * map->width + i);
            s.offsets[n] = pair[1];
            if (!placement || x + i <= 0 || y + j <= 0 || h == -2)
                continue;
            if (h >= 0)
                s.projected[n] = std::clamp(h + static_cast<signed char>(pair[1]), 0, 16);
            if (pair[0] != 31) {
                complete &= h >= 0;
                highest = std::max(highest, int(s.projected[n]));
            }
        }
    if (placement && map && map->pairs) {
        for (int j = 0; j < t.height; ++j)
            for (int i = 0; i < t.width; ++i) {
                auto &h = s.projected[j * t.width + i];
                if (h < 0 || x + i <= 0 || y + j <= 0)
                    continue;
                bool known = true, level = false;
                for (int dy = 0; dy < 2; ++dy)
                    for (int dx = 0; dx < 2; ++dx) {
                        int cx = std::min(g_mapWidth - 1, x + i + dx),
                            cy = std::min(g_mapHeight - 1, y + j + dy);
                        if (sample(cx, cy) < 0)
                            known = false;
                        else if (!(g_mapElementRows[cy][cx].words[2] & 15))
                            level = true;
                    }
                if (level)
                    h = complete ? highest : -1;
                else if (!known && (!complete || highest != h))
                    h = -1;
            }
    }
    return s;
}

struct Frame {
    Legend legend;
    bool hint = false, discovered = false;
    std::chrono::steady_clock::time_point hintEnd{};
    unsigned keys = 0;
    std::vector<Coverage> cache;
    int team = -1;
    size_t used = 0;
    int changed = 0;
    void add(const Source &s) {
        if (!inside(s.x, s.y) || (!s.sight && !s.count))
            return;
        keys |= entries(s);
        if (hint)
            return;
        if (used == cache.size())
            cache.emplace_back();
        changed += cache[used++].update(s, std::max(g_mapWidth, g_mapHeight), sample);
    }
    void live(const SquadMember &u) {
        Source s{};
        s.x = u.x;
        s.y = u.y;
        s.mode = u.field08;
        if (u.flags & 0x40)
            s.sight = u.type->seeingRange;
        for (auto p = u.parts; p; p = p->next)
            s.add(p->type);
        add(s);
    }
    void preview(const BuildingType &t, Source body) {
        body.sight = t.visionRange;
        add(body);
        for (auto &mount : t.turrets) {
            auto type = static_cast<const UnitType *>(mount.unitType);
            if (!type)
                continue;
            Source gun = body;
            gun.x = body.left + mount.pixelOffsetX / 24;
            gun.y = body.top + mount.pixelOffsetY / 24;
            gun.mode = type->moveMode;
            gun.sight = (type->flags & 0x40000) ? 0 : type->seeingRange;
            for (int i = 0; i < std::min(type->partinfo.count, 3); ++i)
                gun.add(type->partinfo.types[i]);
            add(gun);
        }
    }
};
Frame frame;
} // namespace
void reset() {
    frame = {};
}
void draw(bool placement) {
    auto mode = display::current().range;
    if (mode == display::Range::Off || !dr_range_focused() || dr_display_menu_active() ||
        g_igiOrderMode == 4 || (g_igiCapturedZone && g_igiCapturedZone != 0x25) || g_viewTeam < 0 ||
        g_viewTeam >= 9 || !g_mapElementRows || !g_distanceRows)
        return;
    if (frame.team != g_viewTeam) {
        reset();
        frame.team = g_viewTeam;
    }
    using Clock = std::chrono::steady_clock;
    frame.hint = !placement && mode == display::Range::Smart && !dr_range_key();
    if (frame.hint && (frame.discovered || (!g_igiSelectedUnits.head && !g_igiSelectedBuilding)))
        return;
    if (frame.hint && frame.hintEnd != Clock::time_point{} && Clock::now() >= frame.hintEnd) {
        frame.discovered = true;
        return;
    }
    frame.keys = 0;
    static const bool profile = std::getenv("DR_PROFILE_RANGE") != nullptr;
    auto start = profile ? Clock::now() : Clock::time_point{};
    frame.used = 0;
    frame.changed = 0;
    Source ghost{};
    bool individual = false;
    if (placement) {
        if (!g_gridBuildingTypes || g_igiSelectedBuildingIndex >= g_gridBuildingTypeCount)
            return;
        auto &t = g_gridBuildingTypes[g_igiSelectedBuildingIndex];
        ghost = building(t, g_igiMouseTileX - t.width / 2 + 1, g_igiMouseTileY - t.height / 2 + 1, true);
        frame.preview(t, ghost);
    } else {
        // Igievnt_SelectBuilding puts a defense's turrets in the unit list
        // instead of selecting the structure. Confirm the reverse attachment
        // before treating a unit destination as a parent (Build.c 0xc47a0).
        auto body = [](const Building &b) {
            if (frame.hint) {
                if (b.visionRange)
                    frame.keys |= Vision;
                return;
            }
            auto s = building(*b.type, b.tileX, b.tileY, false);
            s.sight = b.visionRange;
            frame.add(s);
        };
        const Building *lastParent = nullptr;
        int selected = 0;
        for (auto node = g_igiSelectedUnits.head; node; node = node->next) {
            auto u = friendly(node->id);
            if (!u)
                continue;
            auto link = u->destinationBuilding;
            auto b = link.building;
            bool turret = false;
            if (b && link.id != -1 && b->id == link.id && b->team == g_viewTeam && b->type) {
                for (int i = 0; i < 4; ++i)
                    if (b->attachedUnits[i].unit == u && b->attachedUnits[i].id == u->id)
                        turret = true;
                if (turret && b != lastParent) {
                    body(*b);
                    lastParent = b;
                    ++selected;
                }
            }
            if (!turret)
                ++selected;
            frame.live(*u);
        }
        auto b = g_igiSelectedBuilding;
        if (b && b->team == g_viewTeam && b->type && b->id != -1) {
            body(*b);
            for (int i = 0; i < 4; ++i)
                if (auto u = friendly(b->attachedUnits[i]))
                    frame.live(*u);
        }
        individual = selected > 1 && selected <= 5;
    }
    if (frame.hint && frame.keys) {
        if (frame.hintEnd == Clock::time_point{})
            frame.hintEnd = Clock::now() + std::chrono::seconds(4);
        frame.legend.draw(frame.keys, nullptr, true);
        return;
    }
    if (!frame.used)
        return;
    auto ready = profile ? Clock::now() : Clock::time_point{};
    paint(frame.cache, frame.used, individual, placement ? &ghost : nullptr);
    auto painted = profile ? Clock::now() : Clock::time_point{};
    if (!placement)
        frame.discovered = true;
    frame.legend.draw(frame.keys, placement ? &ghost : nullptr);
    if (profile) {
        auto evaluation = std::chrono::duration<double, std::micro>(ready - start).count();
        auto elapsed = std::chrono::duration<double, std::micro>(Clock::now() - start).count();
        auto &s = frame.cache[0].source;
        std::fprintf(stderr,
                     "[range] sources=%zu changed=%d placement=%d origin=%d,%d weapons=%d sight=%d span=%d "
                     "eval=%.2f us=%.2f legend=%.2f keys=%u\n",
                     frame.used, frame.changed, placement, s.x, s.y, s.count, s.sight, BattleSpan(),
                     evaluation, elapsed,
                     std::chrono::duration<double, std::micro>(Clock::now() - painted).count(), frame.keys);
    }
}
} // namespace ranges
