#include "path_search_state.h"
// Provisional behavioral reconstruction for GOG 2.1.0.46 DKREIGN.EXE
// RVA [0x7d90, 0x8f22) (4498 bytes), Pathsrch.c A* search step with
// fallback to direct-line / wall-follow trace initialization.
#include "unit.h"
#include "unit_type.h"
#include "unit_id_handle.h"
#include "path.h"
#include "map_element.h"
#include "game_report.h"
#include "game_error.h"
#include <stdlib.h>

#pragma pack(push, 1)
struct SearchCell {
    unsigned char generation;
    unsigned short g;
    unsigned short f;
    unsigned char flags;
};
#pragma pack(pop)

struct PathSearchDirection {
    int dx;
    int dy;
};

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
    int searchSteps;
};

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;

PathSearchDirection g_pathSearchDirections[8] = {
    {0, -1},
    {1, -1},
    {1, 0},
    {1, 1},
    {0, 1},
    {-1, 1},
    {-1, 0},
    {-1, -1}
};
extern int g_dirFromDelta_1c3650[9];
extern const double g_pathDiagCostScale_1b2048;
extern unsigned pathGMax;
extern unsigned pathGMin;
extern unsigned pathFMax;
extern unsigned pathFMin;

extern int g_searchDebugType;
PathPQ *g_searchOpenHeap = {};
extern SearchCell **g_pathSearchRows;
extern unsigned char *g_searchDebugGenerations;
extern PathSearchState g_activeSearchUnit;
extern unsigned retail_34f52c;
extern unsigned retail_34f530;
extern PathSearchQueue g_pathSearchQueues[9];
extern int g_pathSearchTeam;
TraceState g_pathSearchTraceState = {};

// Retail .data strings (Pathsrch.c paths and assertion/log messages)
extern const char retail_source_path_001c390c[];
extern const char retail_source_path_001c3990[];
extern const char retail_source_path_001c3e00[];
extern const char retail_source_path_001c3e3c[];
extern const char retail_source_path_001c3e70[];
extern const char retail_source_path_001c3eac[];
extern const char retail_source_path_001c3ee0[];
extern const char retail_source_path_001c3f1c[];
extern const char retail_source_path_001c3f50[];
extern const char retail_source_path_001c3f8c[];
extern const char retail_source_path_001c436c[];
extern const char retail_source_path_001c4410[];
extern const char retail_source_path_001c4458[];
extern const char retail_source_path_001c4498[];
extern const char retail_source_path_001c44e0[];
extern const char retail_source_path_001c4514[];
extern const char retail_source_path_001c4550[];
extern const char retail_source_path_001c4584[];
extern const char retail_source_path_001c45c0[];
extern const char retail_source_path_001c45e8[];
extern const char retail_source_path_001c4670[];
extern const char retail_source_path_001c4a80[];
extern const char retail_source_path_001c4b08[];
extern const char retail_source_path_001c4b38[];
extern const char retail_source_path_001c4b68[];
extern const char retail_source_path_001c4b98[];
extern const char retail_source_path_001c4bc8[];
extern const char retail_source_path_001c4bf8[];

extern const char str_pos_le_pq_size_1c38fc[];
extern const char str_sx_gt_0_1c3df4[];
extern const char str_sx_lt_mapsizex_1c3e28[];
extern const char str_sy_gt_0_1c3e64[];
extern const char str_sy_lt_mapsizey_1c3e98[];
extern const char str_dx_gt_0_1c3ed4[];
extern const char str_dx_lt_mapsizex_1c3f08[];
extern const char str_dy_gt_0_1c3f44[];
extern const char str_dy_lt_mapsizey_1c3f78[];
extern const char str_unit_1c4364[];
extern const char str_clobbering_1c4394[];
extern const char str_warp_unvisited_1c43b8[];
extern const char str_cpos_x_gt_0_1c43f8[];
extern const char str_cpos_x_lt_mapsizex_1c4438[];
extern const char str_cpos_y_gt_0_1c4480[];
extern const char str_cpos_y_lt_mapsizey_1c44c0[];
extern const char str_bx_gt_0_1c4508[];
extern const char str_bx_lt_mapsizex_1c453c[];
extern const char str_by_gt_0_1c4578[];
extern const char str_by_lt_mapsizey_1c45ac[];
extern const char str_circularity_1c4610[];
extern const char str_circularity_1c4640[];
extern const char str_path_too_long_1c4698[];
extern const char str_path_too_long_1c46c4[];
extern const char str_illegal_search_type_1c4aa8[];
extern const char str_u_1c4b04[];
extern const char str_revpath_1c4b30[];
extern const char str_j_ge_0_1c4b60[];
extern const char str_i_ge_0_1c4b90[];
extern const char str_j_le_2_1c4bc0[];
extern const char str_i_le_2_1c4bf0[];

// Callees
int __fastcall Team_GetRelationship(int first, int second);
void __cdecl Debug_Log(const char *fmt, ...);
int __fastcall Path_PushStep(Path *path, int x, int y);
int __fastcall provisional_sub_61f0(SquadMember *unit, int fromX, int fromY,
                                    unsigned toX, unsigned toY, float stepCost);
int __fastcall PathSearch_Push(PathPQ *pq, unsigned packed);
void __fastcall PathSearch_InvalidateDescendants(PathPQ *pq, unsigned packed);
void __fastcall PathSearch_HeapSiftDown(PathPQ *pq, unsigned pos);
int __fastcall provisional_sub_7b80(void);
int __fastcall provisional_sub_7d90(void);
int __fastcall provisional_sub_8f30(void);
SquadMember *__fastcall UnitId_GetUnit(UnitId *uid);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
float __fastcall Unit_GetTileMoveCost(SquadMember *unit, int curX, int curY, int nx, int ny);
int __fastcall provisional_Unitmove_c_routine_at_0x41690(SquadMember *first, SquadMember *second);
int __fastcall Unit_CanEnterTile(SquadMember *unit, int curX, int curY, int dstX, int dstY);
int __fastcall Debug_IsFlagEnabled(unsigned mask);
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
SquadMember *__fastcall Unit_AtTile(int moveLevel, int x, int y);
int __fastcall provisional_sub_6dcb0(UnitType *type, int x, int y);
}

static inline int canStepToTile(SquadMember *unit, int curX, int curY, int nx, int ny) {
    if (!Unit_CanEnterTile(unit, curX, curY, nx, ny))
        return 0;
    if (provisional_sub_6dcb0(unit->type, nx, ny) != 0)
        return 0;

    SquadMember *occ = Unit_AtTile(unit->moveLevel, nx, ny);
    int occPassable = 1;
    if (occ != 0) {
        if (occ->motionState == 1) {
            occPassable = 1;
        } else if (occ->activeMoveRequest != 0 && unit->activeMoveRequest == occ->activeMoveRequest) {
            occPassable = 1;
        } else if (unit->order == 1 && unit->destinationX == 2 &&
                   UnitId_GetUnit(reinterpret_cast<UnitId *>(&unit->destinationY)) == occ) {
            occPassable = 1;
        } else if (*reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(occ->type) + 0xef4) <=
                   *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(unit->type) + 0xef0) &&
                   Team_GetRelationship(unit->teamIndex, occ->teamIndex) == 1) {
            occPassable = 1;
        } else if (unit->order == 10 &&
                   *reinterpret_cast<SquadMember **>(&unit->destinationX) == occ) {
            occPassable = 1;
        } else if (provisional_Unitmove_c_routine_at_0x41690(unit, occ)) {
            occPassable = 1;
        } else {
            occPassable = 0;
        }
    }

    if (occPassable)
        return 1;

    MapElement *elem = Line_MapElementAt(curX, curY, retail_source_path_001c3990, 925);
    return (elem->words[6] & 0x3e0) == 0xa0;
}

extern "C" int __fastcall provisional_sub_7d90(void) {
    SquadMember *unit = g_activeSearchUnit.unit;
    if (!unit)
        Game_Assert(1614, retail_source_path_001c436c, str_unit_1c4364);

    Path *unitPath = reinterpret_cast<Path *>(reinterpret_cast<unsigned char *>(unit) + 1024);
    int destX = g_activeSearchUnit.dpos.x;
    int destY = g_activeSearchUnit.dpos.y;
    int loopState = 0;
    int baseDir = unit->id % 8;

    do {
        PathPQ *pq = g_searchOpenHeap;
        unsigned packed;
        if (pq->size == 0) {
            packed = 0xffffffffu;
        } else {
            packed = pq->items[1];
            pq->items[1] = pq->items[pq->size];
            if (--pq->size != 0)
                PathSearch_HeapSiftDown(pq, 1);
        }

        if (packed == 0xffffffffu) {
            loopState = 5;
            break;
        }

        int curX = static_cast<int>(packed & 0xffffu);
        int curY = static_cast<int>(packed >> 16);
        g_activeSearchUnit.cpos.x = curX;
        g_activeSearchUnit.cpos.y = curY;

        SearchCell *curCell = &g_pathSearchRows[curY][curX];
        unsigned dist = static_cast<unsigned>(
            abs(g_activeSearchUnit.dpos.y - curY) + abs(g_activeSearchUnit.dpos.x - curX));
        if (dist < g_activeSearchUnit.bestDist) {
            g_activeSearchUnit.bestDist = dist;
            g_activeSearchUnit.best.x = g_activeSearchUnit.cpos.x;
            g_activeSearchUnit.best.y = curY;
        }

        if (g_activeSearchUnit.bestDist <= g_activeSearchUnit.goalRadius) {
            loopState = 2;
        } else {
            curCell->flags |= 0x10;
            int dir = baseDir;
            for (int remaining = 8; remaining > 0; --remaining) {
                int nx = curX + g_pathSearchDirections[dir].dx;
                int ny = curY + g_pathSearchDirections[dir].dy;
                if (nx > 0 && nx < g_mapWidth && ny > 0 && ny < g_mapHeight) {
                    if (canStepToTile(unit, curX, curY, nx, ny)) {
                        SearchCell *nb = &g_pathSearchRows[ny][nx];
                        if (nb->generation != g_searchDebugGenerations[ny]) {
                            unsigned nbPacked = (static_cast<unsigned>(ny) << 16) + static_cast<unsigned>(nx);
                            float stepCost = Unit_GetTileMoveCost(unit, curX, curY, nx, ny);
                            double scaled = (curX != nx && curY != ny) ? (stepCost * g_pathDiagCostScale_1b2048) : stepCost;
                            unsigned short newG = static_cast<unsigned short>(static_cast<int>(scaled) + curCell->g);
                            nb->g = newG;
                            unsigned short h = static_cast<unsigned short>(
                                provisional_sub_61f0(unit, nx, ny, destX, destY, stepCost));
                            nb->f = static_cast<unsigned short>(newG + h);

                            if (nb->g > pathGMax) pathGMax = nb->g;
                            if (nb->g < pathGMin) pathGMin = nb->g;
                            if (nb->f > pathFMax) pathFMax = nb->f;
                            if (nb->f < pathFMin) pathFMin = nb->f;

                            nb->flags = static_cast<unsigned char>((nb->flags & ~0x07) | ((dir + 4) & 7));
                            nb->flags &= static_cast<unsigned char>(~0x10);
                            nb->flags &= static_cast<unsigned char>(~0x08);
                            if (PathSearch_Push(g_searchOpenHeap, nbPacked))
                                nb->generation = g_searchDebugGenerations[ny];
                        } else {
                            float stepCost = Unit_GetTileMoveCost(unit, curX, curY, nx, ny);
                            double scaled = (curX != nx && curY != ny) ? (stepCost * g_pathDiagCostScale_1b2048) : stepCost;
                            unsigned short newG = static_cast<unsigned short>(static_cast<int>(scaled) + curCell->g);
                            if (newG < nb->g) {
                                unsigned nbPacked = (static_cast<unsigned>(ny) << 16) + static_cast<unsigned>(nx);
                                unsigned oldF = nb->f;
                                nb->g = newG;
                                unsigned short h = static_cast<unsigned short>(
                                    provisional_sub_61f0(unit, nx, ny, destX, destY, stepCost));
                                nb->f = static_cast<unsigned short>(newG + h);

                                if (nb->g > pathGMax) pathGMax = nb->g;
                                if (nb->g < pathGMin) pathGMin = nb->g;
                                if (nb->f > pathFMax) pathFMax = nb->f;
                                if (nb->f < pathFMin) pathFMin = nb->f;

                                nb->flags = static_cast<unsigned char>((nb->flags & ~0x07) | ((dir + 4) & 7));
                                if (nb->flags & 0x10) {
                                    if (PathSearch_Push(g_searchOpenHeap, nbPacked)) {
                                        nb->flags &= static_cast<unsigned char>(~0x10);
                                    } else {
                                        if (Debug_IsFlagEnabled(0x40))
                                            Debug_Log(
                                                str_clobbering_1c4394,
                                                g_activeSearchUnit.unit->id,
                                                g_activeSearchUnit.unit->teamIndex);
                                        PathSearch_InvalidateDescendants(g_searchOpenHeap, nbPacked);
                                    }
                                } else {
                                    PathPQ *openPQ = g_searchOpenHeap;
                                    unsigned pos = 1;
                                    while (pos <= openPQ->size && openPQ->items[pos] != nbPacked)
                                        ++pos;
                                    if (pos > openPQ->size)
                                        Game_Assert(535, retail_source_path_001c390c, str_pos_le_pq_size_1c38fc);

                                    unsigned curF = g_pathSearchRows[nbPacked >> 16][nbPacked & 0xffffu].f;
                                    if (curF > oldF) {
                                        PathSearch_HeapSiftDown(openPQ, pos);
                                    } else if (curF < oldF) {
                                        unsigned item = openPQ->items[pos];
                                        unsigned itemF = g_pathSearchRows[item >> 16][item & 0xffffu].f;
                                        while (pos > 1) {
                                            unsigned parent = pos >> 1;
                                            unsigned parentItem = openPQ->items[parent];
                                            unsigned parentF = g_pathSearchRows[parentItem >> 16][parentItem & 0xffffu].f;
                                            if (parentF <= itemF)
                                                break;
                                            openPQ->items[pos] = parentItem;
                                            pos = parent;
                                        }
                                        openPQ->items[pos] = item;
                                    }
                                }
                            }
                        }
                    }
                }
                if (dir == 7)
                    dir = 0;
                else
                    ++dir;
            }
        }

        ++g_activeSearchUnit.iterThisTick;
        ++g_pathSearchQueues[g_pathSearchTeam].searchSteps;
        ++g_activeSearchUnit.iterTotal;
        if (loopState == 0) {
            if (g_activeSearchUnit.iterThisTick >= retail_34f52c)
                loopState = 1;
            else if (g_activeSearchUnit.iterTotal >= retail_34f530)
                loopState = 4;
        }
    } while (loopState == 0);

    if (loopState == 1)
        return 2;

    int retCode;
    if (g_activeSearchUnit.cpos.x == g_activeSearchUnit.dpos.x &&
        g_activeSearchUnit.cpos.y == g_activeSearchUnit.dpos.y) {
        retCode = 3;
    } else {
        g_activeSearchUnit.cpos.x = g_activeSearchUnit.best.x;
        g_activeSearchUnit.cpos.y = g_activeSearchUnit.best.y;
        if (g_pathSearchRows[g_activeSearchUnit.best.y][g_activeSearchUnit.best.x].generation !=
                g_searchDebugGenerations[g_activeSearchUnit.best.y] &&
            (g_activeSearchUnit.spos.x != g_activeSearchUnit.best.x ||
             g_activeSearchUnit.spos.y != g_activeSearchUnit.best.y)) {
            if (Debug_IsFlagEnabled(0x40))
                Debug_Log(
                    str_warp_unvisited_1c43b8,
                    g_activeSearchUnit.unit->id,
                    g_activeSearchUnit.unit->teamIndex);
            g_activeSearchUnit.unit = 0;
            return 0;
        }

        if ((g_activeSearchUnit.spos.x == g_activeSearchUnit.best.x &&
             g_activeSearchUnit.spos.y == g_activeSearchUnit.best.y) ||
            provisional_sub_7b80() != 0) {
            int sx = g_activeSearchUnit.spos.x;
            int sy = g_activeSearchUnit.spos.y;
            int dx = g_activeSearchUnit.dpos.x;
            int dy = g_activeSearchUnit.dpos.y;

            if (sx <= 0) Game_Assert(1398, retail_source_path_001c3e00, str_sx_gt_0_1c3df4);
            if (sx >= g_mapWidth) Game_Assert(1399, retail_source_path_001c3e3c, str_sx_lt_mapsizex_1c3e28);
            if (sy <= 0) Game_Assert(1400, retail_source_path_001c3e70, str_sy_gt_0_1c3e64);
            if (sy >= g_mapHeight) Game_Assert(1401, retail_source_path_001c3eac, str_sy_lt_mapsizey_1c3e98);
            if (dx <= 0) Game_Assert(1404, retail_source_path_001c3ee0, str_dx_gt_0_1c3ed4);
            if (dx >= g_mapWidth) Game_Assert(1405, retail_source_path_001c3f1c, str_dx_lt_mapsizex_1c3f08);
            if (dy <= 0) Game_Assert(1406, retail_source_path_001c3f50, str_dy_gt_0_1c3f44);
            if (dy >= g_mapHeight) Game_Assert(1407, retail_source_path_001c3f8c, str_dy_lt_mapsizey_1c3f78);

            for (int y = 0; y < g_mapHeight; ++y) {
                if (++g_searchDebugGenerations[y] == 0) {
                    g_searchDebugGenerations[y] = 1;
                    SearchCell *row = g_pathSearchRows[y];
                    for (int x = 0; x < g_mapWidth; ++x)
                        row[x].generation = 0;
                }
            }

            g_activeSearchUnit.unit = unit;
            g_activeSearchUnit.spos.x = sx;
            g_activeSearchUnit.spos.y = sy;
            g_activeSearchUnit.dpos.x = dx;
            g_activeSearchUnit.dpos.y = dy;
            Path_Clear(&g_pathSearchTraceState.revPath);

            if (!unit)
                Game_Assert(2362, retail_source_path_001c4b08, str_u_1c4b04);
            if (!reinterpret_cast<unsigned long>(&g_pathSearchTraceState.revPath))
                Game_Assert(2363, retail_source_path_001c4b38, str_revpath_1c4b30);

            if (sx == dx && sy == dy) {
                g_activeSearchUnit.unit = 0;
                return 3;
            }

            Path_Clear(&g_pathSearchTraceState.revPath);
            int curX = sx;
            int curY = sy;
            int prevX = sx;
            int prevY = sy;
            int adx = dx - sx;
            int ady = dy - sy;
            int stepX = 1;
            int stepY = 1;
            int err = 0;
            if (adx < 0) {
                stepX = -1;
                adx = -adx;
            }
            if (ady < 0) {
                stepY = -1;
                ady = -ady;
            }

            if (adx > ady) {
                while (curX != dx) {
                    prevX = curX;
                    prevY = curY;
                    err += ady;
                    if (err > adx) {
                        err -= adx;
                        curY += stepY;
                    }
                    curX += stepX;
                    if (!canStepToTile(unit, prevX, prevY, curX, curY))
                        break;
                    Path_PushStep(&g_pathSearchTraceState.revPath, curX, curY);
                }
            } else {
                while (curY != dy) {
                    prevX = curX;
                    prevY = curY;
                    err += adx;
                    if (err > 0) {
                        err -= ady;
                        curX += stepX;
                    }
                    curY += stepY;
                    if (!canStepToTile(unit, prevX, prevY, curX, curY))
                        break;
                    Path_PushStep(&g_pathSearchTraceState.revPath, curX, curY);
                }
            }

            int lastGoodX = prevX;
            int lastGoodY = prevY;
            int j = (curX - prevX) + 1;
            int i = (curY - prevY) + 1;
            if (j < 0) Game_Assert(2459, retail_source_path_001c4b68, str_j_ge_0_1c4b60);
            if (i < 0) Game_Assert(2460, retail_source_path_001c4b98, str_i_ge_0_1c4b90);
            if (j > 2) Game_Assert(2461, retail_source_path_001c4bc8, str_j_le_2_1c4bc0);
            if (i > 2) Game_Assert(2462, retail_source_path_001c4bf8, str_i_le_2_1c4bf0);

            int hitDir = g_dirFromDelta_1c3650[i * 3 + j];
            if (hitDir == -1) {
                g_activeSearchUnit.unit = 0;
                return 3;
            }

            g_searchDebugType = 1;
            g_pathSearchTraceState.hitX = lastGoodX;
            g_pathSearchTraceState.hitY = lastGoodY;
            g_pathSearchTraceState.minX = (static_cast<unsigned>(dx) < static_cast<unsigned>(lastGoodX))
                                     ? static_cast<unsigned>(dx)
                                     : static_cast<unsigned>(lastGoodX);
            g_pathSearchTraceState.minY = (static_cast<unsigned>(lastGoodY) < static_cast<unsigned>(dy))
                                     ? static_cast<unsigned>(lastGoodY)
                                     : static_cast<unsigned>(dy);
            g_pathSearchTraceState.maxX = (static_cast<unsigned>(dx) > static_cast<unsigned>(lastGoodX))
                                     ? static_cast<unsigned>(dx)
                                     : static_cast<unsigned>(lastGoodX);
            g_pathSearchTraceState.maxY = (static_cast<unsigned>(lastGoodY) > static_cast<unsigned>(dy))
                                     ? static_cast<unsigned>(lastGoodY)
                                     : static_cast<unsigned>(dy);

            for (int arm = 0; arm < 2; ++arm) {
                g_pathSearchTraceState.arms[arm].active = 0;
                g_pathSearchTraceState.arms[arm].dir = ((arm == 0) ? (hitDir + 2) : (hitDir - 2)) & 7;
                g_pathSearchTraceState.arms[arm].x = lastGoodX;
                g_pathSearchTraceState.arms[arm].y = lastGoodY;
                g_pathSearchTraceState.arms[arm].steps = 0;
            }

            g_activeSearchUnit.iterTotal = 0;
            g_pathSearchTraceState.lineDy = g_pathSearchTraceState.hitY - g_activeSearchUnit.dpos.y;
            g_pathSearchTraceState.lineDx = g_activeSearchUnit.dpos.x - g_pathSearchTraceState.hitX;

            if (g_searchDebugType == 0)
                return provisional_sub_7d90();
            if (g_searchDebugType == 1)
                return provisional_sub_8f30();

            g_errorFile = retail_source_path_001c4a80;
            g_errorLine = 2283;
            Game_Error(4, str_illegal_search_type_1c4aa8, g_searchDebugType);
            return 0;
        }

        retCode = 4;
    }

    unsigned pathLen = 0;
    if (g_activeSearchUnit.cpos.x <= 0)
        Game_Assert(1879, retail_source_path_001c4410, str_cpos_x_gt_0_1c43f8);
    if (g_activeSearchUnit.cpos.x >= g_mapWidth)
        Game_Assert(1880, retail_source_path_001c4458, str_cpos_x_lt_mapsizex_1c4438);
    if (g_activeSearchUnit.cpos.y <= 0)
        Game_Assert(1881, retail_source_path_001c4498, str_cpos_y_gt_0_1c4480);
    if (g_activeSearchUnit.cpos.y >= g_mapHeight)
        Game_Assert(1882, retail_source_path_001c44e0, str_cpos_y_lt_mapsizey_1c44c0);

    int bx = g_activeSearchUnit.cpos.x;
    int by = g_activeSearchUnit.cpos.y;
    SearchCell *cell = &g_pathSearchRows[by][bx];

    g_pathSearchTraceState.startX = g_activeSearchUnit.cpos.x;
    g_pathSearchTraceState.startY = g_activeSearchUnit.cpos.y;
    g_pathSearchTraceState.effects = g_activeSearchUnit.unit->type->effects;
    g_pathSearchTraceState.destX = g_activeSearchUnit.dpos.x;
    g_pathSearchTraceState.destY = g_activeSearchUnit.dpos.y;
    Path_Clear(unitPath);

    while (bx != g_activeSearchUnit.spos.x || by != g_activeSearchUnit.spos.y) {
        int pdir = cell->flags & 7;
        int nextBx = bx + g_pathSearchDirections[pdir].dx;
        int nextBy = by + g_pathSearchDirections[pdir].dy;
        cell = &g_pathSearchRows[nextBy][nextBx];
        Path_PushStep(unitPath, bx, by);

        if (nextBx <= 0) Game_Assert(1913, retail_source_path_001c4514, str_bx_gt_0_1c4508);
        if (nextBx >= g_mapWidth) Game_Assert(1914, retail_source_path_001c4550, str_bx_lt_mapsizex_1c453c);
        if (nextBy <= 0) Game_Assert(1915, retail_source_path_001c4584, str_by_gt_0_1c4578);
        if (nextBy >= g_mapHeight) Game_Assert(1916, retail_source_path_001c45c0, str_by_lt_mapsizey_1c45ac);

        if (cell->flags & 8) {
            g_reportFile = retail_source_path_001c45e8;
            g_reportLine = 1920;
            Game_Report(64, str_circularity_1c4610,
                        g_activeSearchUnit.unit->id,
                        g_activeSearchUnit.unit->teamIndex);
            if (Debug_IsFlagEnabled(64))
                Debug_Log(str_circularity_1c4640,
                                          g_activeSearchUnit.unit->id,
                                          g_activeSearchUnit.unit->teamIndex);
            Path_Clear(unitPath);
            g_activeSearchUnit.unit = 0;
            return 0;
        }

        cell->flags |= 8;
        if (pathLen++ > 3000) {
            g_reportFile = retail_source_path_001c4670;
            g_reportLine = 1934;
            Game_Report(64, str_path_too_long_1c4698, 3000,
                        g_activeSearchUnit.unit->id,
                        g_activeSearchUnit.unit->teamIndex);
            Debug_Log(str_path_too_long_1c46c4, 3000,
                                      g_activeSearchUnit.unit->id,
                                      g_activeSearchUnit.unit->teamIndex);
            Path_Clear(unitPath);
            g_activeSearchUnit.unit = 0;
            return 0;
        }

        bx = nextBx;
        by = nextBy;
    }

    g_activeSearchUnit.unit = 0;
    return retCode;
}
