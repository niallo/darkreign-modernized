#include "game_report.h"
#include "map_element.h"
#include "path.h"
#include "team.h"
#include "unit.h"
#include "unit_type.h"

#include <stdlib.h>

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern unsigned g_gameTick;

extern const unsigned char g_bypassTable_1d5488[2][8][16];
extern const char retail_source_path_001d5588[];
extern const char g_vectorDirSameTile[];
extern const char condition_1d5788[];
extern const char path_1d578c[];
extern const char path_1d57b4[];
extern const char g_stopMoveDestMinXCond[];
extern const char retail_source_path_001d57f4[];
extern const char g_stopMoveDestMinYCond[];
extern const char retail_source_path_001d5834[];
extern const char g_stopMoveDestMaxXCond[];
extern const char retail_source_path_001d587c[];
extern const char g_stopMoveDestMaxYCond[];
extern const char retail_source_path_001d58c4[];
extern const char g_unitCanEnterFile1[];
extern const char g_unitCanEnterFile2[];

SquadMember *__fastcall Unit_AtTile(int level, int x, int y);
void __fastcall UnitType_GetTilePassability(const UnitType *type, int x, int y,
                                            int *allowedOut, int *maxSlopeOut);
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall Unit_TryLocalPath(SquadMember *unit, int attempts);
int __fastcall Path_PushStep(Path *path, int x, int y);
int __fastcall Path_GetPointFromEnd(Path *path, int *xOut, int *yOut, int remove);
void __fastcall Part_RestartDefaultAnim(UnitPart *part);
void __fastcall provisional_sub_44e30(SquadMember *unit);
void __fastcall Unit_StepTileByVector(int dir, int x, int y, int *outX, int *outY);
void __fastcall UnitMove_StepByVector(int dir, int x, int y, int *outX, int *outY);
void __fastcall Unit_QueuePath(SquadMember *unit);
}

static inline int canEnterTile(SquadMember *unit, int x, int y, int nx, int ny) {
    int allowed0, slope0, allowed1, slope1;
    if (nx <= 0 || g_mapWidth <= nx || ny <= 0 || g_mapHeight <= ny)
        return 0;
    UnitType_GetTilePassability(unit->type, x, y, &allowed0, &slope0);
    UnitType_GetTilePassability(unit->type, nx, ny, &allowed1, &slope1);
    int a = Line_MapElementAt(x, y, g_unitCanEnterFile1, 1309)->words[6] & 31;
    int b = Line_MapElementAt(nx, ny, g_unitCanEnterFile2, 1309)->words[6] & 31;
    int delta = abs(a - b);
    if (delta <= slope0 && slope1 >= delta && allowed1)
        return 1;
    return 0;
}

static inline int checkMapCategory(SquadMember *u) {
    if (!(unsigned long)u)
        Game_Assert(426, path_1d578c, condition_1d5788);
    if ((u->flags & 2) && u->moveLevel == 1) {
        unsigned short v = Line_MapElementAt(u->x, u->y, path_1d57b4, 429)->words[6];
        v &= 0x3e0;
        v >>= 5;
        int category = v;
        if (category == 5 || category == 2)
            return 1;
    }
    return 0;
}

static inline int vectorDir(int x, int y, int nx, int ny) {
    if (x == nx && y == ny) {
        g_reportFile = retail_source_path_001d5588;
        g_reportLine = 91;
        Game_Report(1, g_vectorDirSameTile, x, y, nx, ny);
        return 0;
    }
    if (x == nx) {
        if (y < ny)
            return 6;
        return 2;
    }
    if (y == ny) {
        if (x < nx)
            return 0;
        return 4;
    }
    if (x < nx) {
        if (y < ny)
            return 7;
        return 1;
    }
    if (y < ny)
        return 5;
    return 3;
}

extern "C" void __fastcall provisional_sub_438d0(SquadMember *u, int x, int y) {
    SquadMember *occupant = Unit_AtTile(u->moveLevel, x, y);

    if (occupant &&
        Team_HasMutualRelationship(occupant->teamIndex, u->teamIndex, 4) &&
        u->type->buildingSrcDstCount != 0 &&
        u->moveDestinationX == occupant->x &&
        u->moveDestinationY == occupant->y &&
        canEnterTile(u, u->x, u->y, x, y) &&
        checkMapCategory(occupant)) {
        if (occupant->motionState == 0 && occupant->order == 0)
            Unit_TryLocalPath(occupant, 0);
        Path_PushStep(reinterpret_cast<Path *>(reinterpret_cast<unsigned char *>(u) + 1024), x, y);
        u->motionState = 2;
        u->waitUntil = g_gameTick + 100;
        return;
    }

    if (occupant &&
        occupant->motionState == 0 &&
        Team_HasMutualRelationship(occupant->teamIndex, u->teamIndex, 4) &&
        canEnterTile(u, u->x, u->y, x, y) &&
        checkMapCategory(u) &&
        Unit_TryLocalPath(occupant, 0)) {
        Path_PushStep(reinterpret_cast<Path *>(reinterpret_cast<unsigned char *>(u) + 1024), x, y);
        u->motionState = 2;
        u->waitUntil = g_gameTick + 100;
        return;
    }

    if (occupant && (occupant->motionState == 1 || occupant->motionState == 2)) {
        int occNextX, occNextY;
        if (Path_GetPointFromEnd(reinterpret_cast<Path *>(reinterpret_cast<unsigned char *>(occupant) + 1024),
                                 &occNextX, &occNextY, 0) &&
            (u->x != occNextX || u->y != occNextY)) {
            Path_PushStep(reinterpret_cast<Path *>(reinterpret_cast<unsigned char *>(u) + 1024), x, y);
            u->motionState = 2;
            u->waitUntil = g_gameTick + 100;
            return;
        }
    }

    int nextX, nextY;
    if (!Path_GetPointFromEnd(reinterpret_cast<Path *>(reinterpret_cast<unsigned char *>(u) + 1024),
                              &nextX, &nextY, 0)) {
        Path_Clear(reinterpret_cast<Path *>(reinterpret_cast<unsigned char *>(u) + 1024));
        u->unknown1c8[0x1da - 0x1c8] = 0;
        u->unknown1c8[0x1d8 - 0x1c8] = 0;
        u->unknown1c8[0x1d9 - 0x1c8] = 0;
        *reinterpret_cast<int *>(u->unknown134 + (0x134 - 0x134)) = u->x * 24;
        *reinterpret_cast<int *>(u->unknown134 + (0x138 - 0x134)) = u->y * 24;
        *reinterpret_cast<int *>(u->unknown1c8 + (0x1d0 - 0x1c8)) = u->x;
        *reinterpret_cast<int *>(u->unknown1c8 + (0x1d4 - 0x1c8)) = u->y;
        Part_RestartDefaultAnim(u->parts);
        u->moveDestinationX = u->x;
        u->moveDestinationY = u->y;
        if (u->moveDestinationX <= 0)
            Game_Assert(791, retail_source_path_001d57f4, g_stopMoveDestMinXCond);
        if (u->moveDestinationY <= 0)
            Game_Assert(792, retail_source_path_001d5834, g_stopMoveDestMinYCond);
        if (u->moveDestinationX >= g_mapWidth)
            Game_Assert(793, retail_source_path_001d587c, g_stopMoveDestMaxXCond);
        if (u->moveDestinationY >= g_mapHeight)
            Game_Assert(794, retail_source_path_001d58c4, g_stopMoveDestMaxYCond);
        provisional_sub_44e30(u);
        return;
    }

    int dir1 = vectorDir(u->x, u->y, x, y);
    int dir2 = vectorDir(x, y, nextX, nextY);
    int baseDir = dir1 & ~1;
    const unsigned char *p = g_bypassTable_1d5488[dir1 & 1][(dir2 - baseDir) & 7];

    while (*p != 9) {
        int curX = u->x;
        int curY = u->y;
        const unsigned char *start = p;
        int failed = 0;

        while (*p != 9 && *p != 8) {
            int stepX, stepY;
            Unit_StepTileByVector((*p + baseDir) & 7, curX, curY, &stepX, &stepY);
            if (canEnterTile(u, curX, curY, stepX, stepY) &&
                !Unit_AtTile(u->moveLevel, stepX, stepY)) {
                p++;
                curX = stepX;
                curY = stepY;
            } else {
                failed = 1;
                while (*p != 9 && *p != 8)
                    p++;
            }
        }

        if (!failed) {
            while (p != start) {
                p--;
                Path_PushStep(reinterpret_cast<Path *>(reinterpret_cast<unsigned char *>(u) + 1024), curX, curY);
                int prevX, prevY;
                UnitMove_StepByVector((*p + baseDir) & 7, curX, curY, &prevX, &prevY);
                curX = prevX;
                curY = prevY;
            }
            return;
        }

        if (*p == 8)
            p++;
    }

    Unit_QueuePath(u);
}
