// Reconstruction of Unitact_FindDamagedAllyTarget from Unitact.c
// Target: GOG 2.1.0.46 decoded DKREIGN.EXE [0xa3070, 0xa3222), 434 bytes.
// Provisional symbol provenance: @provisional_sub_a3070@8.

#include "unit_area_iterator.h"
#include "unit_type.h"
#include "projectile.h"
#include "retail_strings.h"
#include <stdlib.h>

extern "C" {
extern const char retail_source_path_001f66a8[];

int __fastcall Team_GetRelationship(int first, int second);
int __fastcall provisional_sub_64100(BuildId *reference);
int __fastcall Line_HypotenuseAt(int dx, int dy, const char *file, int line);
}

extern "C" ProjectileTarget *__fastcall Unitact_FindDamagedAllyTarget(
    Unit *unit,
    ProjectileTarget *target)
{
    int seeingRange = unit->type->seeingRange;
    int maxDist = seeingRange * 100;
    int bestDist = maxDist;
    Unit *bestUnit;
    int x = unit->x;
    int y = unit->y;
    int minX = x - seeingRange;
    int minY = y - seeingRange;
    int maxX = x + seeingRange;
    int maxY = y + seeingRange;
    UnitAreaIterator iterator;

    for (int team = 0; team < 9; team++) {
        UnitAreaIterator_Start(&iterator, team, 0, 6, minX, minY, maxX, maxY);

        MapgridUnit *entry;
        while ((entry = UnitAreaIterator_Next(&iterator)) != 0) {
            Unit *candidate = &entry->base;

            if (Team_GetRelationship(
                    unit->teamIndex,
                    candidate->displayTeamForViewer[unit->teamIndex]) != 4) {
                continue;
            }

            if (candidate->specialMode == 3 && candidate->order == 0) {
                continue;
            }

            if (unit == candidate) {
                continue;
            }

            if (candidate->health >= candidate->type->maxHealth / 3) {
                continue;
            }

            if (provisional_sub_64100(&candidate->destinationBuilding)) {
                continue;
            }

            Target_InitFromEntity(target, 2, candidate, 0, 0, 0);

            if (!UnitAct_CanEngageTarget(unit, target)) {
                continue;
            }

            if (!Unit_CheckShotCandidateDefault(unit, target)) {
                return target;
            }

            int distance = Line_HypotenuseAt(
                abs(x - candidate->x),
                abs(y - candidate->y),
                DR_STR(retail_source_path_001f66a8, "D:\\Dev\\Projects\\DarkReign\\Unitact.c"),
                3522);

            if (distance < bestDist) {
                bestDist = distance;
                bestUnit = candidate;
            }
        }
    }

    if (bestDist != maxDist && unit->activeTenacity) {
        Target_InitFromEntity(target, 2, bestUnit, 0, 0, 0);
        return target;
    }

    return 0;
}
