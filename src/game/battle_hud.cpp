#include "battle_hud.h"
#include "production_queue.h"
#include "save_orders.h"
#include "battle_interaction.h"
#include "building_full.h"
#include "display_menu.h"
#include "font_draw.h"
#include "graph_draw.h"
#include "pending_event.h"
#include "team_data_full.h"
#include "unit.h"
#include "unit_type.h"
#include <algorithm>
#include <chrono>
#include <deque>
#include <unordered_map>
#include <cstring>
#include <cstdio>
#include <vector>

struct UnitListNode {
    UnitId id;
    UnitListNode *next;
};
extern "C" {
extern int g_mapViewX, g_mapViewY;
extern unsigned g_gameTick;
extern UnitType g_unitTypes[200];
unsigned char __fastcall Build_GetStatusFlag(const Building *);
extern int g_igiSelectionBehaviorA, g_igiSelectionBehaviorB, g_igiSelectionBehaviorC;
extern unsigned char g_igiOrdersTab;
unsigned char __fastcall IgiEvnt_SetMfdMode(int);
void __fastcall provisional_Orders_c_routine_at_0xd3590(int, UnitList *, int);
void __fastcall provisional_Orders_c_routine_at_0xd3210(int, UnitList *, int);
void __fastcall provisional_Orders_c_routine_at_0xd33d0(int, UnitList *, int);
void __fastcall BuildTeamIterator_Start(void *, int, int);
Building *__fastcall BuildTeamIterator_Next(void *);
int __fastcall MapTile_IsVisible(int, int, int);
int __fastcall Input_IsScanCodeDown(int);
void __fastcall Graph_DrawLine(GraphBitmap *, const GraphClipRect *, GraphDirtyGrid *, int, int, int, int, int);
void __fastcall Igidisp_DrawWaypoints(void *, int);
extern int g_viewTeam, g_igiMouseX, g_igiMouseY, g_igiOrderMode, g_igiCapturedZone, g_igiMapDragMode;
extern unsigned char g_paletteRemaps[];
extern GraphClipRect *g_graphWorldClip;
extern UnitList g_igiSelectedUnits, g_igiUnitGroups[10];
extern SquadMember *g_igiSelectedUnit;
extern Building *g_igiSelectedBuilding;
extern BuildingIdSlot g_igiSelectedBuildingId;
void __fastcall provisional_Buildid_064040(void *);
void __fastcall provisional_ListInsert(UnitList *, SquadMember *, unsigned long, int);
void __fastcall Igievnt_UpdateSelectionState();
void __fastcall IgiEvnt_SetMode(int);
void __fastcall IgiEvnt_DispatchInputEvent(const PendingEvent *);
void __fastcall UnitTeamIterator_Start(void *, int, int, int);
SquadMember *__fastcall UnitTeamIterator_Next(void *);
void __fastcall MapView_JumpToPosition(int, int);
void *__fastcall Sprite_GetFrameData(Sprite *, int, int);
int __fastcall Sprite_GetWidth(Sprite *);
int __fastcall Sprite_GetHeight(Sprite *);
int __fastcall Sprite_GetFormat(Sprite *);
void __fastcall Graph_DrawPackedSprite(GraphBitmap *, const GraphClipRect *, GraphDirtyGrid *, int, int, void *,
                                       int, int, unsigned char *, int, int);
}
namespace hud {
namespace {
using Clock = std::chrono::steady_clock;
struct Tap {
    int key = -1;
    Clock::time_point time{};
    bool hit(int k) {
        auto now = Clock::now();
        bool match = k == key && now - time < std::chrono::milliseconds(350);
        key = match ? -1 : k;
        time = now;
        return match;
    }
};
Tap groupTap, unitTap;
struct Tile {
    int x, y;
};
struct Feedback {
    Tile tile;
    int ink;
    Clock::time_point start;
};
Feedback feedback{};
Tile screen(Tile tile) {
    return {BattleScreenX(tile.x * 24 - g_mapViewX), BattleScreenY(tile.y * 24 - g_mapViewY + 32)};
}
void line(Tile a, Tile b, int ink) {
    Graph_DrawLine(Graph_GetDrawBitmap(), g_graphWorldClip, nullptr, a.x, a.y, b.x, b.y, ink);
}
void diamond(Tile p, int r, int ink) {
    for (int dx : {-r, r})
        for (int dy : {-r, r})
            line({p.x + dx, p.y}, {p.x, p.y + dy}, ink);
}
void destination(Tile from, Tile to, int ink) {
    if (to.x <= 0 || to.y <= 0 || to.x >= g_mapWidth || to.y >= g_mapHeight) return;
    auto a = screen(from), b = screen(to);
    line(a, b, ink);
    diamond(b, 5, 1);
    diamond(b, 4, ink);
}
// UnitAct_StepTrailOrder stores the active list at field6c, followed by
// its current waypoint. Waypoint fields 04 and 08 are the map coordinates.
struct Stop {
    int kind, x, y, delay;
    Stop *next, *previous;
};
struct Route {
    Stop *head, *tail;
};

enum Action {
    None,
    Group,
    Portrait,
    More,
    Rig,
    Freighter,
    Stalled,
    Dry,
    Economy,
    Preset,
    ProductionToggle,
    NextQueue,
    NextFactory,
    Factory,
    QueueSlot,
    RepeatType
};
struct Button {
    int x, y, w, h;
    Action action;
    int id;
    bool contains(int a, int b) const { return a >= x && b >= y && a < x + w && b < y + h; }
};
std::vector<Button> buttons;
Button pressed{};
int page;
bool available() {
    return unsigned(g_viewTeam) < 9 && !dr_display_menu_active() && g_igiOrderMode <= 3 && !g_igiCapturedZone &&
           !g_igiMapDragMode && !BattleIsPanning();
}
SquadMember *own(UnitId id) {
    auto u = id.unit;
    return u && u->id == id.id && id.id != -1 && u->teamIndex == g_viewTeam && u->type && (u->flags & 2) &&
                   u->health > 0
               ? u
               : nullptr;
}
void select(const std::vector<SquadMember *> &units) {
    provisional_Buildid_064040(&g_igiSelectedBuildingId);
    g_igiSelectedBuilding = nullptr;
    UnitList_Reset(&g_igiSelectedUnits);
    for (auto u : units)
        provisional_ListInsert(&g_igiSelectedUnits, u, u->id, u->teamIndex);
    g_igiSelectedUnit = g_igiSelectedUnits.head ? g_igiSelectedUnits.head->id.unit : nullptr;
    Igievnt_UpdateSelectionState();
    IgiEvnt_SetMode(0);
    page = 0;
}
void box(int x, int y, int w, int h, int color) {
    auto b = Graph_GetDrawBitmap();
    for (int j = y; j < y + h; ++j)
        std::fill_n(b->pixels + j * b->width + x, w, color);
}
void label(int x, int y, const char *s) {
    provisional_sub_5a900(x, y, s, 0, 1, g_paletteRemaps, g_graphWorldClip, Graph_GetDrawBitmap());
}
void button(Button b) {
    buttons.push_back(b);
    box(b.x, b.y, b.w, b.h, b.contains(g_igiMouseX, g_igiMouseY) ? 15 : 7);
    box(b.x + 1, b.y + 1, b.w - 2, b.h - 2, 1);
}
void health(int x, int y, int w, int current, int maximum) {
    if (maximum <= 0) return;
    int n = std::clamp(int(1LL * w * current / maximum), 1, w);
    box(x, y, n, 2, n * 4 < w ? 22 : n * 2 < w ? 24 : 25);
}
// Sample game time, not render frames. Each launch is credited once, even
// if the panel is closed or the player spends the money on the same tick.
constexpr unsigned second = 36;
struct Deposit {
    unsigned tick;
    int amount;
};
struct Progress {
    int x, y, cargo;
    unsigned changed, seen;
};
struct EconomyState {
    bool expanded = false;
    int viewer = -1;
    int last[4] = {-1, -1, -1, -1};
    unsigned sample = 0;
    std::deque<Deposit> deposits;
    std::unordered_map<int, Progress> trucks;
} economy;
void checkViewer() {
    if (economy.viewer != g_viewTeam || g_gameTick < economy.sample) {
        economy = {};
        economy.viewer = g_viewTeam;
    }
    while (!economy.deposits.empty() && g_gameTick - economy.deposits.front().tick >= 60 * second)
        economy.deposits.pop_front();
}
void center(int x, int y) {
    MapView_JumpToPosition(BattleCenterOnTileX(x), BattleCenterOnTile(y));
    IgiMinimap_KeepViewportVisible();
}
struct Candidate {
    int id, x, y;
    SquadMember *unit;
};
void economyStatus(Action jump = None) {
    checkViewer();
    bool sample = g_gameTick - economy.sample >= second;
    if (sample) economy.sample = g_gameTick;
    std::vector<Candidate> items[4];
    unsigned iter[16];
    UnitTeamIterator_Start(iter, g_viewTeam, 0, 6);
    while (auto u = UnitTeamIterator_Next(iter)) {
        if (!own({u, u->id}) || !(u->flags & 0x80) || (u->flags & 8)) continue;
        bool truck = u->type->buildingSrcDstCount > 0;
        if (!truck && !(u->type->flags & 0x100)) continue;
        Candidate item{u->id, u->x, u->y, u};
        if (!u->order && !u->queuedOrderType && !u->motionState) {
            items[truck ? 1 : 0].push_back(item);
            economy.trucks.erase(u->id);
        } else if (truck && u->order == 9) {
            int cargo;
            std::memcpy(&cargo, reinterpret_cast<unsigned char *>(u) + 76, sizeof cargo);
            auto &record = economy.trucks[u->id];
            if (!record.seen || record.x != u->x || record.y != u->y || record.cargo != cargo ||
                g_gameTick - record.seen > 2 * second)
                record = {u->x, u->y, cargo, g_gameTick, g_gameTick};
            record.seen = g_gameTick;
            if (g_gameTick - record.changed >= 15 * second) items[2].push_back(item);
        }
    }
    if (sample) std::erase_if(economy.trucks, [](const auto &e) { return e.second.seen != g_gameTick; });
    for (int team : {g_viewTeam, 8}) {
        BuildTeamIterator_Start(iter, team, 0);
        while (auto b = BuildTeamIterator_Next(iter)) {
            if (!b->type || b->type->resources[0].rateFlag <= 0 || b->resources[0].amount > 0) continue;
            int x = b->tileX + b->type->width / 2, y = b->tileY + b->type->height / 2;
            if (team == g_viewTeam || MapTile_IsVisible(x, y, g_viewTeam))
                items[3].push_back({b->id, x, y, nullptr});
        }
    }
    if (jump != None) {
        auto &list = items[jump - Rig];
        if (list.empty()) return;
        auto &last = economy.last[jump - Rig];
        auto it = std::find_if(list.begin(), list.end(), [&](auto c) { return c.id == last; });
        if (it == list.end() || ++it == list.end()) it = list.begin();
        last = it->id;
        if (it->unit) select({it->unit});
        center(it->x, it->y);
        return;
    }
    int x = BattleWidth() - 130, y = 38;
    const auto &team = g_teamData[g_viewTeam];
    char buf[80];
    if (economy.expanded) {
        long long credits = 0;
        for (auto d : economy.deposits)
            credits += d.amount;
        button({x, y, 124, 44, Economy, 0});
        std::snprintf(buf, sizeof buf, "Income %lld/min", credits);
        label(x + 5, y + 4, buf);
        std::snprintf(buf, sizeof buf, "Power %d/%d", team.powerDemand, team.powerSupply);
        label(x + 5, y + 17, buf);
        std::snprintf(buf, sizeof buf, "Spare %+d", team.powerSupply - team.powerDemand);
        label(x + 5, y + 30, buf);
        y += 46;
    } else if (g_gameTick < 5 * second)
        return;
    else if (team.powerDemand > team.powerSupply) {
        button({x, y, 124, 18, Economy, 0});
        label(x + 5, y + 4, "Low power");
        y += 20;
    }
    constexpr const char *names[] = {"Idle rigs", "Idle freighters", "Check route", "Empty wells"};
    for (int i = 0; i < 4; ++i) {
        if (items[i].empty() && !economy.expanded) continue;
        button({x, y, 124, 18, Action(Rig + i), 0});
        std::snprintf(buf, sizeof buf, "%s  %d", names[i], int(items[i].size()));
        label(x + 5, y + 4, buf);
        y += 20;
    }
}
void groups() {
    int x = BattleWidth() - 5;
    for (int i = 9; i >= 0; --i) {
        int n = 0, hp = 0, max = 0;
        for (auto node = g_igiUnitGroups[i].head; node; node = node->next)
            if (auto u = own(node->id)) {
                ++n;
                hp += u->health;
                max += u->type->maxHealth;
            }
        if (!n) continue;
        x -= 43;
        button({x, 452, 41, 21, Group, i});
        char buf[24];
        std::snprintf(buf, sizeof buf, "%d:%d", (i + 1) % 10, n);
        label(x + 3, 455, buf);
        health(x + 2, 469, 37, hp, max);
    }
}
void portraits() {
    if (g_igiSelectedUnits.count < 2) {
        page = 0;
        return;
    }
    int capacity = std::min(10, (BattleWidth() - 32) / 34);
    if (page * capacity >= int(g_igiSelectedUnits.count)) page = 0;
    int x = BattleWidth() - 5, i = 0;
    if (int(g_igiSelectedUnits.count) > capacity) {
        x -= 24;
        button({x, 419, 22, 29, More, 0});
        label(x + 7, 428, ">");
    }
    for (auto n = g_igiSelectedUnits.head; n; n = n->next)
        if (auto u = own(n->id)) {
            if (i++ < page * capacity) continue;
            if (i > (page + 1) * capacity) break;
            x -= 34;
            button({x, 419, 32, 29, Portrait, u->id});
            auto s = u->type->menuSprite;
            if (s) {
                int w = Sprite_GetWidth(s), h = Sprite_GetHeight(s);
                GraphClipRect clip{x + 1, 420, 30, 24};
                Graph_DrawPackedSprite(Graph_GetDrawBitmap(), &clip, nullptr, x + 16 - w / 2, 432 - h / 2,
                                       Sprite_GetFrameData(s, 0, 0), w, h,
                                       g_paletteRemaps + 256 * g_teamData[g_viewTeam].palette, Sprite_GetFormat(s),
                                       0);
            }
            health(x + 2, 444, 28, u->health, u->type->maxHealth);
        }
}
struct Behavior {
    int pursuit, autonomy, preservation;
    bool operator==(const Behavior &) const = default;
};
struct PresetRow {
    const char *name;
    Behavior values;
};
constexpr PresetRow presets[] = {{"Hold position", {0, 0, 0}},
                                 {"Defensive", {1, 1, 1}},
                                 {"Aggressive", {2, 2, 0}},
                                 {"Cautious", {0, 1, 2}},
                                 {"Independent", {2, 2, 1}}};
void applyPreset(int index) {
    if (g_igiOrderMode != 2 || !g_igiSelectedUnit || g_igiSelectedUnit->teamIndex != g_viewTeam) return;
    if (index == 5) {
        g_igiOrdersTab = 1;
        IgiEvnt_SetMfdMode(2);
        return;
    }
    // Use the same three orders as Guard and Pursue. Local writes to unit
    // state would bypass the multiplayer command chain and save journal.
    auto v = presets[index].values;
    provisional_Orders_c_routine_at_0xd3590(g_viewTeam, &g_igiSelectedUnits, v.pursuit);
    provisional_Orders_c_routine_at_0xd33d0(g_viewTeam, &g_igiSelectedUnits, v.preservation);
    provisional_Orders_c_routine_at_0xd3210(g_viewTeam, &g_igiSelectedUnits, v.autonomy);
}
const char *activity(const SquadMember &u) {
    switch (u.order) {
    case 0:
        return u.motionState ? "Moving" : "Idle";
    case 1:
        return u.queuedOrderType ? "Engaged / resume" : "Engaged";
    case 2:
        return "Moving";
    case 3:
        return "Building";
    case 9:
        return "On route";
    case 13:
        return "Seeking repairs";
    case 14:
        return "Rearming";
    case 18:
        return "Auto orders";
    default:
        return "Active";
    }
}
void behaviorPanel() {
    if (g_igiOrderMode != 2 || !g_igiSelectedUnit || g_igiSelectedUnit->teamIndex != g_viewTeam) return;
    Behavior current{g_igiSelectionBehaviorA, g_igiSelectionBehaviorB, g_igiSelectionBehaviorC};
    int active = 5;
    for (int i = 0; i < 5; ++i)
        if (presets[i].values == current) active = i;
    bool mixed = current.pursuit == 3 || current.autonomy == 3 || current.preservation == 3;
    const char *status = activity(*g_igiSelectedUnit);
    for (auto n = g_igiSelectedUnits.head; n; n = n->next)
        if (auto u = own(n->id); u && std::strcmp(activity(*u), status)) {
            status = "Mixed orders";
            break;
        }
    int x = BattleWidth() - 144, y = 223;
    box(x, y, 138, 182, 1);
    label(x + 6, y + 6, "UNIT BEHAVIOR");
    for (int i = 0; i < 6; ++i) {
        int row = y + 22 + i * 19;
        button({x + 4, row, 130, 18, Preset, i});
        if (i == active && !mixed) box(x + 6, row + 3, 3, 12, 25);
        label(x + 13, row + 4, i < 5 ? presets[i].name : "Custom  >");
    }
    char text[64];
    if (mixed)
        label(x + 6, y + 140, "Mixed settings");
    else {
        std::snprintf(text, sizeof text, "Pursue %d  Auto %d", current.pursuit, current.autonomy);
        label(x + 6, y + 140, text);
        std::snprintf(text, sizeof text, "Retreat %d", current.preservation);
        label(x + 6, y + 153, text);
    }
    label(x + 6, y + 166, status);
}
struct Estimate {
    int remaining, type;
    unsigned tick;
    int seconds;
};
constexpr int capacity = 5;
struct Production {
    bool expanded = false;
    int waitingPage = 0, factoryPage = 0;
    std::unordered_map<int, Estimate> estimates;
    std::vector<BuildQueueEntry> drag;
    bool right = false;
} production;

// In unit production the timer fields at +58/+5c hold total and remaining
// fixed-point work, respectively. Sample actual progress to account for
// power shortages and assisted production without invoking simulation code.
void productionPanel() {
    char buf[80];
    int count = g_provisional_lineCount;
    bool visible = g_igiOrderMode == 1;
    bool open = visible && production.expanded;
    if (visible) {
        button({6, 38, 155, 19, ProductionToggle, 0});
        std::snprintf(buf, sizeof buf, "Production %d  %s", count, open ? "-" : "+");
        label(12, 42, buf);
    }
    unsigned iter[16];
    int factories = 0;
    BuildTeamIterator_Start(iter, g_viewTeam, 0);
    while (auto b = BuildTeamIterator_Next(iter)) {
        if (b->state != 6 || !b->unknown40 || b->timerRemaining <= 0) continue;
        auto type = reinterpret_cast<UnitType *>(b->unknown40);
        int total = b->timerRemaining, left = std::clamp(b->timerTotal, 0, total);
        int percent = int(100LL * (total - left) / total);
        auto p = screen({b->tileX + b->type->width / 2, b->tileY});
        if (p.x >= 24 && p.x + 24 < BattleWidth() && p.y >= 42 && p.y < 480 && b != g_igiSelectedBuilding) {
            box(p.x - 24, p.y - 9, 48, 5, 1);
            box(p.x - 23, p.y - 8, 46 * percent / 100, 3, 25);
        }
        auto &sample = production.estimates[b->id];
        unsigned elapsed = g_gameTick - sample.tick;
        if (sample.type != type->index || left > sample.remaining || elapsed > second * 2)
            sample = {left, type->index, g_gameTick, -1};
        else if (elapsed >= second / 2) {
            int done = sample.remaining - left;
            long long divisor = 1LL * done * second;
            sample = {left, type->index, g_gameTick,
                      done ? int((1LL * left * elapsed + divisor - 1) / divisor) : -1};
        }
        int row = factories++ - production.factoryPage * capacity;
        if (!open || row < 0 || row >= capacity) continue;
        int y = 214 + row * 23;
        button({6, y, 264, 22, Factory, b->id});
        std::snprintf(buf, sizeof buf, "%.18s  %d%%", type->symbol, percent);
        label(12, y + 4, buf);
        if (Build_GetStatusFlag(b))
            label(202, y + 4, "Paused");
        else if (sample.seconds < 0)
            label(202, y + 4, "...");
        else {
            std::snprintf(buf, sizeof buf, "~%ds", sample.seconds);
            label(202, y + 4, buf);
        }
        box(8, y + 18, 260 * percent / 100, 2, 25);
    }
    if (open) {
        if (production.waitingPage * capacity >= count) production.waitingPage = 0;
        box(6, 58, 264, 133, 1);
        label(12, 63, "Drag to sort   Right-click cancels");
        if (count > capacity) {
            button({233, 59, 34, 17, NextQueue, 0});
            label(244, 62, ">");
        }
        if (!count) label(12, 84, "No waiting units");
        for (int j = 0; j < capacity; ++j) {
            int i = production.waitingPage * capacity + j;
            if (i >= count) break;
            int type = g_buildQueueEntries[i].unitTypeIndex, y = 79 + 22 * j;
            button({9, y, 185, 21, QueueSlot, i});
            std::snprintf(buf, sizeof buf, "%d  %.20s", i + 1, g_unitTypes[type].symbol);
            label(15, y + 5, buf);
            if (pressed.action == QueueSlot && pressed.id == i) box(10, y + 1, 3, 19, 25);
            button({196, y, 71, 21, RepeatType, type});
            label(201, y + 5, repeatProduction[type] ? "Repeat ON" : "Repeat");
        }
    }
    if (production.factoryPage * capacity >= factories) production.factoryPage = 0;
    if (open) {
        box(6, 192, 264, 21, 1);
        std::snprintf(buf, sizeof buf, "Active factories  %d", factories);
        label(12, 197, buf);
        if (factories > capacity) {
            button({233, 194, 34, 17, NextFactory, 0});
            label(244, 197, ">");
        }
    }
}
void activate(Button b, unsigned mods) {
    if (b.action == ProductionToggle)
        production.expanded = !production.expanded;
    else if (b.action == NextQueue)
        ++production.waitingPage;
    else if (b.action == NextFactory)
        ++production.factoryPage;
    else if (b.action == RepeatType)
        NativeSave::editProduction(NativeSave::ProductionEdit::Repeat, b.id, -1);
    else if (b.action == Factory) {
        unsigned iter[16];
        BuildTeamIterator_Start(iter, g_viewTeam, 0);
        while (auto f = BuildTeamIterator_Next(iter))
            if (f->id == b.id) {
                center(f->tileX + f->type->width / 2, f->tileY + f->type->height / 2);
                break;
            }
    } else if (b.action == Preset)
        applyPreset(b.id);
    else if (b.action == Economy)
        economy.expanded = !economy.expanded;
    else if (b.action >= Rig && b.action <= Dry)
        economyStatus(b.action);
    else if (b.action == Group) {
        PendingEvent key{};
        key.flags = 0x80;
        key.scanCode = b.id + 2;
        key.modifiers = mods & 3;
        IgiEvnt_DispatchInputEvent(&key);
    } else if (b.action == More)
        ++page;
    else if (b.action == Portrait) {
        std::vector<SquadMember *> members;
        SquadMember *target = nullptr;
        for (auto n = g_igiSelectedUnits.head; n; n = n->next)
            if (auto u = own(n->id)) {
                members.push_back(u);
                if (u->id == b.id) target = u;
            }
        if (!target) return;
        std::erase_if(members, [&](auto u) {
            return mods & 3 ? u == target : mods & 4 ? u->type != target->type : u != target;
        });
        select(members);
    }
}
} // namespace
void recordIncome(int team, int credits) {
    if (team == g_viewTeam && credits > 0) {
        checkViewer();
        economy.deposits.push_back({g_gameTick, credits});
    }
}
void economyKey(int code) {
    if (code == 0x44) {
        checkViewer();
        economy.expanded = !economy.expanded;
    } else
        economyStatus(code == 0x33 ? Rig : Freighter);
}
void selectMilitary() {
    std::vector<SquadMember *> army;
    unsigned iter[16];
    UnitTeamIterator_Start(iter, g_viewTeam, 0, 6);
    while (auto u = UnitTeamIterator_Next(iter)) {
        if (!own({u, u->id}) || !u->parts || u->type->moveMode == 2 || (u->type->flags & 0x100) ||
            u->type->buildingSrcDstCount)
            continue;
        if (SquadMember_CanShootGround(u) || SquadMember_CanShootFlyers(u)) army.push_back(u);
    }
    if (!army.empty()) select(army);
}
bool doubleTap(int slot) { return groupTap.hit(slot); }
bool doubleClick(int id) { return unitTap.hit(id); }
void reset() {
    buttons.clear();
    pressed = {};
    page = 0;
    economy = {};
    feedback = {};
    production = {};
    groupTap = {};
    unitTap = {};
}
void confirm(int x, int y, bool attack) { feedback = {{x, y}, attack ? 22 : 25, Clock::now()}; }
void drawOrders() {
    if (!available() || g_igiOrderMode == 3) return;
    if (feedback.ink) {
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now() - feedback.start).count();
        if (ms >= 450)
            feedback = {};
        else {
            auto p = screen(feedback.tile);
            int r = 14 - int(ms / 45);
            diamond(p, r + 1, 1);
            diamond(p, r, feedback.ink);
        }
    }
    if (!Input_IsScanCodeDown(0x2a) && !Input_IsScanCodeDown(0x36)) return;
    auto b = g_igiSelectedBuilding;
    if (b && b->team == g_viewTeam && b->type && (b->type->flags & 0x40)) {
        destination({b->tileX + b->type->width / 2, b->tileY + b->type->height / 2}, {b->rallyX, b->rallyY}, 24);
    }
    // One numbered copy of a shared trail is enough for an entire formation.
    bool numbered = false;
    for (auto n = g_igiSelectedUnits.head; n; n = n->next) {
        auto u = own(n->id);
        if (!u) continue;
        Tile pos{u->x, u->y};
        if (u->order == 9) {
            Route *route = nullptr;
            std::memcpy(&route, &u->field6c, sizeof route);
            if (!route || !route->head) continue;
            auto current = reinterpret_cast<Stop *>(u->trailWaypoint);
            if (current) destination(pos, {current->x, current->y}, 138);
            if (!numbered) {
                if (u->moveRequest == 1 && route->tail)
                    line(screen({route->tail->x, route->tail->y}), screen({route->head->x, route->head->y}), 22);
                Igidisp_DrawWaypoints(route, 1);
                numbered = true;
            }
        } else {
            if (u->order == 2 || u->activeMoveRequest) {
                Tile to = u->order == 2 ? Tile{u->destinationX, u->destinationY}
                                        : Tile{u->moveDestinationX, u->moveDestinationY};
                if (pos.x != to.x || pos.y != to.y) destination(pos, to, 138);
                pos = to;
            }
            if (u->queuedOrderType == 2) {
                Tile next{};
                std::memcpy(&next.x,
                            u->pendingOrder + offsetof(SquadMember, destinationX) - offsetof(SquadMember, order),
                            sizeof(int));
                std::memcpy(&next.y,
                            u->pendingOrder + offsetof(SquadMember, destinationY) - offsetof(SquadMember, order),
                            sizeof(int));
                destination(pos, next, 24);
            }
        }
    }
}
void draw() {
    buttons.clear();
    if (!available()) return;
    productionPanel();
    behaviorPanel();
    economyStatus();
    groups();
    portraits();
}
bool event(const PendingEvent &e) {
    using NativeSave::ProductionEdit;
    if (pressed.action != None && (e.flags & (production.right ? 0x400 : 0x200))) {
        auto b = pressed;
        pressed = {};
        if (!available()) return true;
        if (b.action == QueueSlot) {
            // A factory may have consumed the source while the mouse was down.
            auto &old = production.drag;
            if (!std::equal(old.begin(), old.end(), g_buildQueueEntries,
                            g_buildQueueEntries + g_provisional_lineCount))
                return true;
            if (production.right) {
                if (b.contains(e.x, e.y)) NativeSave::editProduction(ProductionEdit::RemoveAt, b.id, -1);
            } else {
                for (auto target : buttons) {
                    if (!target.contains(e.x, e.y)) continue;
                    if (target.action == NextQueue) {
                        int next = (production.waitingPage + 1) * capacity;
                        if (next >= g_provisional_lineCount) next = 0;
                        NativeSave::editProduction(ProductionEdit::Move, b.id, next);
                        production.waitingPage = next / capacity;
                        break;
                    } else if (target.action == QueueSlot) {
                        NativeSave::editProduction(ProductionEdit::Move, b.id, target.id);
                        break;
                    }
                }
            }
        } else if (b.contains(e.x, e.y))
            activate(b, e.modifiers);
        return true;
    }
    if (!available() || !(e.flags & 0x60)) return false;
    for (auto b : buttons)
        if (b.contains(e.x, e.y)) {
            bool right = e.flags & 0x20;
            if (right && b.action != QueueSlot) return false;
            if (b.action == QueueSlot)
                production.drag.assign(g_buildQueueEntries, g_buildQueueEntries + g_provisional_lineCount);
            production.right = right;
            pressed = b;
            return true;
        }
    return false;
}
} // namespace hud
