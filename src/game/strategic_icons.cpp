#include "strategic_icons.h"
#include "battle_camera.h"
#include "building_full.h"
#include "display.h"
#include "graph_draw.h"
#include "part_type.h"
#include "sortdisp.h"
#include "team_data_full.h"
#include "unit.h"
#include "unit_part_draw.h"
#include "unit_type.h"
#include <algorithm>
#include <cstring>
#include <cstdlib>
#include <string_view>
#include <vector>

extern "C" {
extern int g_viewTeam, g_mapViewX, g_mapViewY, g_unitTypeCount;
extern UnitType g_unitTypes[200];
extern GraphClipRect *g_graphWorldClip;
extern GraphRgb g_graphPalette[256];
extern Building *g_igiSelectedBuilding;
extern UnitList g_igiSelectedUnits;
void __fastcall UnitTeamIterator_StartAll(void *);
SquadMember *__fastcall UnitTeamIterator_Next(void *);
void __fastcall BuildTeamIterator_Start(void *, int, int);
Building *__fastcall BuildTeamIterator_Next(void *);
int __fastcall MapTile_IsVisible(int, int, int);
}

struct UnitListNode {
    UnitId id;
    UnitListNode *next;
};
extern "C" int IgiDisp_ControlGroup(const void *);

namespace strategic {
bool active() {
    if (unsigned(g_viewTeam) >= 9) return false;
    const auto &s = display::current();
    const int percent = (BattleSize * 100 + BattleSpan() / 2) / BattleSpan();
    return s.icons == display::Icons::Always || (s.icons == display::Icons::Automatic && percent <= s.iconZoom);
}

namespace {
enum Kind { Infantry, Vehicle, Aircraft, Scout, Rig, Freight, Defence, Factory, Power, Structure };
// Five rows, most significant bit on the left. Leave a band of team color around the silhouette.
constexpr unsigned char symbols[][5] = {
    {17, 10, 4, 10, 17}, {14, 17, 17, 17, 14}, {4, 14, 31, 4, 14},   {4, 10, 21, 10, 4}, {4, 4, 31, 4, 4},
    {4, 14, 31, 31, 14}, {21, 31, 14, 14, 31}, {16, 21, 31, 21, 31}, {6, 12, 31, 6, 12}, {4, 14, 31, 17, 31}};
constexpr unsigned short badges[] = {0x7b6f, 0x2c97, 0x73e7, 0x73cf, 0x5bc9, 0x79cf,
                                     0x79ef, 0x7249, 0x7bef, 0x7bcf, 0x05d0};
Kind classify(const UnitType &t) {
    if (t.flags & 0x100) return Rig;
    if (t.buildingSrcDstCount > 0) return Freight;
    if (t.moveMode == 0) return Aircraft;
    // There is no scout flag. Scout tanks lack morphing, while snipers
    // and saboteurs can also camouflage themselves.
    if (std::string_view(t.name, sizeof t.name).find("Scout") != std::string_view::npos ||
        ((t.flags & 2) && !(t.flags & (0x80 | 0x10000000))))
        return Scout;
    if (t.flags & 0x400) return Infantry;
    return t.moveMode == 2 ? Defence : Vehicle;
}
Kind classify(const BuildingType &t) {
    if (t.flags & 0x40) return Factory;
    for (const auto &turret : t.turrets)
        if (turret.unitType) return Defence;
    return t.powerProduced > 0 ? Power : Structure;
}

// Unit_ApplyDisguise changes the draw record without changing unit->type.
// Match the displayed sprite, never the spy's actual abilities or pending order.
const UnitType *appearance(const SquadMember &u) {
    if (u.teamIndex == g_viewTeam || u.specialMode != 2) return u.type;
    auto sprite = partDrawView(u.parts).draw.sprite;
    for (int i = 0; sprite && i < g_unitTypeCount; ++i) {
        const auto &t = g_unitTypes[i];
        if (!(t.flags & 8) || !t.partinfo.count || !t.partinfo.types[0]) continue;
        Sprite *base;
        std::memcpy(&base, t.partinfo.types[0]->unknown00 + 0x10, sizeof base);
        if (sprite == base) return &t;
    }
    return nullptr;
}

struct Point {
    int x, y;
};
Point project(int x, int y) { return {BattleScreenX(x - g_mapViewX), BattleScreenY(y - g_mapViewY + 32)}; }
bool onScreen(Point p) { return p.x >= 0 && p.y >= 32 && p.x < BattleWidth() && p.y < 480; }

// Keep the same 11px marker across zoom levels. Only shrink close pairs.
// Each cell holds a chain of indices for this pass. No pointers are used
// across frames or for a later input event.
struct Marker {
    SquadMember *unit;
    Point p;
    const UnitType *type;
    int radius, next;
};
template <class Visit> void visitUnits(Visit visit) {
    constexpr int cell = 11;
    int heads[480 / cell + 3][BattleLayout::maximum / cell + 3]{};
    static std::vector<Marker> markers;
    unsigned iter[16];
    UnitTeamIterator_StartAll(iter);
    while (auto u = UnitTeamIterator_Next(iter)) {
        if (!(u->flags & 2) || !u->type || u->health <= 0 || !u->parts || !u->parts->display ||
            !u->parts->display->field0Bit24 || !u->visibleToTeam[g_viewTeam] ||
            u->displayTeamForViewer[g_viewTeam] >= 9 || (u->specialMode == 3 && u->teamIndex != g_viewTeam))
            continue;
        auto link = u->destinationBuilding;
        if (link.building && link.id != -1 && link.building->id == link.id) {
            bool attached = false;
            for (auto id : link.building->attachedUnits)
                if (id.unit == u && id.id == u->id) attached = true;
            if (attached) continue;
        }
        int xy[2];
        std::memcpy(xy, u->unknown134, sizeof xy);
        auto p = project(xy[0], xy[1]);
        if (!onScreen(p)) continue;
        auto type = appearance(*u);
        if (!type) continue;
        int col = p.x / cell + 1, row = p.y / cell + 1;
        int radius = 5;
        for (int y = row - 1; y <= row + 1; ++y) {
            for (int x = col - 1; x <= col + 1; ++x) {
                for (int i = heads[y][x]; i; i = markers[i - 1].next) {
                    auto &other = markers[i - 1];
                    int space = std::max(std::abs(p.x - other.p.x), std::abs(p.y - other.p.y));
                    int limit = std::max(3, (space - 1) / 2);
                    radius = std::min(radius, limit);
                    other.radius = std::min(other.radius, limit);
                }
            }
        }
        markers.push_back({u, p, type, radius, heads[row][col]});
        heads[row][col] = int(markers.size());
    }
    for (const auto &m : markers)
        visit(m.unit, m.p, *m.type, m.radius);
    markers.clear();
}

struct Canvas {
    GraphBitmap &bmp;
    GraphClipRect clip;
    void dot(int x, int y, int color) {
        if (x >= clip.x && y >= clip.y && x < clip.x + clip.width && y < clip.y + clip.height)
            bmp.pixels[y * bmp.width + x] = color;
    }
    void icon(Point p, int r, Kind kind, int team, bool selected, int health, int maximum, int badge) {
        int color = team == 8 ? 24 : int(g_teamData[team].paletteRamp & 255);
        auto rgb = g_graphPalette[color];
        // The engine palette has six bits per channel.
        int fg = 3 * rgb.red + 6 * rgb.green + rgb.blue > 250 ? 1 : 15;
        for (int y = -r; y <= r; ++y) {
            for (int x = -r; x <= r; ++x) {
                bool edge = std::abs(x) == r || std::abs(y) == r;
                bool mark = std::abs(x) <= 2 && std::abs(y) <= 2 && (symbols[kind][y + 2] & (16 >> (x + 2)));
                dot(p.x + x, p.y + y, edge ? (selected ? 15 : 1) : mark ? fg : color);
            }
        }
        if (maximum > 0 && (selected || health < maximum)) {
            int width = std::clamp(int(2LL * r * health / maximum), 1, 2 * r);
            int ink = width <= r / 2 ? 22 : width <= r ? 24 : 25;
            for (int x = -r; x <= r; ++x)
                dot(p.x + x, p.y - r - 1, x + r < width ? ink : 1);
        }
        if (badge >= 0) {
            for (int y = -1; y <= 5; ++y)
                for (int x = -1; x <= 3; ++x) {
                    bool lit = x >= 0 && x < 3 && y >= 0 && y < 5 && (badges[badge] & (1 << (14 - y * 3 - x)));
                    dot(p.x + r + x, p.y - r + y - 2, lit ? 15 : 1);
                }
        }
    }
};
} // namespace

SquadMember *pick(int x, int y) {
    if (!active() || !onScreen({x, y})) return nullptr;
    SquadMember *hit = nullptr;
    int best = 100;
    visitUnits([&](SquadMember *u, Point p, const UnitType &, int r) {
        int dx = x - p.x, dy = y - p.y;
        if (std::abs(dx) <= r && std::abs(dy) <= r && dx * dx + dy * dy <= best) {
            hit = u;
            best = dx * dx + dy * dy;
        }
    });
    return hit;
}

void draw() {
    if (!active()) return;
    auto bmp = Graph_GetDrawBitmap();
    if (!bmp || !bmp->pixels || !g_graphWorldClip) return;
    // The classic bitmap also contains the top bar and dock.
    auto clip = *g_graphWorldClip;
    int right = std::min({clip.x + clip.width, bmp->width, BattleWidth()});
    int bottom = std::min({clip.y + clip.height, bmp->height, BattleLayout::height});
    clip.x = std::max(0, clip.x);
    clip.y = std::max(BattleLayout::top, clip.y);
    clip.width = right - clip.x;
    clip.height = bottom - clip.y;
    Canvas c{*bmp, clip};
    unsigned iter[16];
    BuildTeamIterator_Start(iter, 0, 7);
    while (auto b = BuildTeamIterator_Next(iter)) {
        if (!b->type || unsigned(b->team) >= 8 || b->health <= 0) continue;
        const auto &t = *(b->team != g_viewTeam && b->type->original ? b->type->original : b->type);
        auto p = project(b->tileX * 24 + (t.width - 1) * 12, b->tileY * 24 + (t.height - 1) * 12);
        if (!onScreen(p) || !MapTile_IsVisible(b->tileX + t.width / 2, b->tileY + t.height / 2, g_viewTeam))
            continue;
        int r = std::min(t.width, t.height) == 1 ? std::min(6, (24 * BattleSize / BattleSpan() - 1) / 2) : 6;
        c.icon(p, r, classify(t), b->team, b == g_igiSelectedBuilding, b->health, t.maxHealth, -1);
    }
    // Avoid walking the selected list once for each visible unit.
    static std::vector<int> selection;
    selection.clear();
    for (auto n = g_igiSelectedUnits.head; n; n = n->next)
        selection.push_back(n->id.id);
    std::sort(selection.begin(), selection.end());
    // One badge per group per neighborhood keeps packed rows readable.
    unsigned badgesShown[480 / 32][BattleLayout::maximum / 32 + 1]{};
    visitUnits([&](SquadMember *u, Point p, const UnitType &t, int r) {
        bool selected =
            u->teamIndex == g_viewTeam && std::binary_search(selection.begin(), selection.end(), u->id);
        int badge = -1;
        if (selected) {
            int group = IgiDisp_ControlGroup(u);
            if (group >= 0) badge = (group + 1) % 10;
            if (group == -2) badge = 10;
            if (badge >= 0) {
                auto &shown = badgesShown[p.y / 32][p.x / 32];
                if (shown & (1u << badge))
                    badge = -1;
                else
                    shown |= 1u << badge;
            }
        }
        c.icon(p, r, classify(t), u->displayTeamForViewer[g_viewTeam], selected, u->health, t.maxHealth, badge);
    });
}
} // namespace strategic
