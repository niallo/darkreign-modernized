#include "battle_interaction.h"
#include "pending_event.h"
#include "trail.h"
#include "unit.h"
#include "strategic_icons.h"
#include "building_full.h"
#include "display.h"
#include "graph_draw.h"
#include "part_type.h"
#include "sortdisp.h"
#include "team_data_full.h"
#include "unit_part_draw.h"
#include "unit_type.h"

#include <cassert>
#include <cstring>

namespace {
int testSpan = BattleSize;
bool testPanning = false;
bool testWasd = false;
unsigned char testKeys[256] = {};
SquadMember unit{};
int pickX, pickY;
int left, top, right, bottom;
int minimapUpdates;
}

int BattleSpan() { return testSpan; }
bool BattleIsPanning() { return testPanning; }
bool BattleWasdPanKeys(int &up, int &left, int &down, int &right) {
    if (!testWasd) return false;
    up = 0x11; left = 0x1e; down = 0x1f; right = 0x20;
    return true;
}

// Link the game event, selection, scrolling and picking code to a one-unit
// fixture. Only the surrounding UI, occupant list and final selection sink
// are substituted.
extern "C" {
int g_mapWidth = 160, g_mapHeight = 120, g_viewTeam = 0;
extern int g_mapViewX, g_mapViewY, g_mapViewTileX, g_mapViewTileY;
extern int g_mapViewRemainderX, g_mapViewRemainderY;
int g_igiCapturedZone, g_igiOrderMode, g_igiActiveZone = 0x25;
int g_igiMouseX, g_igiMouseY, g_igiInputMouseX, g_igiInputMouseY;
int g_igiInputEventType, igi_346fcc, igi_346fe4;
TrailList g_igiPendingTrail;
TrailList *g_igiSelectedTrail;
int g_igiEventZone, g_igiEventKeyCode;
unsigned char g_igiEventKeyChar, g_igiEventProcessed, g_igiScrolledThisTick;
unsigned short g_igiScrollSpeed, g_igiMouseTileX, g_igiMouseTileY;
unsigned short igi_346fd4, igi_346fd6, igi_346fd8, igi_346fda;
void *igi_346fdc, *igi_346fe0;

void __fastcall IgiEvnt_DispatchInputEvent(const PendingEvent *);
void __fastcall MapView_JumpToPosition(int, int);
void __fastcall IgiEvnt_ScrollMap(int, int, int, int);
void __fastcall IgiEvnt_SelectUnitsInPixelBox(int, int, int, int, UnitType *);

void __fastcall IgiEvnt_SelectUnitsInBox(int x, int y, int x2, int y2, UnitType *) {
    left = x; top = y; right = x2; bottom = y2;
}
SquadMember *__fastcall Unit_AtTile(int level, int x, int y) {
    return !level && x == unit.x && y == unit.y ? &unit : nullptr;
}
void *__fastcall MapView_FindBuildingAtPixel(int x, int y) {
    pickX = x; pickY = y;
    return nullptr;
}
TrailWaypoint *__fastcall provisional_Trail_c_routine_at_0x56f40(TrailList *trail, int x, int y) {
    assert(trail == &g_igiPendingTrail);
    return x == unit.x && y == unit.y ? trail->head : nullptr;
}
void __fastcall IgiMinimap_KeepViewportVisible() { ++minimapUpdates; }
int __fastcall IgiZone_FindAtPoint(int x, int y) { return x < 448 && y >= 32 ? 0x25 : 0; }
int __fastcall Input_IsScanCodeDown(int code) { return (code >= 0 && code < 256) ? testKeys[code] : 0; }
void __fastcall IgiZone_RefreshSlider(int) {}
void __fastcall IgiZone_DispatchEvent(int, int) {}
void __fastcall IgiEvnt_HandleKeyEvent() { assert(false); }
int __fastcall Minimap_ScreenToTileX(int) { assert(false); return 0; }
int __fastcall Minimap_ScreenToTileY(int) { assert(false); return 0; }
}

struct UnitListNode {
    UnitId id;
    UnitListNode *next;
};
static display::Settings settings;
const display::Settings &display::current() { return settings; }
static unsigned char pixels[480][640];
static GraphBitmap bitmap{pixels[0], 1, 640, 480};
static GraphClipRect clip{0, 32, 448, 448};
static Building building;
static bool visible;
extern "C" {
GraphBitmap *Graph_GetDrawBitmap() { return &bitmap; }
GraphClipRect *g_graphWorldClip = &clip;
GraphRgb g_graphPalette[256];
TeamData g_teamData[9];
Building *g_igiSelectedBuilding;
UnitList g_igiSelectedUnits;
UnitType g_unitTypes[200];
int g_unitTypeCount;
int IgiDisp_ControlGroup(const void *) { return 0; }
void UnitTeamIterator_StartAll(unsigned *i) { *i = 0; }
SquadMember *UnitTeamIterator_Next(unsigned *i) { return (*i)++ ? nullptr : &unit; }
void BuildTeamIterator_Start(unsigned *i, int, int) { *i = 0; }
Building *BuildTeamIterator_Next(unsigned *i) { return (*i)++ ? nullptr : &building; }
int MapTile_IsVisible(int, int, int) { return visible; }
}

static void click(int x, int y) {
    PendingEvent event{};
    event.x = x;
    event.y = y;
    event.flags = 0x200;
    IgiEvnt_DispatchInputEvent(&event);
}

static void testIcons() {
    assert(!strategic::active());
    settings.icons = display::Icons::Always;
    assert(strategic::active());
    testSpan = BattleMaxSpan;
    settings.icons = display::Icons::Off;
    assert(!strategic::active());
    settings.icons = display::Icons::Automatic;
    settings.iconZoom = 33;
    assert(strategic::active());
    testSpan = 896;
    assert(!strategic::active());
    settings = {};
    assert(strategic::active());
    SortDisplayElement sprite{};
    UnitPart part{};
    part.display = &sprite;
    sprite.field0Bit24 = 1;
    unit.parts = &part;
    unit.type = g_unitTypes;
    unit.type->moveMode = 3;
    unit.type->maxHealth = unit.health = 100;
    unit.flags = 2;
    unit.teamIndex = 1;
    unit.displayTeamForViewer[0] = 1;
    g_teamData[1].paletteRamp = 39;
    g_teamData[0].paletteRamp = 47;
    unit.x = unit.y = 10;
    int xy[] = {240, 240};
    std::memcpy(unit.unknown134, xy, sizeof xy);
    auto symbol = [] {
        std::memset(pixels, 0, sizeof pixels);
        strategic::draw();
        int bits = 0;
        for (int y = 150; y <= 154; ++y)
            for (int x = 118; x <= 122; ++x)
                bits = bits * 2 + (pixels[y][x] == 15);
        return bits;
    };
    assert(!symbol() && !strategic::pick(120, 152));
    unit.visibleToTeam[0] = 1;
    int vehicle = symbol();
    assert(vehicle && pixels[152][120] == 39);
    click(120, 152);
    assert(igi_346fdc == &unit);
    // At minimum zoom the edge of an isolated icon extends beyond
    // the native unit hit box. Hover and click must still agree.
    testSpan = BattleMaxSpan;
    assert(strategic::pick(85, 112) == &unit);
    click(85, 112);
    assert(igi_346fdc == &unit);
    settings.icons = display::Icons::Off;
    click(85, 112);
    assert(!igi_346fdc);
    settings = {};
    testSpan = 896;
    unit.specialMode = 3;
    assert(!symbol() && !strategic::pick(120, 152));
    unit.specialMode = 2;
    assert(!symbol());
    PartType base{};
    Sprite *token = reinterpret_cast<Sprite *>(&base);
    std::memcpy(base.unknown00 + 16, &token, sizeof token);
    partDrawView(&part).draw.sprite = token;
    auto &mask = g_unitTypes[1];
    mask.flags = 8 | 0x400;
    mask.moveMode = 3;
    mask.partinfo.count = 1;
    mask.partinfo.types[0] = &base;
    g_unitTypeCount = 2;
    unit.displayTeamForViewer[0] = 0;
    int infantry = symbol();
    assert(infantry && infantry != vehicle && pixels[152][117] == 47);
    unit.specialMode = 0;
    unit.type->flags = 0x400;
    assert(symbol() == infantry);
    unit.type->flags = 2;
    int scout = symbol();
    unit.type->flags = 0x100;
    int rig = symbol();
    unit.type->flags = 0;
    unit.type->buildingSrcDstCount = 1;
    int freight = symbol();
    unit.type->buildingSrcDstCount = 0;
    unit.type->moveMode = 0;
    int air = symbol();
    int classes[] = {vehicle, infantry, scout, rig, freight, air};
    std::sort(classes, classes + 6);
    assert(classes[0] && std::adjacent_find(classes, classes + 6) == classes + 6);
    unit.teamIndex = 0;
    UnitListNode node{{&unit, unit.id}, nullptr};
    g_igiSelectedUnits = {1, &node, &node};
    symbol();
    assert(pixels[152][115] == 15 && pixels[146][115] == 25);
    g_igiSelectedUnits = {};
    sprite.field0Bit24 = 0;
    assert(!symbol());
    unit = {};
    BuildingType type{}, original{};
    type.width = type.height = original.width = original.height = 1;
    building.type = &type;
    building.tileX = building.tileY = 10;
    building.team = 1;
    building.health = 100;
    assert(!symbol());
    visible = true;
    type.flags = 0x40;
    int factory = symbol();
    original.turrets[0].unitType = g_unitTypes;
    type.original = &original;
    int defence = symbol();
    assert(defence && factory && defence != factory);
    building = {};
}

int main() {
    testIcons();
    for (testSpan = BattleSize; testSpan <= BattleMaxSpan; ++testSpan) {
        // Off-grid camera origin exercises partial terrain tiles. Pick an
        // actual object in the lower-right portion of each zoomed view.
        MapView_JumpToPosition(303, 221);
        unit.x = (303 + testSpan - 36) / 24;
        unit.y = (221 + testSpan - 36) / 24;
        unit.teamIndex = 1;
        const int coords[] = {unit.x * 24, unit.y * 24};
        std::memcpy(unit.unknown134, coords, sizeof(coords));
        const int x = BattleScreenX(coords[0] - 303);
        const int y = BattleScreenY(coords[1] - 221 + 32);
        unit.visibleToTeam[g_viewTeam] = 1;
        click(x, y);
        assert(igi_346fdc == &unit);
        assert(igi_346fd8 == unit.x && igi_346fda == unit.y);
        assert(igi_346fd4 == pickX && igi_346fd6 == pickY);
        assert(pickX == 303 + int((x + 0.5) * testSpan / 448));
        assert(pickY == 221 + int((y - 31.5) * testSpan / 448));
        unit.visibleToTeam[g_viewTeam] = 0;
        click(x, y);
        assert(!igi_346fdc);
        TrailWaypoint waypoint{};
        g_igiOrderMode = 3;
        g_igiPendingTrail.head = &waypoint;
        click(x, y);
        assert(igi_346fe4);
        click(x - 42, y);
        assert(!igi_346fe4);
        g_igiPendingTrail.head = nullptr;
        g_igiOrderMode = 0;
        click(448, 250);
        assert(!igi_346fdc && !igi_346fd8 && !igi_346fda);

        // Reverse drag, from that unit back to the top-left of the view.
        IgiEvnt_SelectUnitsInPixelBox(pickX, pickY,
            MapView_ScreenToWorldX(0), MapView_ScreenToWorldY(32), nullptr);
        assert(left == 13 && top == 9);
        assert(right == pickX / 24 && bottom == pickY / 24);

        MapView_JumpToPosition(9999, 9999);
        assert(g_mapViewX == g_mapWidth * 24 - testSpan);
        assert(g_mapViewY == g_mapHeight * 24 - testSpan);
        assert(g_mapViewTileX * 24 + g_mapViewRemainderX == g_mapViewX);
        assert(g_mapViewTileY * 24 + g_mapViewRemainderY == g_mapViewY);
        click(447, 479);
        assert(igi_346fd8 == g_mapWidth - 1 && igi_346fda == g_mapHeight - 1);
        MapView_JumpToPosition(-1, -1);
        click(0, 32);
        assert(g_mapViewX == 0 && g_mapViewY == 0);
        assert(igi_346fd8 == 1 && igi_346fda == 1);
        assert(BattleCenterOnTile(60) + BattleCenterOffset() == 51 * 24);

        g_igiMouseX = 447;
        g_igiMouseY = 479;
        g_igiScrollSpeed = 10;
        g_igiScrolledThisTick = 0;
        minimapUpdates = 0;
        testPanning = true;
        IgiEvnt_ScrollMap(0, 447, 32, 479);
        assert(minimapUpdates == 0 && g_mapViewX == 0 && g_mapViewY == 0);
        testPanning = false;
        IgiEvnt_ScrollMap(0, 447, 32, 479);
        IgiEvnt_ScrollMap(0, 447, 32, 479);
        assert(minimapUpdates == 1);
        assert(g_mapViewX == int(10.0 * testSpan / 448 + 0.5));
        assert(g_mapViewX == g_mapViewY);
        click(447, 479);
        assert(igi_346fd8 == g_igiMouseTileX && igi_346fda == g_igiMouseTileY);
    }

    // WASD scrolling: respects toggle, modifier suppression, and captured zone.
    testSpan = BattleSize;
    MapView_JumpToPosition(400, 400);
    g_igiMouseX = 200;
    g_igiMouseY = 200;
    g_igiScrollSpeed = 10;
    testKeys[0x20] = 1; // D
    testKeys[0x1f] = 1; // S
    testWasd = false;
    g_igiScrolledThisTick = 0;
    IgiEvnt_ScrollMap(0, 447, 32, 479);
    assert(g_mapViewX == 400 && g_mapViewY == 400);

    testWasd = true;
    testKeys[0x1d] = 1; // Ctrl held -> suppress WASD
    g_igiScrolledThisTick = 0;
    IgiEvnt_ScrollMap(0, 447, 32, 479);
    assert(g_mapViewX == 400 && g_mapViewY == 400);
    testKeys[0x1d] = 0;

    g_igiCapturedZone = 1; // edit box / modal -> suppress WASD
    g_igiScrolledThisTick = 0;
    IgiEvnt_ScrollMap(0, 447, 32, 479);
    assert(g_mapViewX == 400 && g_mapViewY == 400);
    g_igiCapturedZone = 0;

    g_igiScrolledThisTick = 0;
    IgiEvnt_ScrollMap(0, 447, 32, 479);
    assert(g_mapViewX == 410 && g_mapViewY == 410);
    std::memset(testKeys, 0, sizeof(testKeys));
    testWasd = false;
}
