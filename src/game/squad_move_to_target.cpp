// Port LP64 override for src/squad_move_to_target.cpp.
// Aligns StrategyMap::movementBlocked (+84 on LP64, i386 +0x30) with canonical
// StrategyMap layout (9 Team* pointers = 72 bytes + rows + cols + cellSize).
#include "squad.h"
#include "unit.h"
#include "unit_type.h"
#include "game_report.h"
#include <stdlib.h>

struct StrategyMap {
    void *teams[9];
    int rows;
    int cols;
    int cellSize;
    int movementBlocked;
    int allRevealed;
};

extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
int __fastcall Random_NextLevelSeeded(int);
unsigned __fastcall Line_HypotenuseAt(int, int, const char *, int);
void __fastcall Unit_MoveTo(SquadMember *, int, int);
void __fastcall Unit_RequestDelay(SquadMember *, unsigned);
extern int g_mapWidth, g_mapHeight;
extern const char targetSquadCondition[], targetSquadFile[];
extern const char targetUnitCondition[], targetUnitFile[];
extern const char targetSpeedFile[], targetSpeedFormat[];
extern const char targetDistanceFile[], targetMoveFile[], targetMoveFormat[];
}

static inline short targetCoordinate(SquadPartner *target, int offset) {
    return *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(target) + offset);
}

static inline int &field1f4(SquadMember *unit) {
    return *reinterpret_cast<int *>(unit->unknown1f4);
}

extern "C" void __fastcall Squad_MoveToTarget(
    StrategyMap *map, Squad *squad, SquadPartner *target) {
    if (!squad)
        Game_Assert(496, targetSquadFile, targetSquadCondition);
    if (!target || map->movementBlocked)
        return;

    squad->field30 = 0;
    int i;
    for (i = 0; i < squad->members.count; ++i) {
        SquadMember *unit = static_cast<SquadMember *>(List_At(&squad->members, i));
        if (!unit)
            Game_Assert(521, targetUnitFile, targetUnitCondition);
        int skip = 0;
        int tileY = unit->y / 8;
        int targetX = targetCoordinate(target, 0x44);
        if (unit->x / 8 == targetX && targetCoordinate(target, 0x46) == tileY)
            skip = 1;
        int order = unit->order;
        if (order == 14) skip = 1;
        if (order == 13) skip = 1;
        if (!(unit->flags & 2)) skip = 1;
        if (!skip && order == 2) {
            tileY = unit->destinationY / 8;
            if (unit->destinationX / 8 == targetX &&
                targetCoordinate(target, 0x46) == tileY)
                skip = 1;
        }
        field1f4(unit) = 0;
        unit->travelEstimate = 0;
        if (!skip) {
            int randomX = Random_NextLevelSeeded(8);
            int x = randomX + targetCoordinate(target, 0x44) * 8;
            int randomY = Random_NextLevelSeeded(8);
            int y = randomY + targetCoordinate(target, 0x46) * 8;
            if (x < 1) x = 1;
            if (y < 1) y = 1;
            if (x >= g_mapWidth) x = g_mapWidth - 1;
            if (y >= g_mapHeight) y = g_mapHeight - 1;
            unsigned char speed = unit->type->speed;
            if (!speed) {
                g_reportFile = targetSpeedFile;
                g_reportLine = 596;
                Game_Report(1, targetSpeedFormat,
                    unit->type->symbol, unit->id);
                unit->travelEstimate = 0;
            } else {
                unsigned distance = Line_HypotenuseAt(abs(x - unit->x), abs(y - unit->y),
                    targetDistanceFile, 604);
                unit->travelEstimate = distance / speed;
            }
            if (squad->field30 < unit->travelEstimate)
                squad->field30 = unit->travelEstimate;
            g_reportFile = targetMoveFile;
            g_reportLine = 612;
            Game_Report(256, targetMoveFormat, unit->id, x, y);
            Unit_MoveTo(unit, x, y);
        } else {
            unit->travelEstimate = 0;
        }
    }
    for (i = 0; i < squad->members.count; ++i) {
        SquadMember *unit = static_cast<SquadMember *>(List_At(&squad->members, i));
        int estimate = unit->travelEstimate;
        if (estimate)
            Unit_RequestDelay(unit, squad->field30 - estimate);
    }
}
