#include "player_path.h"
#include "path_search_state.h"
// Contains reviewed behavioral reconstructions; see config/match-evidence.json
// and docs/drive/behavioral-backlog-admission.md. These are complete, not byte-exact.
#include "unit.h"

struct LocalStep {
    signed char dx;
    signed char dy;
};

extern "C" {
PathSearchState g_activeSearchUnit;
int g_localPathParity = 0;
extern int g_mapWidth;
extern int g_mapHeight;
}

#include "path.h"

extern "C" {

int __fastcall Unit_CanEnterTile(SquadMember *unit, int curX, int curY, int dstX, int dstY);
SquadMember *__fastcall Unit_AtTile(int moveLevel, int x, int y);
unsigned __fastcall PathRequest_NextId();
void __fastcall Unit_RequestMove(SquadMember *unit, int x, int y, unsigned requestId);
void __fastcall Unit_ReserveLocalPath(SquadMember *unit);
int __fastcall Path_PushStep(Path *path, int x, int y);
int __fastcall Unit_FindLocalPath(SquadMember *unit, int attempts);

LocalStep g_localPathOffsets[2][8] = {
    { {0, 1}, {-1, 1}, {-1, 0}, {-1, -1}, {0, -1}, {1, -1}, {1, 0}, {1, 1} },
    { {0, 1}, {1, 1}, {1, 0}, {1, -1}, {0, -1}, {-1, -1}, {-1, 0}, {-1, 1} },
};
}

extern "C" int __fastcall PathSearch_IsIdle() {
    return g_activeSearchUnit.unit == 0 && !PlayerPath::busy();
}

static inline int tryLocalPath(SquadMember *unit, int attempts) {
    g_localPathParity = (g_localPathParity + 1) % 2;
    return Unit_FindLocalPath(unit, attempts);
}

extern "C" int __fastcall Unit_TryLocalPath(SquadMember *unit, int attempts) {
    return tryLocalPath(unit, attempts);
}

extern "C" int __fastcall Unit_FindLocalPath(SquadMember *unit, int attempts) {
    if (unit->motionState != 0)
        return 0;
    if (attempts > 6)
        return 0;

    int moveLevel = unit->moveLevel;
    SquadMember *blockers[8];
    const LocalStep *steps = g_localPathOffsets[g_localPathParity];

    int i;
    for (i = 0; i < 8; ++i) {
        int nx = unit->x + steps[i].dx;
        int ny = unit->y + steps[i].dy;
        blockers[i] = 0;
        if (nx > 0 && nx < g_mapWidth && ny > 0 && ny < g_mapHeight) {
            if (Unit_CanEnterTile(unit, unit->x, unit->y, nx, ny)) {
                SquadMember *occ = Unit_AtTile(moveLevel, nx, ny);
                if (!occ) {
                    Unit_RequestMove(unit, nx, ny, PathRequest_NextId());
                    return 1;
                }
                if (occ->motionState == 0 && occ->teamIndex == unit->teamIndex) {
                    blockers[i] = occ;
                }
            }
        }
    }

    if (attempts == 6)
        return 0;

    Unit_ReserveLocalPath(unit);
    for (i = 0; i < 8; ++i) {
        if (blockers[i]) {
            int nx = unit->x + steps[i].dx;
            int ny = unit->y + steps[i].dy;
            Unit_ReserveLocalPath(unit);
            if (tryLocalPath(blockers[i], attempts + 1)) {
                Path *path = reinterpret_cast<Path *>(reinterpret_cast<unsigned char *>(unit) + 1024);
                Path_Clear(path);
                Path_PushStep(path, nx, ny);
                unit->moveDestinationX = nx;
                unit->moveDestinationY = ny;
                return 1;
            }
        }
    }

    unit->motionState = 0;
    return 0;
}

// Provisional name and queue layout, inferred from GOG 2.1.0.46 retail.
// Appended to the complete, pinned src/pathsrch.cpp by replay.py.
#include "unit_id_handle.h"

struct PathSearchQueue7120 {
    UnitId entries[1000];
    int tail;
    int head;
    int count;
    int unknown1f4c;
};

extern "C" {
extern PathSearchQueue7120 g_pathSearchQueues[9];
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_pathSearchCancelUnitCondition[], g_pathSearchCancelUnitFile[];
extern const char g_pathSearchCancelTeamCondition[], g_pathSearchCancelTeamFile[];
extern const char g_pathSearchRemoveUnitCondition[], g_pathSearchRemoveUnitFile[];
}

static inline void removeSearchRequest7120(PathSearchQueue7120 *queue, SquadMember *unit) {
    if (!unit)
        Game_Assert(240, g_pathSearchRemoveUnitFile, g_pathSearchRemoveUnitCondition);
    int index = queue->head;
    int tail = queue->tail;
    while (index != tail) {
        if (queue->entries[index].unit == unit && queue->entries[index].id == unit->id) {
            if (tail == 0)
                tail = 999;
            else
                --tail;
            queue->entries[index] = queue->entries[tail];
            queue->tail = tail;
            --queue->count;
            if (unit->motionState == 3)
                unit->motionState = 0;
            break;
        }
        if (index == 999)
            index = 0;
        else
            ++index;
    }
}

extern "C" void __fastcall provisional_PathSearchCancel7120(SquadMember *unit) {
    if (!unit)
        Game_Assert(1231, g_pathSearchCancelUnitFile, g_pathSearchCancelUnitCondition);
    if (unit->teamIndex >= 9)
        Game_Assert(1233, g_pathSearchCancelTeamFile, g_pathSearchCancelTeamCondition);
    PathSearchQueue7120 *queue = &g_pathSearchQueues[unit->teamIndex];
    PlayerPath::release(unit);
    removeSearchRequest7120(queue, unit);
    if (g_activeSearchUnit.unit == unit)
        g_activeSearchUnit.unit = 0;
}

// Provisional GOG 2.1.0.46 DKREIGN.EXE RVA 0x6c60 research body.
// Pathsrch.c is a source anchor, not an established original function name.
// The six-byte cell view and external storage names remain provisional.
#include "game_report.h"
#include <string.h>

struct SearchTile {
    unsigned char generation;
    unsigned char marks[2];
    unsigned char unknown03[3];
};

extern "C" {
extern SearchTile **g_pathSearchRows;
extern unsigned char *g_searchDebugGenerations;
extern int pathGMax, pathGMin, pathFMax, pathFMin;
extern const char pathStatsFormat[], pathRowsCondition[], pathCellsCondition[], pathMarksCondition[];
extern const char retail_1c3798[], retail_source_path_001c39f4[];
extern const char retail_source_path_001c3a34[], retail_source_path_001c3a70[];
void *__fastcall Game_Allocate(unsigned);
void __fastcall Game_FreeSlot(void *);
void __fastcall Game_Assert(int, const char *, const char *);
}

extern "C" void __fastcall PathSearch_ResetGrid() {
    if (g_pathSearchRows) {
        Game_FreeSlot(g_pathSearchRows);
        Game_FreeSlot(&g_pathSearchRows);
        g_pathSearchRows = 0;
    }
    if (g_searchDebugGenerations) {
        Game_FreeSlot(&g_searchDebugGenerations);
        g_searchDebugGenerations = 0;
    }
    g_reportFile = retail_1c3798;
    g_reportLine = 120;
    Game_Report(64, pathStatsFormat, pathGMin, pathGMax, pathFMin, pathFMax);

    g_pathSearchRows = (SearchTile **)Game_Allocate(g_mapHeight * sizeof(SearchTile *));
    if (!g_pathSearchRows)
        Game_Assert(1047, retail_source_path_001c39f4, pathRowsCondition);
    g_pathSearchRows[0] = (SearchTile *)Game_Allocate(g_mapWidth * g_mapHeight * sizeof(SearchTile));
    if (!g_pathSearchRows[0])
        Game_Assert(1049, retail_source_path_001c3a34, pathCellsCondition);
    int y;
    for (y = 1; y < g_mapHeight; ++y)
        g_pathSearchRows[y] = g_pathSearchRows[y - 1] + g_mapWidth;
    memset(g_pathSearchRows[0], 0, g_mapWidth * g_mapHeight * sizeof(SearchTile));

    g_searchDebugGenerations = (unsigned char *)Game_Allocate(g_mapHeight);
    if (!g_searchDebugGenerations)
        Game_Assert(1057, retail_source_path_001c3a70, pathMarksCondition);
    y = 0;
    int mark = 1;
    while (y < g_mapHeight) {
        g_searchDebugGenerations[y++] = (unsigned char)mark;
        if (mark == 255)
            mark = 1;
        else
            ++mark;
    }
    pathGMax = 0;
    pathGMin = -1;
    pathFMax = 0;
    pathFMin = -1;
}
