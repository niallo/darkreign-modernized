// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// RVA [0x79240, 0x79415) (469 bytes), symbol @AiTeam_UpdateResourceRating@12,
// provisional queue symbol @routine_79240@12, source unit Ai_team.c.

#include "ai_resource.h"

extern "C" void __fastcall AiTeam_UpdateResourceRating(
    AiResourceContext *context,
    AiResourceTeam *team,
    AiResourceSite *site) {
    int gridCellSize = context->gridCellSize;
    int row = site->y / gridCellSize;
    int col = site->x / gridCellSize;
    AiResourceCell *cell = team->grid[row][col];

    cell->resourceVisitCount++;

    if (cell->friendlyWeightBits <= 0 &&
        (int)(cell->enemyUnitCount * g_aiResourceEnemyScale) >= cell->friendlyUnitCount) {
        site->teamState[team->number].available = 0;
    } else {
        site->teamState[team->number].available = 1;

        SquadMember *occupant = Unit_AtTile(1, site->x, site->y);
        if (occupant != 0 &&
            g_teamData[team->number].relationships[occupant->teamIndex] == 1) {
            UnitAreaIterator iterator;
            MapgridUnit *defender;

            cell->resourceVisitCount += 10;
            UnitAreaIterator_Start(
                &iterator,
                team->number,
                0,
                6,
                occupant->x - 8,
                occupant->y - 8,
                occupant->x + 8,
                occupant->y + 8);
            while ((defender = UnitAreaIterator_Next(&iterator)) != 0) {
                UnitAct_RespondToAttack(defender, occupant, 0);
            }
        }
    }

    site->teamState[team->number].rating = (int)(
        (float)(cell->strategicWeight * team->profile->strategicWeightScale)
        - team->baseDistance[row][col] * team->profile->distanceWeight
        - team->profile->scoreWeightScale * cell->score
        - cell->product * team->profile->productWeight
        + team->profile->friendlyWeightScale * cell->friendlyWeight);

    site->teamState[team->number].rating = (int)(
        (float)cell->friendlyUnitCount
        - team->baseDistance[row][col]
        - cell->enemyUnitCount
        - cell->score
        + cell->friendlyWeight);

    if (team->coverage[row][col] == 0) {
        site->teamState[team->number].rating = -1000000000;
    }
}
