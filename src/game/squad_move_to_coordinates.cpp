// LP64 override for src/squad_move_to_coordinates.cpp (Squad_MoveToCoordinates).
// Fixes StrategyMap::movementBlocked offset from i386 0x30 (48) to LP64 84 (9*8 + 12).

#include "squad.h"
#include "unit.h"
#include "unit_type.h"
#include "game_report.h"
#include <stdlib.h>

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
unsigned __fastcall Line_HypotenuseAt(int x, int y, const char *file, int line);
extern int g_mapWidth;
extern int g_mapHeight;
void __fastcall Unit_RequestDelay(SquadMember *unit, unsigned delay);
void __fastcall Unit_MoveTo(SquadMember *unit, int x, int y);
}

struct StrategyMap {
    unsigned char unknown00[84]; // LP64: 9*8 (teams) + rows(4) + cols(4) + cellSize(4) = 84
    int movementBlocked;
};

extern "C" {
extern const char g_coordinatesSquadCondition[] = "the_squad";
extern const char g_coordinatesSquadFile[] = "D:\\Dev\\Projects\\DarkReign\\squad.cpp";
extern const char g_coordinatesUnitCondition[] = "the_unit";
extern const char g_coordinatesUnitFile[] = "D:\\Dev\\Projects\\DarkReign\\squad.cpp";
extern const char g_coordinatesHypotenuseFile[] = "D:\\Dev\\Projects\\DarkReign\\squad.cpp";
extern const char g_coordinatesReportFile[] = "D:\\Dev\\Projects\\DarkReign\\squad.cpp";
extern const char g_coordinatesReportFormat[] = "Moving unit %d to (%d, %d)";
}

static inline int isServiceOrder(int order) {
    return (order == 14 || order == 13) ? 1 : 0;
}

extern "C" void __fastcall Squad_MoveToCoordinates(StrategyMap *map, Squad *squad, int x, int y) {
    if (!squad)
        Game_Assert(390, g_coordinatesSquadFile, g_coordinatesSquadCondition);
    if (map->movementBlocked)
        return;

    squad->field30 = 0;
    int i;
    for (i = 0; i < squad->members.count; ++i) {
        SquadMember *unit = static_cast<SquadMember *>(List_At(&squad->members, i));
        if (!unit)
            Game_Assert(411, g_coordinatesUnitFile, g_coordinatesUnitCondition);
        if (isServiceOrder(unit->order))
            continue;

        if (x < 1) x = 1;
        if (y < 1) y = 1;
        if (x >= g_mapWidth) x = g_mapWidth - 1;
        if (y >= g_mapHeight) y = g_mapHeight - 1;
        unsigned distance = Line_HypotenuseAt(abs(x - unit->x), abs(y - unit->y), g_coordinatesHypotenuseFile, 443);
        unit->travelEstimate = (unit->type->speed > 0) ? (distance / unit->type->speed) : distance;
        if (squad->field30 < unit->travelEstimate)
            squad->field30 = unit->travelEstimate;
        g_reportFile = g_coordinatesReportFile;
        g_reportLine = 450;
        Game_Report(256, g_coordinatesReportFormat, unit->id, x, y);
        Unit_MoveTo(unit, x, y);
    }

    for (i = 0; i < squad->members.count; ++i) {
        SquadMember *unit = static_cast<SquadMember *>(List_At(&squad->members, i));
        Unit_RequestDelay(unit, squad->field30 - unit->travelEstimate);
    }
}
