// Run the original line, checkShot and fog kernels against a private map.
// Only their external allocation, target and visibility sinks are fixtures.
#include "battle_camera.h"
#include "building_full.h"
#include "display.h"
#include "font_draw.h"
#include "graph_draw.h"
#include "map_element.h"
#include "part_type.h"
#include "projectile_layout.h"
#include "range_legend.h"
#include "team_data.h"
#include "unit.h"
#include "unit_part.h"
#include "unit_type.h"
#include <algorithm>
#include <cassert>
#include <climits>
#include <cstdlib>
#include <cstring>

using namespace ranges;
namespace {
int span = 448;
unsigned char pixels[640 * 480];
GraphBitmap screen{pixels, 1, 640, 480};
GraphClipRect clip{0, 32, 448, 448};
AimPoint destination;
int targetHeight;
bool hide, menu, held = true, focused = true;
GraphClipRect panel{};
int labelsDrawn;
} // namespace
struct UnitListNode {
    UnitId id;
    UnitListNode *next;
};
display::Settings options;
const display::Settings &display::current() {
    return options;
}
bool dr_display_menu_active() {
    return menu;
}
int BattleSpan() {
    return span;
}
extern "C" {
extern MapElement **g_mapElementRows;
int g_viewTeam, g_igiCapturedZone, g_igiOrderMode, g_gridBuildingTypeCount = 1;
BuildingType *g_gridBuildingTypes;
unsigned short g_igiSelectedBuildingIndex, g_igiMouseTileX, g_igiMouseTileY;
Building *g_igiSelectedBuilding;
UnitList g_igiSelectedUnits;
unsigned char g_bypassTileVisibility;
int g_igiMouseX = 420, g_igiMouseY = 200;
unsigned char g_paletteRemaps[256];
void dr_sdl_video_world_panel(int l, int t, int r, int b) {
    panel = {l, t, r - l, b - t};
    labelsDrawn = 0;
}
int Font_GetHeight(int) {
    return 14;
}
int Font_MeasureText(const unsigned char *s, int) {
    return 5 * int(std::strlen(reinterpret_cast<const char *>(s)));
}
void provisional_sub_5a900(int x, int y, const unsigned char *s, int, int font, const unsigned char *,
                           const GraphClipRect *bounds, GraphBitmap *) {
    assert(font == 1 && x >= bounds->x && y >= bounds->y);
    assert(x + Font_MeasureText(s, font) <= bounds->x + bounds->width);
    assert(y + Font_GetHeight(font) <= bounds->y + bounds->height);
    ++labelsDrawn;
}
bool dr_range_focused() {
    return focused;
}
bool dr_range_key() {
    return held;
}
int UnitId_IsValid(UnitId *) {
    return 0;
}
int g_mapWidth = 53, g_mapHeight = 47, g_mapViewX = 0, g_mapViewY = 0;
GraphRgb g_graphPalette[256];
GraphClipRect *g_graphWorldClip = &clip;
GraphBitmap *Graph_GetDrawBitmap() {
    return &screen;
}
int altitude[67][20];
unsigned char g_fogLowEnabled = 1, g_fogHighEnabled = 1;
unsigned short **g_teamVisibleTiles[9], **g_teamHighVisibilityTiles[9];
TeamData g_teamData[9];
const char *g_reportFile, *g_errorFile;
int g_reportLine, g_errorLine;
void Game_Assert(int, const char *, const char *) {
    std::abort();
}
unsigned char Game_Report(int, const char *, ...) {
    std::abort();
}
unsigned Game_Error(int, const char *, ...) {
    std::abort();
}
void Game_ReportStack() {
    std::abort();
}
void Save_RegisterBlock(int, void *, int, unsigned) {}
void *Game_AllocateZeroed(unsigned n, unsigned size) {
    return std::calloc(n, size);
}
void Game_FreeSlot(void *p) {
    std::free(*static_cast<void **>(p));
}
unsigned char Line_Initialize();
void Line_Shutdown();
int Target_IsValid(ProjectileTarget *) {
    return 1;
}
void Target_TilePosition(ProjectileTarget *, AimPoint *p) {
    *p = destination;
}
int Target_TerrainModifier(ProjectileTarget *) {
    return targetHeight;
}
int Target_VisibleToTeam(ProjectileTarget *, int) {
    return 1;
}
int checkShot(SquadMember *, WeaponDefinition *, ProjectileTarget *, int);
unsigned char Team_HasMutualRelationship(int, int, int) {
    return 0;
}
void Mapgrid_MarkDirtyRect(int, int, int, int, int) {}
struct Bytemap {
    unsigned char data[39 * 39];
};
unsigned char *Bytemap_GetBytes(Bytemap *p) {
    return p->data;
}
struct FogCoverage {
    Bytemap *lowMap;
    unsigned char lowMask, pad05[3];
    Bytemap *highMap;
    unsigned char highMask, pad0d[3];
    int teamMask, x, y, radius;
};
void Fog_AddBuildingCoverageAt(int, int, int, int, FogCoverage *, int, Building *);
void Fog_AddCoverage(int, int, int, int, FogCoverage *, int);
}
static int sample(int x, int y) {
    if (x < 0 || x >= g_mapWidth || y < 0 || y >= g_mapHeight)
        return -2;
    if (hide && x == 23)
        return -1;
    return g_mapElementRows[y][x].words[6] & 31;
}
static void testLegend() {
    Source s{};
    assert(!entries(s));
    s.sight = 5;
    assert(entries(s) == Vision);
    s.count = 1;
    s.weapons[0] = {0, 8, true, false, false};
    assert(entries(s) == (Vision | Attack | OpenFire | Obstructed));
    s.weapons[0] = {3, 45, true, false, true};
    assert(entries(s) == (Vision | Attack | Minimum | OpenFire));
    s.weapons[0] = {0, 7, false, true, false};
    assert(entries(s) == (Vision | AntiAir | OpenFire | Obstructed));
    s.weapons[1] = s.weapons[2] = {3, 9, true, true, false};
    s.count = 3;
    assert(entries(s) == 63);
    g_graphPalette[4] = {14, 61, 19};
    g_graphPalette[5] = {21, 37, 63};
    g_graphPalette[6] = {10, 60, 60};
    g_graphPalette[7] = {62, 14, 9};
    g_graphPalette[8] = {63, 42, 4};
    Legend legend;
    for (span = 448; span <= 1344; ++span) {
        legend.draw(entries(s), nullptr);
        assert(panel.x == 8 && panel.y == 419 && panel.width == 185 && panel.height == 53);
        assert(labelsDrawn == 6);
    }
    span = 448;
    for (int i = 0; i < 22; ++i) {
        assert(pixels[430 * 640 + 15 + i] == 4);
        assert((pixels[430 * 640 + 114 + i] == 8) == (i % 6 < 4));
        assert((pixels[445 * 640 + 15 + i] == 5) == (i % 8 < 4));
        assert((pixels[445 * 640 + 114 + i] == 6) == (i % 4 < 2));
    }
    assert(pixels[456 * 640 + 116] == 7);
    g_igiMouseX = 80;
    g_igiMouseY = 460;
    legend.draw(Vision, nullptr);
    assert(panel.y == 180 && labelsDrawn == 1);
    g_igiMouseY = 425;
    legend.draw(Vision, nullptr);
    assert(panel.y == 180);
    g_igiMouseY = 250;
    Source ghost{};
    ghost.left = 1;
    ghost.top = 16;
    ghost.height = 3;
    legend.draw(Vision, &ghost);
    assert(panel.y == 180);
    legend.draw(Vision, nullptr);
    assert(panel.y == 449);
    clip.width = 45;
    panel = {};
    legend.draw(Vision, nullptr);
    assert(!panel.width);
    clip.width = 448;
    std::memset(pixels, 0, sizeof pixels);
    std::memset(g_graphPalette, 0, sizeof g_graphPalette);
}
int main() {
    testLegend();
    assert(Line_Initialize());
    for (int k = 0; k < 67; ++k)
        for (int d = 0; d < 20; ++d)
            altitude[k][d] = d ? int(double(k - 33) / d * 65536) : INT_MIN;
    UnitType type{};
    SquadMember u{};
    u.type = &type;
    u.field08 = 1;
    u.flags = 0x40;
    WeaponDefinition gun{}, aa{};
    gun.canShootGround = 1;
    gun.maxRangeTiles = 13;
    gun.minRangeTiles = 3;
    aa.canShootFlyers = 1;
    aa.maxRangeTiles = 8;
    PartType part{};
    part.weapons[0].weapon = &gun;
    part.weapons[1].weapon = &aa;
    part.weaponCount = 2;
    Coverage c;
    Source s{};
    s.mode = 1;
    s.x = u.x = 20;
    s.y = u.y = 20;
    s.sight = 19;
    s.add(&part);
    assert(s.count == 2 && s.weapons[0].minimum == 3 && s.weapons[1].air);
    assert(c.update(s, 53, sample));
    assert(!c.update(s, 53, sample));
    assert(c.at(3, 0) & Dead);
    assert(c.at(4, 0) & Clear);
    assert(c.at(8, 0) & AirClear);
    assert(!(c.at(9, 0) & Air));
    g_mapElementRows[20][23].words[6] = 6;
    assert(c.update(s, 53, sample));
    assert(c.at(3, 0) & Ground);
    assert(c.at(6, 0) & Blocked);
    assert(!(c.at(6, 0) & Sight));
    hide = true;
    assert(c.update(s, 53, sample));
    assert(c.at(6, 0) & Unknown);
    auto previous = c.tiles;
    g_mapElementRows[20][23].words[6] = 0;
    g_mapElementRows[20][23].words[0] = 123;
    assert(!c.update(s, 53, sample) && previous == c.tiles);
    hide = false;
    assert(c.update(s, 53, sample) && (c.at(6, 0) & Sight));
    for (int scenario = 0; scenario < 6; ++scenario) {
        s.mode = u.field08 = scenario == 2 ? 0 : scenario == 3 ? 2 : scenario == 4 ? 3 : 1;
        for (int y = 0; y < 47; ++y)
            for (int x = 0; x < 53; ++x)
                g_mapElementRows[y][x].words[6] = scenario == 0   ? 0
                                                  : scenario == 1 ? x / 4
                                                  : scenario == 2 ? (x == y ? 9 : 1)
                                                  : scenario == 3 ? (x < 21 ? 12 : 0)
                                                                  : (x * 13 + y * 7 + x * y) % 14;
        gun.unknown9f[2] = s.weapons[0].indirect = scenario == 5;
        assert(c.update(s, 53, sample) || !scenario);
        Bytemap low{}, high{};
        FogCoverage fog{};
        fog.lowMap = &low;
        fog.highMap = &high;
        fog.lowMask = fog.highMask = 1;
        Fog_AddCoverage(20, 20, 19, s.mode == 0 ? 16 : sample(20, 20) + 1, &fog, 0);
        ProjectileTarget target{};
        for (int y = -18; y <= 18; ++y)
            for (int x = -18; x <= 18; ++x) {
                int m = c.at(x, y);
                assert(bool(m & Sight) == bool(low.data[760 + y * 39 + x]));
                destination = {20 + x, 20 + y};
                targetHeight = sample(20 + x, 20 + y) + 1;
                assert(bool(m & Clear) == (checkShot(&u, &gun, &target, 0) == 0));
                targetHeight = 16;
                assert(bool(m & AirClear) == (checkShot(&u, &aa, &target, 0) == 0));
            }
    }
    s.x = 1;
    s.y = 1;
    s.count = 0;
    assert(c.update(s, 53, sample) && (c.at(0, 0) == Sight));
    std::vector<Coverage> group(24, c);
    for (int n : {448, 513, 896, 1103, 1344}) {
        span = n;
        std::memset(pixels, 0, sizeof pixels);
        paint(group, group.size(), false, nullptr);
        int drawn = 0;
        for (int y = 0; y < 480; ++y)
            for (int x = 0; x < 640; ++x)
                if (pixels[y * 640 + x]) {
                    assert(x < 448 && y >= 32);
                    ++drawn;
                }
        assert(drawn);
    }
    // A single covered tile must project to the same boundaries through
    // every intermediate zoom step, with the logical top margin preserved.
    group.resize(1);
    auto &single = group.front();
    single.radius = 0;
    single.tiles = {Ground};
    single.source.x = single.source.y = 15;
    g_mapViewX = 11;
    g_mapViewY = 13;
    for (span = 448; span <= 1344; ++span) {
        std::memset(pixels, 0, sizeof pixels);
        paint(group, 1, false, nullptr);
        int x = BattleScreenX(348 - 11), y = BattleScreenY(348 - 13 + 32);
        assert(pixels[y * 640 + x] && !pixels[y * 640 + x - 1] && !pixels[(y - 1) * 640 + x]);
    }
    // Two competing results for the same tile. A clear shot wins over
    // another unit's dead zone, obstruction and unknown ray.
    span = 448;
    g_graphPalette[1] = {14, 61, 19};
    g_graphPalette[2] = {62, 14, 9};
    g_graphPalette[3] = {63, 42, 4};
    single.tiles = {Ground | Clear};
    std::memset(pixels, 0, sizeof pixels);
    paint(group, 1, false, nullptr);
    std::vector<unsigned char> clear(pixels, pixels + sizeof pixels);
    group.resize(24, group.front());
    for (int i = 1; i < 24; ++i)
        group[i].tiles[0] = i % 3 == 0 ? Dead : i % 3 == 1 ? Ground | Blocked : Ground | Unknown;
    std::memset(pixels, 0, sizeof pixels);
    paint(group, 24, false, nullptr);
    assert(std::equal(clear.begin(), clear.end(), pixels));

    // Compare a two-turret hypothetical footprint with real attached
    // units. Keep the live handles untouched even if stale.
    span = 448;
    g_mapViewX = g_mapViewY = 264;
    unsigned short plane[47][53], *rows[47];
    for (int y = 0; y < 47; ++y) {
        rows[y] = plane[y];
        for (int x = 0; x < 53; ++x) {
            plane[y][x] = 0x8001;
            g_mapElementRows[y][x].words[6] = 2;
            g_mapElementRows[y][x].words[2] = 1;
        }
    }
    g_teamVisibleTiles[0] = rows;
    auto render = [](bool placement) {
        std::memset(pixels, 0, sizeof pixels);
        draw(placement);
        return std::vector<unsigned char>(pixels, pixels + sizeof pixels);
    };
    std::vector<unsigned char> blank(sizeof pixels);
    BuildingType tower{};
    g_gridBuildingTypes = &tower;
    unsigned char pairs[] = {1, 2, 1, 1, 1, 2, 1, 1};
    struct Effect {
        const char *name;
        short width, height;
        unsigned char *cells;
    } effect{"test", 2, 2, pairs};
    tower.effects = &effect;
    tower.width = tower.height = 2;
    tower.visionRange = 7;
    tower.high22c = 2;
    type.partinfo.count = 1;
    type.partinfo.types[0] = &part;
    type.moveMode = 1;
    tower.turrets[0] = {0, 0, &type};
    tower.turrets[1] = {24, 24, &type};
    g_igiMouseTileX = g_igiMouseTileY = 20;
    gun.unknown9f[2] = 0;
    gun.maxRangeTiles = 5;
    auto preview = render(true);
    assert(preview != blank);
    Building b{};
    b.type = &tower;
    b.tileX = b.tileY = 20;
    b.visionRange = 7;
    g_igiSelectedBuilding = &b;
    UnitPart live{};
    live.type = &part;
    u.id = 33;
    u.parts = &live;
    u.flags = 2;
    u.health = 1;
    SquadMember second = u;
    second.x = second.y = 21;
    second.id = 34;
    b.attachedUnits[0] = {&u, 33};
    b.attachedUnits[1] = {&second, 34};
    b.attachedUnits[2] = {&second, 99};
    for (int y = 20; y < 22; ++y)
        for (int x = 20; x < 22; ++x)
            g_mapElementRows[y][x].words[6] = x == 20 ? 4 : 3;
    auto built = render(false);
    assert(b.attachedUnits[2].id == 99 && b.attachedUnits[2].unit == &second);
    for (int y = 32; y < 480; ++y)
        for (int x = 0; x < 448; ++x) {
            int wx = x + 264, wy = y - 32 + 264;
            if (wx < 468 || wx >= 516 || wy < 468 || wy >= 516)
                assert(preview[y * 640 + x] == built[y * 640 + x]);
        }
    Source body{};
    body.mode = BuildingMode;
    body.modifier = 2;
    body.sight = 7;
    body.x = body.y = 21;
    body.left = body.top = 20;
    body.width = body.height = 2;
    body.offsets = {2, 1, 2, 1};
    c.update(body, 53, sample);
    Bytemap low{}, high{};
    FogCoverage fog{};
    fog.lowMap = &low;
    fog.highMap = &high;
    fog.lowMask = fog.highMask = 1;
    Fog_AddBuildingCoverageAt(21, 21, 7, 5, &fog, 0, &b);
    for (int y = -7; y <= 7; ++y)
        for (int x = -7; x <= 7; ++x)
            assert(bool(c.at(x, y) & Sight) == bool(low.data[760 + y * 39 + x]));
    b.team = 1;
    assert(render(false) == blank);
    g_igiSelectedBuilding = nullptr;
    UnitListNode node{{&u, 33}, nullptr};
    g_igiSelectedUnits = {1, &node, &node};
    b.team = 0;
    u.destinationBuilding = second.destinationBuilding = {&b, b.id};
    UnitListNode neighbor{{&second, 34}, nullptr};
    node.next = &neighbor;
    g_igiSelectedUnits = {2, &node, &neighbor};
    assert(render(false) == built);
    node.next = nullptr;
    g_igiSelectedUnits = {1, &node, &node};
    u.destinationBuilding = {};
    g_igiCapturedZone = 1;
    assert(render(false) == blank);
    g_igiCapturedZone = 0;
    g_igiOrderMode = 4;
    assert(render(false) == blank);
    g_igiOrderMode = 0;
    reset();
    held = false;
    auto hint = render(false);
    assert(hint != blank && labelsDrawn == 1);
    menu = true;
    assert(render(false) == blank);
    menu = false;
    held = true;
    auto selected = render(false);
    assert(labelsDrawn == 5 && selected != hint);
    held = false;
    assert(render(false) == blank);
    options.range = display::Range::Always;
    assert(render(false) == selected);
    focused = false;
    assert(render(false) == blank && render(true) == blank);
    focused = true;
    assert(render(false) == selected);
    options.range = display::Range::Off;
    assert(render(false) == blank && render(true) == blank);
    options.range = display::Range::Smart;
    reset();
    assert(render(false) == hint);
    held = true;
    assert(selected != blank);
    ++u.x;
    assert(render(false) != selected);
    plane[20][23] = 0;
    auto hidden = render(false);
    g_mapElementRows[20][23].words[6] = 15;
    g_mapElementRows[20][23].words[0] = 7;
    assert(render(false) == hidden);
    plane[20][23] = 0x8000;
    assert(render(false) == hidden);
    plane[20][23] = 0x8001;
    assert(render(false) != hidden);
    u.teamIndex = 1;
    assert(render(false) == blank);
    u.teamIndex = 0;
    u.flags = 0;
    assert(render(false) == blank);
    u.flags = 2;
    u.id = -1;
    assert(render(false) == blank && node.id.id == 33);
    reset();
    Line_Shutdown();
}
