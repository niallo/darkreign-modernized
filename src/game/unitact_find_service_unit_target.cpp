// Independent reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0xa3230, 0xa33d9).
// Source clue: D:\Dev\Projects\DarkReign\Unitact.c (line 3605 / 0xe15; legacy provisional_sub_a3230).
// Searches allied units within seeingRange for a damaged or infected service target.
#include <stdlib.h>

#include "projectile.h"
#include "retail_strings.h"
#include "unit_area_iterator.h"
#include "unit_type.h"

extern "C" {
int __fastcall Team_GetRelationship(int first, int second);
int __fastcall provisional_sub_64100(BuildId *reference);
int __fastcall Line_HypotenuseAt(int dx, int dy, const char *file, int line);
extern const char unitactFile_a3230[];
}

extern "C" ProjectileTarget *__fastcall Unitact_FindServiceUnitTarget(
    Unit *unit, ProjectileTarget *outTarget) {
    int seeingRange = unit->type->seeingRange;
    int maxDistance = seeingRange * 100;
    int bestDistance = maxDistance;
    int unitX = unit->x;
    int unitY = unit->y;
    int minX = unitX - seeingRange;
    int minY = unitY - seeingRange;
    int maxX = unitX + seeingRange;
    int maxY = unitY + seeingRange;
    Unit *bestUnit;
    UnitAreaIterator iterator;

    for (int team = 0; team < 9; ++team) {
        UnitAreaIterator_Start(&iterator, team, 0, 6, minX, minY, maxX, maxY);
        MapgridUnit *candidate;
        while ((candidate = UnitAreaIterator_Next(&iterator)) != 0) {
            if (Team_GetRelationship(
                    unit->teamIndex,
                    candidate->base.displayTeamForViewer[unit->teamIndex]) == 4 &&
                candidate->base.specialMode != 3 &&
                &candidate->base != unit &&
                (candidate->base.health < candidate->base.type->maxHealth ||
                 candidate->base.infectionState) &&
                !provisional_sub_64100(&candidate->base.destinationBuilding)) {
                Target_InitFromEntity(outTarget, 2, &candidate->base, 0, 0, 0);
                if (UnitAct_CanEngageTarget(unit, outTarget)) {
                    if (!Unit_CheckShotCandidateDefault(unit, outTarget))
                        return outTarget;
                    int distance = Line_HypotenuseAt(
                        abs(unitX - candidate->base.x),
                        abs(unitY - candidate->base.y),
                        DR_STR(unitactFile_a3230, "D:\\Dev\\Projects\\DarkReign\\Unitact.c"),
                        3605);
                    if (bestDistance > distance) {
                        bestDistance = distance;
                        bestUnit = &candidate->base;
                    }
                }
            }
        }
    }

    if (maxDistance != bestDistance && unit->activeTenacity) {
        Target_InitFromEntity(outTarget, 2, bestUnit, 0, 0, 0);
        return outTarget;
    }

    return 0;
}
