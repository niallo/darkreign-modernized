#include "game_tables.h"
#include <stdlib.h>

#include "game_report.h"
#include "map_element.h"
#include "path.h"
#include "unit.h"
#include "unit_part.h"
#include "unit_part_draw.h"
#include "unit_type.h"

struct MoveQuadTransform {
    unsigned char flipX;
    unsigned char flipY;
    unsigned char swapXY;
};

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;

extern const char g_unitCanEnterFile1[];
extern const char g_unitCanEnterFile2[];
extern const char retail_source_path_001d5588[];
extern const char g_vectorDirSameTile[];

// Provisional missing bindings (see result.json missing_bindings):
extern const unsigned char g_moveCurveIndex[2][8];
extern const unsigned char g_moveAngleDelta[2][8];
extern const MoveQuadTransform g_moveQuadTransform[4] = {
    {0, 0, 0},
    {1, 0, 1},
    {1, 1, 0},
    {0, 1, 1}
};

extern const char retail_source_path_001d5914[];
extern const char g_walkOffMapReport[];
extern const char g_stopMoveDestMinXCond[];
extern const char retail_source_path_001d57f4[];
extern const char g_stopMoveDestMinYCond[];
extern const char retail_source_path_001d5834[];
extern const char g_stopMoveDestMaxXCond[];
extern const char retail_source_path_001d587c[];
extern const char g_stopMoveDestMaxYCond[];
extern const char retail_source_path_001d58c4[];

int __fastcall provisional_sub_5d40(Path *path, int *x, int *y);
unsigned char __fastcall Unit_ProcessNextTileStep(SquadMember *unit, int x, int y);
SquadMember *__fastcall Unit_AtTile(int level, int x, int y);
void __fastcall Part_RestartDefaultAnim(UnitPart *part);
void __fastcall provisional_sub_438d0(SquadMember *unit, int x, int y);
int __fastcall provisional_sub_6dcb0(const UnitType *type, int x, int y);
void __fastcall UnitType_GetTilePassability(const UnitType *type, int x, int y,
                                            int *speed, int *maxSlope);
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
int __fastcall Path_GetPointFromEnd(Path *path, int *x, int *y, int index);
void __fastcall Unit_UnlinkTileOccupant(SquadMember *unit);
void __fastcall Unit_LinkTileOccupant(SquadMember *unit);
int __fastcall provisional_sub_413c0(SquadMember *unit, int fromX, int fromY,
                                     int toX, int toY, int *speedOut);
void __fastcall Anim_Start(UnitPart *part, int animId, int rate, int loop);
void __fastcall Parts_SetFacingImmediate(UnitPart *part, int direction);
void __fastcall Path_Clear(Path *path);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall provisional_sub_44e30(SquadMember *unit);
void __fastcall provisional_sub_a0e40(SquadMember *unit);
}

static inline void resetTilePosition(SquadMember *unit) {
    unit->unknown1c8[0x1da - 0x1c8] = 0;
    unit->unknown1c8[0x1d8 - 0x1c8] = 0;
    unit->unknown1c8[0x1d9 - 0x1c8] = 0;
    *reinterpret_cast<int *>(unit->unknown134 + (0x134 - 0x134)) = unit->x * 24;
    *reinterpret_cast<int *>(unit->unknown134 + (0x138 - 0x134)) = unit->y * 24;
    *reinterpret_cast<int *>(unit->unknown1c8 + (0x1d0 - 0x1c8)) = unit->x;
    *reinterpret_cast<int *>(unit->unknown1c8 + (0x1d4 - 0x1c8)) = unit->y;
    Part_RestartDefaultAnim(unit->parts);
}

static inline int unitCanEnterTile(SquadMember *unit, int x, int y, int nx, int ny) {
    int allowed0, slope0, allowed1, slope1;
    if (nx <= 0 || g_mapWidth <= nx || ny <= 0 || g_mapHeight <= ny)
        return 0;
    UnitType_GetTilePassability(unit->type, x, y, &allowed0, &slope0);
    UnitType_GetTilePassability(unit->type, nx, ny, &allowed1, &slope1);
    int h0 = Line_MapElementAt(x, y, g_unitCanEnterFile1, 1309)->words[6] & 31;
    int h1 = Line_MapElementAt(nx, ny, g_unitCanEnterFile2, 1309)->words[6] & 31;
    int delta = abs(h0 - h1);
    if (slope0 >= delta && slope1 >= delta && allowed1)
        return 1;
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

extern "C" int __fastcall provisional_sub_43330(SquadMember *unit) {
    int nextX, nextY;
    Path *path = reinterpret_cast<Path *>(reinterpret_cast<unsigned char *>(unit) + 1024);
    if (!provisional_sub_5d40(path, &nextX, &nextY))
        return 1;

    if (!Unit_ProcessNextTileStep(unit, nextX, nextY))
        return 0;

    SquadMember *occupant = Unit_AtTile(unit->moveLevel, nextX, nextY);
    if (occupant && occupant != unit) {
        resetTilePosition(unit);
        provisional_sub_438d0(unit, nextX, nextY);
        return 0;
    }

    if (provisional_sub_6dcb0(unit->type, nextX, nextY) ||
        !unitCanEnterTile(unit, unit->x, unit->y, nextX, nextY)) {
        provisional_sub_438d0(unit, nextX, nextY);
        return 0;
    }

    int dir1 = vectorDir(unit->x, unit->y, nextX, nextY);
    int next2X, next2Y;
    int dir2;
    if (Path_GetPointFromEnd(path, &next2X, &next2Y, 0))
        dir2 = vectorDir(nextX, nextY, next2X, next2Y);
    else
        dir2 = dir1;

    if (nextX <= 0 || nextY <= 0 || nextX >= g_mapWidth || nextY >= g_mapHeight) {
        g_reportFile = retail_source_path_001d5914;
        g_reportLine = 1114;
        Game_Report(1, g_walkOffMapReport);
        Path_Clear(path);
        resetTilePosition(unit);
        unit->moveDestinationX = unit->x;
        unit->moveDestinationY = unit->y;
        if (unit->moveDestinationX <= 0)
            Game_Assert(791, retail_source_path_001d57f4, g_stopMoveDestMinXCond);
        if (unit->moveDestinationY <= 0)
            Game_Assert(792, retail_source_path_001d5834, g_stopMoveDestMinYCond);
        if (unit->moveDestinationX >= g_mapWidth)
            Game_Assert(793, retail_source_path_001d587c, g_stopMoveDestMaxXCond);
        if (unit->moveDestinationY >= g_mapHeight)
            Game_Assert(794, retail_source_path_001d58c4, g_stopMoveDestMaxYCond);
        provisional_sub_44e30(unit);
        provisional_sub_a0e40(unit);
        return 0;
    }

    Unit_UnlinkTileOccupant(unit);
    *reinterpret_cast<int *>(unit->unknown1c8 + (0x1d0 - 0x1c8)) = unit->x;
    *reinterpret_cast<int *>(unit->unknown1c8 + (0x1d4 - 0x1c8)) = unit->y;
    unit->x = nextX;
    unit->y = nextY;
    Unit_LinkTileOccupant(unit);

    const MoveQuadTransform *quad = &g_moveQuadTransform[dir1 / 2];
    unit->unknown1c8[0x1dd - 0x1c8] = quad->flipX;
    unit->unknown1c8[0x1de - 0x1c8] = quad->flipY;
    unit->unknown1c8[0x1df - 0x1c8] = quad->swapXY;

    unsigned char baseAngle = static_cast<unsigned char>((dir1 & 6) << 5);
    unit->unknown1c8[0x1db - 0x1c8] = baseAngle;

    int diag = dir1 & 1;
    int relDir = (dir2 - (dir1 & ~1)) & 7;
    unsigned char curveIndex = g_moveCurveIndex[diag][relDir];
    *reinterpret_cast<const CurvePoint **>(unit->unknown1c8 + 28) =
        &g_moveCurves[100 * curveIndex];
    unit->unknown1c8[0x1dc - 0x1c8] =
        static_cast<unsigned char>(g_moveAngleDelta[diag][relDir] + baseAngle);

    int speed;
    int step = provisional_sub_413c0(
        unit,
        *reinterpret_cast<int *>(unit->unknown1c8 + (0x1d0 - 0x1c8)),
        *reinterpret_cast<int *>(unit->unknown1c8 + (0x1d4 - 0x1c8)),
        unit->x, unit->y, &speed);
    unit->unknown1c8[0x1d9 - 0x1c8] = static_cast<unsigned char>(step);

    int animId = partDrawView(unit->parts).draw.frame;
    Anim_Start(unit->parts, animId, (speed << 16) / 150, 1);
    Parts_SetFacingImmediate(unit->parts, dir1 << 5);
    return 1;
}
