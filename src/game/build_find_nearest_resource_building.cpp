#include "state_views.h"
// LP64 override for src/build_find_nearest_resource_building.cpp (provisional_sub_c91e0).
// Uses canonical LP64 Building and BuildingType layouts.

#include "building_full.h"
#include "retail_strings.h"
#include <stdlib.h>

struct BuildTeamIterator {
    unsigned storage[16];
};

extern "C" {

extern const char retail_source_path_001fb380[];
extern const char retail_source_path_001fb3a4[];
extern unsigned char g_buildingStateCanInteract[20][14];

void __fastcall BuildTeamIterator_Start(BuildTeamIterator *iterator, int team, int relationshipMask);
Building *__fastcall BuildTeamIterator_Next(BuildTeamIterator *iterator);
int __fastcall Fog_IsTileRectVisible(int x0, int y0, int x1, int y1, int team);
int __fastcall Line_HypotenuseAt(int dx, int dy, const char *file, int line);

Building *__fastcall Build_FindNearestResourceBuilding(
    BuildingType *targetType,
    int team,
    unsigned char searchNeutral,
    int resourceIndex,
    int originTileX,
    int originTileY)
{
    BuildTeamIterator iterator;
    Building *bestBuilding = 0;
    int firstMatch = 1;
    int bestDistance = 0;

    if (searchNeutral) {
        for (int neutralTeam = 8; neutralTeam < 9; ++neutralTeam) {
            BuildTeamIterator_Start(&iterator, neutralTeam, 0);
            for (;;) {
                Building *building = BuildTeamIterator_Next(&iterator);
                if (!building)
                    break;
                if (building->type == targetType &&
                    Fog_IsTileRectVisible(building->tileX,
                            building->tileY,
                            building->tileX + building->type->width,
                            building->tileY + building->type->height,
                            team)) {
                    int distance = Line_HypotenuseAt(
                        abs(originTileX - (building->tileX - building->type->assocOffsetX)),
                        abs(originTileY - (building->tileY - building->type->assocOffsetY)),
                        DR_STR(retail_source_path_001fb380, "D:\\Dev\\Projects\\DarkReign\\Build.c"),
                        3580);
                    if (firstMatch || distance < bestDistance) {
                        firstMatch = 0;
                        bestBuilding = building;
                        bestDistance = distance;
                    }
                }
            }
        }
    } else {
        BuildTeamIterator_Start(&iterator, team, 0);
        for (;;) {
            Building *building = BuildTeamIterator_Next(&iterator);
            if (!building)
                break;
            int maximum = building->type->resources[resourceIndex].unknown08[0];
            int allowOverflow = building->type->resources[resourceIndex].unknown08[1];
            if (building->type == targetType &&
                g_buildingStateCanInteract[0][building->state] &&
                (building->resources[resourceIndex].amount < maximum || allowOverflow) &&
                Fog_IsTileRectVisible(building->tileX,
                        building->tileY,
                        building->tileX + building->type->width,
                        building->tileY + building->type->height,
                        team)) {
                int distance = Line_HypotenuseAt(
                    abs(originTileX - (building->tileX - building->type->assocOffsetX)),
                    abs(originTileY - (building->tileY - building->type->assocOffsetY)),
                    DR_STR(retail_source_path_001fb3a4, "D:\\Dev\\Projects\\DarkReign\\Build.c"),
                    3622);
                if (firstMatch || distance < bestDistance) {
                    firstMatch = 0;
                    bestBuilding = building;
                    bestDistance = distance;
                }
            }
        }
    }

    return bestBuilding;
}

} // extern "C"
