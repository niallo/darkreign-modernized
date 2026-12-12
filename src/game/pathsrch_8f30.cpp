#include "path_search_state.h"
// Provisional behavioral reconstruction for GOG 2.1.0.46 DKREIGN.EXE
// RVA 0x8f30, extent [0x8f30, 0x998e) (2654 bytes), Pathsrch.c.
// Complete ordinary C++ under vc42-squad; not claimed byte-exact.

#include "unit.h"
#include "unit_type.h"
#include "path.h"
#include "unit_id_handle.h"
#include "game_report.h"

struct PathSearchDirection {
    int dx;
    int dy;
};

struct SearchTile {
    unsigned char generation;
    unsigned char marks[2];
    unsigned char unknown03[3];
};

struct PathSearchQueue7120 {
    UnitId entries[1000];
    int tail;
    int head;
    int count;
    int unknown1f4c;
};

struct MapElement {
    unsigned char unknown00[0x0c];
    unsigned short flags0c;
};

static inline int unitTypeCrushWeight(const UnitType *t) {
    return *reinterpret_cast<const int *>(t->unknownce8 + (0xef0 - 0xce8) + 16);
}
static inline int unitTypeCrushResistance(const UnitType *t) {
    return *reinterpret_cast<const int *>(t->unknownce8 + (0xef4 - 0xce8) + 16);
}

extern "C" {
extern SearchTile **g_pathSearchRows;
extern unsigned char *g_searchDebugGenerations;
extern PathSearchDirection g_pathSearchDirections[8];
extern PathSearchQueue7120 g_pathSearchQueues[9];
extern int g_mapWidth;
extern int g_mapHeight;

extern unsigned int retail_34f52c;
extern unsigned int retail_34f530;

extern int g_pathSearchTeam;

extern const char retail_source_path_001c3990[];
extern const char g_traceAssertUnitCondition[];
extern const char retail_source_path_001c46f8[];
extern const char g_traceAssertAxMinCondition[];
extern const char retail_source_path_001c472c[];
extern const char g_traceAssertAxMaxCondition[];
extern const char retail_source_path_001c4768[];
extern const char g_traceAssertAyMinCondition[];
extern const char retail_source_path_001c479c[];
extern const char g_traceAssertAyMaxCondition[];
extern const char retail_source_path_001c47d8[];
extern const char g_traceAssertBxMinCondition[];
extern const char retail_source_path_001c480c[];
extern const char g_traceAssertBxMaxCondition[];
extern const char retail_source_path_001c4848[];
extern const char g_traceAssertByMinCondition[];
extern const char retail_source_path_001c487c[];
extern const char g_traceAssertByMaxCondition[];
extern const char retail_source_path_001c48b8[];
extern const char retail_source_path_001c48e0[];
extern const char g_traceOffPathReportFormat[];
extern const char g_traceOffPathMsgFormat[];
extern const char retail_source_path_001c4968[];
extern const char g_traceCircularReportFormat[];
extern const char g_traceCircularMsgFormat[];
extern const char retail_source_path_001c49f8[];
extern const char g_traceLongReportFormat[];
extern const char g_traceLongMsgFormat[];

int __fastcall Team_GetRelationship(int teamA, int teamB);
void __cdecl Debug_Log(const char *fmt, ...);
int __fastcall Path_PushStep(Path *path, int x, int y);
int __fastcall provisional_sub_5d40(Path *path, int *x, int *y);
int __fastcall Path_GetPointFromEnd(Path *path, int *x, int *y, int index);
void __fastcall Engine_PumpMessages();
int __fastcall Input_IsScanCodeDown(int keyCode);
SquadMember *__fastcall UnitId_GetUnit(void *unitId);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall IgiDisp_UpdateDisplay();
int __fastcall provisional_Unitmove_c_routine_at_0x41690(SquadMember *unit, SquadMember *other);
int __fastcall Unit_CanEnterTile(SquadMember *unit, int curX, int curY, int dstX, int dstY);
int __fastcall Debug_IsFlagEnabled(int channelMask);
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
SquadMember *__fastcall Unit_AtTile(int moveLevel, int x, int y);
int __fastcall provisional_sub_6dcb0(UnitType *type, int x, int y);
void __fastcall IgiEvnt_ProcessEvents();
}

static inline int traceSign(int v) {
    if (v == 0)
        return 0;
    return v >= 0 ? 1 : -1;
}

static inline int traceAbs(int v) {
    return v < 0 ? -v : v;
}

static inline int canTraceStep(SquadMember *unit, int fromX, int fromY, int toX, int toY) {
    if (!Unit_CanEnterTile(unit, fromX, fromY, toX, toY))
        return 0;
    if (provisional_sub_6dcb0(unit->type, toX, toY) != 0)
        return 0;

    SquadMember *occ = Unit_AtTile(unit->moveLevel, toX, toY);
    int canPass = 0;
    if (!occ) {
        canPass = 1;
    } else if (occ->motionState == 1) {
        canPass = 1;
    } else if (occ->activeMoveRequest != 0 && unit->activeMoveRequest == occ->activeMoveRequest) {
        canPass = 1;
    } else if (unit->order == 1 && unit->destinationX == 2 &&
               UnitId_GetUnit(&unit->destinationY) == occ) {
        canPass = 1;
    } else if (unitTypeCrushWeight(unit->type) >=
                   unitTypeCrushResistance(occ->type) &&
               Team_GetRelationship(unit->teamIndex, occ->teamIndex) == 1) {
        canPass = 1;
    } else if (unit->order == 10 &&
               reinterpret_cast<SquadMember *>(unit->destinationX) == occ) {
        canPass = 1;
    } else if (provisional_Unitmove_c_routine_at_0x41690(unit, occ) != 0) {
        canPass = 1;
    }

    if (canPass)
        return 1;

    MapElement *elem = Line_MapElementAt(fromX, fromY, retail_source_path_001c3990, 925);
    return (elem->flags0c & 0x3e0) == 0xa0;
}

static inline void waitForDebugSpacebar() {
    while (!Input_IsScanCodeDown(0x39)) {
        Engine_PumpMessages();
        IgiEvnt_ProcessEvents();
        IgiDisp_UpdateDisplay();
    }
    while (Input_IsScanCodeDown(0x39)) {
        Engine_PumpMessages();
    }
}

extern "C" int __fastcall provisional_sub_8f30() {
    SquadMember *unit = g_activeSearchUnit.unit;
    if (!unit)
        Game_Assert(1963, retail_source_path_001c46f8, g_traceAssertUnitCondition);

    int status = 0;
    Path *path = reinterpret_cast<Path *>(reinterpret_cast<unsigned char *>(unit) + 1024);
    int side = 0;

    do {
        TraceArm *trace = &g_pathSearchTraceState.arms[0];
        for (side = 0; side < 2; ++side, ++trace) {
            if (trace->active != 0)
                continue;

            int curX = trace->x;
            int curY = trace->y;
            int dir = (side == 0) ? ((trace->dir - 2) & 7) : ((trace->dir + 2) & 7);
            int nx = 0;
            int ny = 0;
            int attempts;
            for (attempts = 0; attempts < 8; ++attempts) {
                nx = curX + g_pathSearchDirections[dir].dx;
                ny = curY + g_pathSearchDirections[dir].dy;
                if (canTraceStep(unit, curX, curY, nx, ny))
                    break;
                if (side == 0)
                    dir = (dir + 1) & 7;
                else
                    dir = (dir - 1) & 7;
            }

            if (attempts >= 8) {
                trace->active = 1;
                continue;
            }

            trace->x = nx;
            trace->y = ny;

            SearchTile *tile = &g_pathSearchRows[ny][nx];
            if (tile->generation != g_searchDebugGenerations[ny]) {
                tile->marks[side] &= (unsigned char)~0x38;
                tile->marks[1 - side] &= (unsigned char)~0x38;
                tile->generation = g_searchDebugGenerations[ny];
            }

            if ((tile->marks[side] & 0x10) == 0) {
                tile->marks[side] = (unsigned char)((tile->marks[side] & ~7) | ((dir + 4) & 7));
                tile->marks[side] |= 0x10;
            }

            if (nx == g_pathSearchTraceState.hitX && ny == g_pathSearchTraceState.hitY) {
                ++trace->steps;
                if (trace->steps >= 4)
                    trace->active = 1;
                continue;
            }

            if ((unsigned int)nx >= g_pathSearchTraceState.minX &&
                (unsigned int)nx <= g_pathSearchTraceState.maxX &&
                (unsigned int)ny >= g_pathSearchTraceState.minY &&
                (unsigned int)ny <= g_pathSearchTraceState.maxY) {
                int skipLineCheck = 0;
                if (traceAbs(nx - g_pathSearchTraceState.hitX) <= 1 &&
                    traceAbs(ny - g_pathSearchTraceState.hitY) <= 1) {
                    if (canTraceStep(unit, g_pathSearchTraceState.hitX, g_pathSearchTraceState.hitY, nx, ny))
                        skipLineCheck = 1;
                }

                if (!skipLineCheck) {
                    int dot1 = (curX - g_pathSearchTraceState.hitX) * g_pathSearchTraceState.lineDy +
                               (curY - g_pathSearchTraceState.hitY) * g_pathSearchTraceState.lineDx;
                    int sign1 = traceSign(dot1);
                    int dot2 = (nx - g_pathSearchTraceState.hitX) * g_pathSearchTraceState.lineDy +
                               (ny - g_pathSearchTraceState.hitY) * g_pathSearchTraceState.lineDx;
                    int sign2 = traceSign(dot2);
                    if (sign2 != sign1) {
                        status = 2;
                        break;
                    }
                }
            }

            trace->dir = dir;
        }

        ++g_activeSearchUnit.iterThisTick;
        ++g_pathSearchQueues[g_pathSearchTeam].unknown1f4c;
        ++g_activeSearchUnit.iterTotal;

        if (status == 0) {
            if (g_pathSearchTraceState.arms[0].active != 0 && g_pathSearchTraceState.arms[1].active != 0) {
                status = 6;
            } else if (g_activeSearchUnit.iterThisTick >= retail_34f52c * 2) {
                status = 1;
            } else if (g_activeSearchUnit.iterTotal >= retail_34f530 * 2) {
                status = 4;
            }
        }
    } while (status == 0);

    if (status == 1)
        return 2;
    if (status == 6 || status == 4) {
        g_activeSearchUnit.unit = 0;
        return 0;
    }

    unsigned int backtrackSteps = 0;
    g_pathSearchTraceState.winningSide = side;
    int ax = g_pathSearchTraceState.arms[side].x;
    int ay = g_pathSearchTraceState.arms[side].y;

    if (ax <= 0)
        Game_Assert(2152, retail_source_path_001c472c, g_traceAssertAxMinCondition);
    if (ax >= g_mapWidth)
        Game_Assert(2153, retail_source_path_001c4768, g_traceAssertAxMaxCondition);
    if (ay <= 0)
        Game_Assert(2154, retail_source_path_001c479c, g_traceAssertAyMinCondition);
    if (ay >= g_mapHeight)
        Game_Assert(2155, retail_source_path_001c47d8, g_traceAssertAyMaxCondition);

    SearchTile *tile = &g_pathSearchRows[ay][ax];
    g_pathSearchTraceState.effects = nullptr;
    Path_Clear(path);

    while (ax != g_pathSearchTraceState.hitX || ay != g_pathSearchTraceState.hitY) {
        int backDir = tile->marks[side] & 7;
        int bx = ax + g_pathSearchDirections[backDir].dx;
        int by = ay + g_pathSearchDirections[backDir].dy;
        tile = &g_pathSearchRows[by][bx];
        Path_PushStep(path, ax, ay);

        if (bx == g_pathSearchTraceState.hitX && by == g_pathSearchTraceState.hitY)
            break;

        if (bx <= 0)
            Game_Assert(2182, retail_source_path_001c480c, g_traceAssertBxMinCondition);
        if (bx >= g_mapWidth)
            Game_Assert(2183, retail_source_path_001c4848, g_traceAssertBxMaxCondition);
        if (by <= 0)
            Game_Assert(2184, retail_source_path_001c487c, g_traceAssertByMinCondition);
        if (by >= g_mapHeight)
            Game_Assert(2185, retail_source_path_001c48b8, g_traceAssertByMaxCondition);

        if (tile->generation != g_searchDebugGenerations[by]) {
            g_reportFile = retail_source_path_001c48e0;
            g_reportLine = 2189;
            Game_Report(64, g_traceOffPathReportFormat,
                        g_activeSearchUnit.unit->id, (unsigned int)g_activeSearchUnit.unit->teamIndex);
            if (Debug_IsFlagEnabled(64)) {
                Debug_Log(g_traceOffPathMsgFormat,
                                     g_activeSearchUnit.unit->id,
                                     (unsigned int)g_activeSearchUnit.unit->teamIndex);
            }
            Path_Clear(path);
            g_activeSearchUnit.unit = 0;
            tile->generation = g_searchDebugGenerations[by];
            tile->marks[1 - side] |= 0x10;
            tile->marks[side] |= 0x20;
            waitForDebugSpacebar();
            return 0;
        }

        if ((tile->marks[side] & 0x08) != 0) {
            g_reportFile = retail_source_path_001c4968;
            g_reportLine = 2210;
            Game_Report(64, g_traceCircularReportFormat,
                        g_activeSearchUnit.unit->id, (unsigned int)g_activeSearchUnit.unit->teamIndex);
            if (Debug_IsFlagEnabled(64)) {
                Debug_Log(g_traceCircularMsgFormat,
                                     g_activeSearchUnit.unit->id,
                                     (unsigned int)g_activeSearchUnit.unit->teamIndex);
            }
            Path_Clear(path);
            g_activeSearchUnit.unit = 0;
            tile->marks[side] |= 0x20;
            waitForDebugSpacebar();
            return 0;
        }

        tile->marks[side] |= 0x08;
        if (backtrackSteps++ > 3000) {
            g_reportFile = retail_source_path_001c49f8;
            g_reportLine = 2231;
            Game_Report(64, g_traceLongReportFormat, 3000,
                        g_activeSearchUnit.unit->id, (unsigned int)g_activeSearchUnit.unit->teamIndex);
            Debug_Log(g_traceLongMsgFormat, 3000,
                                 g_activeSearchUnit.unit->id,
                                 (unsigned int)g_activeSearchUnit.unit->teamIndex);
            Path_Clear(path);
            g_activeSearchUnit.unit = 0;
            return 0;
        }

        ax = bx;
        ay = by;
    }

    int px, py;
    while (provisional_sub_5d40(&g_pathSearchTraceState.revPath, &px, &py)) {
        int topX, topY;
        if (!Path_GetPointFromEnd(path, &topX, &topY, 0) || topX != px || topY != py) {
            Path_PushStep(path, px, py);
        }
    }

    if (unit->order == 2 && (int)unit->field6c > 0) {
        --unit->field6c;
    }

    g_activeSearchUnit.unit = 0;
    return 3;
}
