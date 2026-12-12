// LP64 override for src/team_eval_threat_area.cpp (Build_HasNonAlliedBuildingInRadius).
// Uses canonical Building / BuildingType (building_full.h) and 4096-byte LP64 MapgridCell.
#include "building_full.h"

struct MapgridCell {
    int unitCounts[9];
    int buildingCounts[9];
    void *unitHeads[9];
    Building *buildingHeads[9];
    unsigned char padTail[4096 - 72 - 72 - 72];
};

extern "C" {
extern MapgridCell **g_mapgridRows;
extern int g_mapgridWidth;
extern int g_mapgridHeight;
extern int g_mapgridMaxFootprintWidth;
extern int g_mapgridMaxFootprintHeight;

int __fastcall Team_GetMutualRelationship(int first, int second);
}

#define MAPGRID_MAX(a, b) ((a) > (b) ? (a) : (b))
#define MAPGRID_MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAPGRID_DIST(a, b) (((a) - (b)) >= 0 ? ((a) - (b)) : ((b) - (a)))

extern "C" int __fastcall Build_HasNonAlliedBuildingInRadius(
    int team,
    BuildingType *buildingType,
    int tileX,
    int tileY,
    int unusedArg) {
    (void)unusedArg;

    int exclusionRadius = buildingType->forbiddenRange;
    int gridX, gridY;
    int minGridX = (tileX - exclusionRadius - g_mapgridMaxFootprintWidth) / 16;
    minGridX = MAPGRID_MAX(minGridX, 0);

    int maxGridX = (tileX + exclusionRadius) / 16 + 1;
    maxGridX = MAPGRID_MIN(maxGridX, g_mapgridWidth);

    int maxGridY = (tileY + exclusionRadius) / 16 + 1;
    maxGridY = MAPGRID_MIN(maxGridY, g_mapgridHeight);

    int minGridY = (tileY - exclusionRadius - g_mapgridMaxFootprintHeight) / 16;
    minGridY = MAPGRID_MAX(minGridY, 0);

    for (gridY = minGridY; gridY < maxGridY; ++gridY) {
        for (gridX = minGridX; gridX < maxGridX; ++gridX) {
            for (int otherTeam = 0; otherTeam < 8; ++otherTeam) {
                if (Team_GetMutualRelationship(team, otherTeam) != 4) {
                    MapgridCell *cell = &g_mapgridRows[gridY][gridX];
                    Building *building = cell->buildingHeads[otherTeam];
                    while (building) {
                        if (!(building->type->flags & 4)) {
                            if (MAPGRID_DIST(tileX, building->tileX + building->type->width / 2) <=
                                    exclusionRadius &&
                                MAPGRID_DIST(tileY, building->tileY + building->type->height / 2) <=
                                    exclusionRadius) {
                                return 1;
                            }
                        }
                        building = building->mapgridNext;
                    }
                }
            }
        }
    }

    return 0;
}
