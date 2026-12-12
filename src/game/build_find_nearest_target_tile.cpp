// LP64 override for src/build_find_nearest_target_tile.cpp (Build_FindNearestTargetTile / 0xcba00).
// Uses canonical LP64 Building / BuildingType from building_full.h (attachedUnits @ 48, tileX/tileY @ 184/188).
#include "building_full.h"
#include "retail_strings.h"
#include "unit.h"
#include "unit_id.h"
#include "unit_type.h"

#define ABS_DIFF(a, b) (((a) - (b)) >= 0 ? ((a) - (b)) : ((b) - (a)))

extern "C" {
extern const char retail_source_path_001fb76c[];
extern const char retail_source_path_001fb794[];
extern const char g_buildFindTargetUnitAssertCond[];
extern const char g_buildFindTargetBuildingAssertCond[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall MapTile_IsVisible(int x, int y, int team);
int __fastcall Build_FindNearestFootprintTile(
    BuildingType *definition,
    int buildingTileX,
    int buildingTileY,
    SquadMember *unit,
    int fromTileX,
    int fromTileY,
    int searchFlag,
    int team,
    int *outX,
    int *outY);

int __fastcall Build_FindNearestTargetTile(
    Building *building,
    SquadMember *unit,
    int *outX,
    int *outY)
{
    SquadMember *bestAttached = 0;
    int bestDistSq = 0x7fffffff;
    int i;
    SquadMember *attachedUnit;

    if (!unit) {
        DR_ASSERT_FILE_AT(
            5206,
            retail_source_path_001fb76c,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildFindTargetUnitAssertCond,
            "u");
    }
    if (!building) {
        DR_ASSERT_FILE_AT(
            5207,
            retail_source_path_001fb794,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildFindTargetBuildingAssertCond,
            "b");
    }

    for (i = 0; i < 4; ++i) {
        attachedUnit = UnitId_GetUnit(&building->attachedUnits[i]);
        if (attachedUnit) {
            if (MapTile_IsVisible(attachedUnit->x, attachedUnit->y, unit->teamIndex) ||
                (!(unit->flags & 0x40) &&
                 unit->type->seeingRange >= ABS_DIFF(unit->x, attachedUnit->x) &&
                 unit->type->seeingRange >= ABS_DIFF(unit->y, attachedUnit->y))) {
                int dx = attachedUnit->x - unit->x;
                int dy = attachedUnit->y - unit->y;
                int distSq = dx * dx + dy * dy;
                if (distSq < bestDistSq) {
                    bestAttached = attachedUnit;
                    bestDistSq = distSq;
                }
            }
        }
    }

    if (bestAttached) {
        *outX = bestAttached->x;
        *outY = bestAttached->y;
        return 1;
    }

    return Build_FindNearestFootprintTile(
        building->type,
        building->tileX,
        building->tileY,
        0,
        unit->x,
        unit->y,
        0,
        (unit->flags & 0x40) ? (int)unit->teamIndex : -1,
        outX,
        outY);
}
}
