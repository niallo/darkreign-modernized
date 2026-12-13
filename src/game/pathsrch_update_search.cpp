#include "player_path.h"
#include "team_data.h"
#include <algorithm>
#include <deque>
#include <unordered_map>
#include <vector>
#include "path_search_state.h"
// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE
// RVA [0x7220, 0x7744) (1316 bytes), Pathsrch.c: Path_UpdateSearch (@Path_UpdateSearch@0)
#include "unit.h"
#include "unit_type.h"
#include "unit_id_handle.h"
#include "path.h"
#include "game_error.h"
#include "retail_strings.h"
#include <stdlib.h>

#pragma pack(push, 1)
struct SearchCell {
    unsigned char generation;
    unsigned short g;
    unsigned short f;
    unsigned char flags;
};
#pragma pack(pop)

struct PathPQ {
    unsigned size;
    unsigned maxSize;
    unsigned *items;
};

struct PathSearchQueue {
    UnitId entries[1000];
    int tail;
    int head;
    int count;
    unsigned searchSteps;
};

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;

extern unsigned pathGMax;
extern unsigned pathGMin;
extern unsigned pathFMax;
extern unsigned pathFMin;

extern int g_searchDebugType;
extern PathPQ *g_searchOpenHeap;
extern SearchCell **g_pathSearchRows;
extern unsigned char *g_searchDebugGenerations;
extern PathSearchState g_activeSearchUnit;
extern unsigned retail_34f528;
extern unsigned retail_34f52c;
extern PathSearchQueue g_pathSearchQueues[9];
extern int g_pathSearchTeam;
extern TraceState g_pathSearchTraceState;

// Retail .data strings (Pathsrch.c paths and assertion/error messages)
extern const char str_sx_gt_0_1c3fb4[];
extern const char retail_source_path_001c3fc0[];
extern const char str_sx_lt_mapsizex_1c3fe8[];
extern const char retail_source_path_001c3ffc[];
extern const char str_sy_gt_0_1c4024[];
extern const char retail_source_path_001c4030[];
extern const char str_sy_lt_mapsizey_1c4058[];
extern const char retail_source_path_001c406c[];
extern const char str_dx_gt_0_1c4094[];
extern const char retail_source_path_001c40a0[];
extern const char str_dx_lt_mapsizex_1c40c8[];
extern const char retail_source_path_001c40dc[];
extern const char str_dy_gt_0_1c4104[];
extern const char retail_source_path_001c4110[];
extern const char str_dy_lt_mapsizey_1c4138[];
extern const char retail_source_path_001c414c[];
extern const char str_pathsrch_openq_1c4174[];
extern const char retail_source_path_001c4184[];
extern const char str_pathsrch_pathcell_1c41ac[];
extern const char retail_source_path_001c41c0[];
extern const char str_pathsrch_rowmark_1c41e8[];
extern const char retail_source_path_001c41fc[];
extern const char retail_source_path_001c4a80[];
extern const char str_illegal_search_type_1c4aa8[];

// Callees
void __fastcall Path_Clear(Path *path);
int __fastcall provisional_sub_61f0(SquadMember *unit, int fromX, int fromY,
                                    int toX, int toY, float stepCost);
unsigned __fastcall provisional_sub_6670(SquadMember *unit, int sx, int sy, int dx, int dy);
int __fastcall PathSearch_Push(PathPQ *pq, unsigned packed);
int __fastcall provisional_sub_7d90(unsigned limit, unsigned traceLimit);
int __fastcall provisional_sub_8f30(unsigned traceLimit);
SquadMember *__fastcall UnitId_GetUnit(UnitId *uid);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Unit_StopMotion(SquadMember *unit);

int __fastcall NetSession_IsActive();
}

namespace {
constexpr unsigned playerStepBudget = 2000;
bool forcedClassic = false;
bool enhancedPaths = true;
std::deque<UnitId> pending;
// Zero denotes a direct attack awaiting its first range check.
std::unordered_map<SquadMember *, unsigned> requests;

bool human(SquadMember *unit) {
    return unit->teamIndex < 9 && g_teamData[unit->teamIndex].type == 1 &&
           !NetSession_IsActive();
}

// The reconstructed search helpers access these globals directly. Exchange
// only their working storage, leaving the team cursor and queues untouched.
struct PlayerSearch {
    PathSearchState active{};
    TraceState trace{};
    int type = 0;
    std::vector<SearchCell> cells;
    std::vector<SearchCell *> rows;
    std::vector<unsigned char> generations;
    std::vector<unsigned> items;
    PathPQ heap{};
    SearchCell **grid = nullptr;
    unsigned char *marks = nullptr;
    PathPQ *open = nullptr;

    void swapInOut() {
        if (!grid) {
            cells.resize(size_t(g_mapWidth) * g_mapHeight);
            rows.resize(g_mapHeight);
            generations.resize(g_mapHeight);
            for (int y = 0; y < g_mapHeight; ++y) {
                rows[y] = cells.data() + y * g_mapWidth;
                generations[y] = 1 + y % 255;
            }
            items.resize(g_searchOpenHeap->maxSize + 1);
            heap = {0, g_searchOpenHeap->maxSize, items.data()};
            grid = rows.data();
            marks = generations.data();
            open = &heap;
        }
        std::swap(active, g_activeSearchUnit);
        std::swap(trace, g_pathSearchTraceState);
        std::swap(type, g_searchDebugType);
        std::swap(grid, g_pathSearchRows);
        std::swap(marks, g_searchDebugGenerations);
        std::swap(open, g_searchOpenHeap);
    }
} playerSearch;
}

namespace PlayerPath {
void forceClassic() { forcedClassic = true; }
bool locked() { return forcedClassic || NetSession_IsActive(); }
bool enhanced() { return enhancedPaths; }
void setEnhanced(bool value) { enhancedPaths = value; }

void markMove(SquadMember *unit, unsigned request) {
    if (enhancedPaths && human(unit)) requests[unit] = request;
}

void setAttack(SquadMember *unit, bool direct) {
    if (direct && enhancedPaths && human(unit)) requests[unit] = 0;
    else requests.erase(unit);
}

bool takeAttack(SquadMember *unit) {
    auto it = requests.find(unit);
    if (it == requests.end() || it->second != 0) return false;
    requests.erase(it);
    return true;
}

// An attack may start moving long after the player selected the target.
// Preserve the mode at dispatch, even if the option has changed since.
void markApproach(SquadMember *unit, unsigned request) {
    requests[unit] = request;
}

bool enqueue(SquadMember *unit) {
    auto it = requests.find(unit);
    if (it == requests.end() || !it->second || it->second != unit->activeMoveRequest)
        return false;
    requests.erase(it);
    if (!human(unit)) return false;
    pending.push_back({unit, unit->id});
    return true;
}

bool busy() { return playerSearch.active.unit || !pending.empty(); }

bool contains(SquadMember *unit) {
    return playerSearch.active.unit == unit ||
           std::any_of(pending.begin(), pending.end(), [unit](const UnitId &id) {
               return id.unit == unit && id.id == unit->id;
           });
}

void cancel(SquadMember *unit) {
    if (playerSearch.active.unit == unit) playerSearch.active.unit = nullptr;
    if (pending.empty()) return;
    std::erase_if(pending, [unit](const UnitId &id) { return id.unit == unit; });
}

void release(SquadMember *unit) {
    cancel(unit);
    requests.erase(unit);
}

void reset() {
    requests.clear();
    pending.clear();
    Path_Clear(&playerSearch.trace.revPath);
    playerSearch = {};
}
}

static SquadMember *nextClassic(int &teamsChecked) {
    PathSearchQueue *queue = &g_pathSearchQueues[g_pathSearchTeam];
    if (queue->searchSteps >= retail_34f528 || queue->count == 0) {
        if (queue->searchSteps >= retail_34f528) {
            queue->searchSteps -= retail_34f528;
        } else {
            queue->searchSteps = 0;
        }
        do {
            if (teamsChecked >= 9) {
                return nullptr;
            }
            if (g_pathSearchTeam == 8) {
                g_pathSearchTeam = 0;
            } else {
                g_pathSearchTeam++;
            }
            teamsChecked++;
        } while (g_pathSearchQueues[g_pathSearchTeam].count == 0);
        if (teamsChecked >= 9) {
            return nullptr;
        }
    }

    queue = &g_pathSearchQueues[g_pathSearchTeam];
    while (queue->count > 0) {
        SquadMember *unit = UnitId_GetUnit(&queue->entries[queue->head]);
        queue->head = (queue->head + 1) % 1000;
        --queue->count;
        if (unit) return unit;
    }
    return nullptr;
}

static void updateSearch(bool player) {
    const unsigned limit = player ? playerStepBudget : retail_34f52c;
    const unsigned traceLimit = player ? limit : limit * 2;
    int teamsChecked = 0;
    g_activeSearchUnit.iterThisTick = 0;

    while (g_activeSearchUnit.iterThisTick < limit - 100 && teamsChecked < 9) {
        SquadMember *unit = g_activeSearchUnit.unit;
        if (!unit) {
            if (player) {
                if (pending.empty()) return;
                unit = UnitId_GetUnit(&pending.front());
                pending.pop_front();
            } else {
                unit = nextClassic(teamsChecked);
            }
            if (!unit || unit->motionState != 3) continue;
            if (unit->type->effects != g_pathSearchTraceState.effects) {
                g_pathSearchTraceState.effects = 0;
            }

            Path_Clear((Path *)(reinterpret_cast<unsigned char *>(unit) + 1024));

            int sx = unit->x;
            int sy = unit->y;
            int dx = *(int *)(unit->unknown1c8);
            int dy = *(int *)(unit->unknown1c8 + 4);

            if (!((int)sx > 0)) {
                DR_ASSERT_AT(1502, retail_source_path_001c3fc0, str_sx_gt_0_1c3fb4, "(int)sx>0");
            }
            if (!((int)sx < g_mapWidth)) {
                DR_ASSERT_AT(1503, retail_source_path_001c3ffc, str_sx_lt_mapsizex_1c3fe8, "(int)sx<mapsizex");
            }
            if (!((int)sy > 0)) {
                DR_ASSERT_AT(1504, retail_source_path_001c4030, str_sy_gt_0_1c4024, "(int)sy>0");
            }
            if (!((int)sy < g_mapHeight)) {
                DR_ASSERT_AT(1505, retail_source_path_001c406c, str_sy_lt_mapsizey_1c4058, "(int)sy<mapsizey");
            }
            if (!((int)dx > 0)) {
                DR_ASSERT_AT(1508, retail_source_path_001c40a0, str_dx_gt_0_1c4094, "(int)dx>0");
            }
            if (!((int)dx < g_mapWidth)) {
                DR_ASSERT_AT(1509, retail_source_path_001c40dc, str_dx_lt_mapsizex_1c40c8, "(int)dx<mapsizex");
            }
            if (!((int)dy > 0)) {
                DR_ASSERT_AT(1510, retail_source_path_001c4110, str_dy_gt_0_1c4104, "(int)dy>0");
            }
            if (!((int)dy < g_mapHeight)) {
                DR_ASSERT_AT(1511, retail_source_path_001c414c, str_dy_lt_mapsizey_1c4138, "(int)dy<mapsizey");
            }
            if (!g_searchOpenHeap) {
                DR_ASSERT_AT(1513, retail_source_path_001c4184, str_pathsrch_openq_1c4174, "pathsrch.openq");
            }
            if (!g_pathSearchRows) {
                DR_ASSERT_AT(1514, retail_source_path_001c41c0, str_pathsrch_pathcell_1c41ac, "pathsrch.pathcell");
            }
            if (!g_searchDebugGenerations) {
                DR_ASSERT_AT(1515, retail_source_path_001c41fc, str_pathsrch_rowmark_1c41e8, "pathsrch.rowmark");
            }

            for (int row = 0; row < g_mapHeight; row++) {
                g_searchDebugGenerations[row]++;
                if (g_searchDebugGenerations[row] == 0) {
                    g_searchDebugGenerations[row] = 1;
                    SearchCell *cells = g_pathSearchRows[row];
                    for (int col = 0; col < g_mapWidth; col++) {
                        cells[col].generation = 0;
                    }
                }
            }

            g_searchOpenHeap->size = 0;
            SearchCell *startCell = &g_pathSearchRows[sy][sx];
            startCell->g = 0;
            startCell->f = (unsigned short)provisional_sub_61f0(unit, sx, sy, dx, dy, 0.0f);
            if (startCell->g > pathGMax) pathGMax = startCell->g;
            if (startCell->g < pathGMin) pathGMin = startCell->g;
            if (startCell->f > pathFMax) pathFMax = startCell->f;
            if (startCell->f < pathFMin) pathFMin = startCell->f;
            startCell->generation = g_searchDebugGenerations[sy];
            startCell->flags &= ~0x10;
            startCell->flags &= ~0x08;
            PathSearch_Push(g_searchOpenHeap, ((unsigned)sy << 16) + (unsigned)sx);

            g_searchDebugType = 0;
            g_activeSearchUnit.unit = unit;
            g_activeSearchUnit.spos.x = sx;
            g_activeSearchUnit.spos.y = sy;
            g_activeSearchUnit.dpos.x = dx;
            g_activeSearchUnit.dpos.y = dy;
            g_activeSearchUnit.cpos.x = g_activeSearchUnit.spos.x;
            g_activeSearchUnit.cpos.y = g_activeSearchUnit.spos.y;
            g_activeSearchUnit.iterTotal = 0;
            g_activeSearchUnit.best.x = g_activeSearchUnit.spos.x;
            g_activeSearchUnit.best.y = g_activeSearchUnit.spos.y;
            g_activeSearchUnit.bestDist = (unsigned)(abs(dy - sy) + abs(dx - sx));
            g_activeSearchUnit.goalRadius = provisional_sub_6670(unit, sx, sy, dx, dy);
        }

        const unsigned before = g_activeSearchUnit.iterThisTick;
        int searchResult;
        switch (g_searchDebugType) {
        case 0:
            searchResult = provisional_sub_7d90(limit, traceLimit);
            break;
        case 1:
            searchResult = provisional_sub_8f30(traceLimit);
            break;
        default:
            g_errorFile = DR_STR(retail_source_path_001c4a80, "D:\\Dev\\Projects\\DarkReign\\Pathsrch.c");
            g_errorLine = 2283;
            Game_Error(4, DR_STR(str_illegal_search_type_1c4aa8, "Pathsrch_ContinueSearch: Illegal search type %d"), g_searchDebugType);
            searchResult = 0;
            break;
        }

        // Charge both A* and any fallback trace to the original team only
        // when serving the classic queue.
        if (!player)
            g_pathSearchQueues[g_pathSearchTeam].searchSteps += g_activeSearchUnit.iterThisTick - before;
        if (searchResult == 0) {
            Unit_StopMotion(unit);
        } else if (searchResult >= 3 && searchResult <= 4) {
            unit->unknown1e8[0] = 1;
        }
    }
}

extern "C" void __fastcall Path_UpdateSearch() {
    updateSearch(false);
    if (!PlayerPath::busy()) return;
    // A replacement order or an immediate engagement can supersede a
    // partially completed search before the next simulation tick.
    if (playerSearch.active.unit && playerSearch.active.unit->motionState != 3)
        playerSearch.active.unit = nullptr;
    playerSearch.swapInOut();
    updateSearch(true);
    playerSearch.swapInOut();
}
