// Reconstruction of UnitAct_CountThreatsAndSelectTarget from Unitact.c
// Target: GOG 2.1.0.46 decoded DKREIGN.EXE [0xa3580, 0xa378f), 527 bytes.
// Provisional symbol provenance: @provisional_sub_a3580@16.

#include "unit_area_providers.h"
#include "unit_type.h"
#include "retail_strings.h"
#include <stdlib.h>

extern "C" {
extern const char retail_source_path_001f6714[];

int __fastcall Team_GetRelationship(int first, int second);
int __fastcall MapTile_IsVisible(int x, int y, int team);
int __fastcall Line_HypotenuseAt(int dx, int dy, const char *file, int line);
}

extern "C" int __fastcall UnitAct_CountThreatsAndSelectTarget(
    Unit *unit,
    int x,
    int y,
    ProjectileTarget *outTarget)
{
    int threatCount = 0;
    int team;
    int savedY;
    int savedX;
    int bestDist;
    int minX;
    int minY;
    int maxX;
    int maxY;
    ProjectileTarget candidateTarget;
    ProjectileTarget selfTarget;
    UnitAreaIterator iterator;

    savedX = unit->x;
    savedY = unit->y;
    unit->x = x;
    unit->y = y;
    Target_InitFromEntity(&selfTarget, 2, unit, 0, -1, -1);

    int seeingRange = unit->type->seeingRange;
    minX = savedX - seeingRange;
    minY = savedY - seeingRange;
    maxX = savedX + seeingRange;
    maxY = savedY + seeingRange;
    bestDist = (seeingRange + 1) * 100;

    Target_Clear(outTarget);

    for (team = 0; team < 9; team++) {
        if (unit->teamIndex == team) {
            continue;
        }

        UnitAreaIterator_Start(&iterator, team, 0, 6, minX, minY, maxX, maxY);

        MapgridUnit *entry;
        while ((entry = UnitAreaIterator_Next(&iterator)) != 0) {
            Unit *candidate = &entry->base;

            if (Team_GetRelationship(
                    unit->teamIndex,
                    candidate->displayTeamForViewer[unit->teamIndex]) != 1) {
                continue;
            }

            if (candidate->specialMode == 3 && candidate->order == 0) {
                continue;
            }

            if (!MapTile_IsVisible(candidate->x, candidate->y, unit->teamIndex)) {
                continue;
            }

            if (unit->specialMode == 3) {
                threatCount++;
                continue;
            }

            Target_InitFromEntity(&candidateTarget, 2, candidate, 0, -1, -1);

            if (UnitAct_CanEngageTarget(candidate, &selfTarget) &&
                !Unit_CheckShotCandidateDefault(candidate, &selfTarget)) {
                threatCount++;
            }

            if (!UnitAct_CanEngageTarget(unit, &candidateTarget)) {
                continue;
            }

            if ((!Unit_CheckShotCandidateDefault(unit, &candidateTarget) &&
                 unit->destinationX == 1) ||
                unit->destinationX == 2) {
                int distance = Line_HypotenuseAt(
                    abs(x - candidate->x),
                    abs(y - candidate->y),
                    DR_STR(retail_source_path_001f6714, "D:\\Dev\\Projects\\DarkReign\\Unitact.c"),
                    3821);

                if (distance < bestDist) {
                    bestDist = distance;
                    Target_InitFromEntity(outTarget, 2, candidate, 0, -1, -1);
                }
            }
        }
    }

    unit->x = savedX;
    unit->y = savedY;
    return threatCount;
}
