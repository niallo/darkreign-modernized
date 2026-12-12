// Independent reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA 0xc9130..0xc91d1 (161 bytes).
// Provisional symbol: provisional_sub_c9130 (Build.c, line 3517).
// Semantic symbol: Build_FindNearestBuildingOfType (@Build_FindNearestBuildingOfType@16).
// Iterates a team's buildings and returns the one matching targetType whose adjusted center
// is closest to (originTileX, originTileY) according to Line_HypotenuseAt.

#include "retail_strings.h"
#include <stdlib.h>

struct BuildTeamIterator {
    unsigned storage[16];
};

struct BuildingDefinition {
    unsigned char reserved00[0x22c];
    signed int centerOffsetX : 4;
    signed int centerOffsetY : 4;
    signed int centerPadding : 24;
};

struct Building {
    BuildingDefinition *definition;
    unsigned char reserved04[0x6c];
    int tileX;
    int tileY;
};

extern "C" {

extern const char retail_source_path_001fb35c[];

void __fastcall BuildTeamIterator_Start(BuildTeamIterator *iterator, int team, int relationshipMask);
Building *__fastcall BuildTeamIterator_Next(BuildTeamIterator *iterator);
int __fastcall Line_HypotenuseAt(int dx, int dy, const char *file, int line);

Building *__fastcall Build_FindNearestBuildingOfType(
    BuildingDefinition *targetType,
    int team,
    int originTileX,
    int originTileY)
{
    BuildTeamIterator iterator;
    Building *building;
    Building *bestBuilding;
    int firstMatch = 1;
    int bestDistance;

    BuildTeamIterator_Start(&iterator, team, 0);
    bestBuilding = 0;
    for (;;) {
        building = BuildTeamIterator_Next(&iterator);
        if (!building)
            break;
        if (building->definition != targetType)
            continue;
        {
            int distance = Line_HypotenuseAt(
                abs(originTileX - (building->tileX - building->definition->centerOffsetX)),
                abs(originTileY - (building->tileY - building->definition->centerOffsetY)),
                DR_STR(retail_source_path_001fb35c, "D:\\Dev\\Projects\\DarkReign\\Build.c"),
                3517);
            if (firstMatch || distance < bestDistance) {
                firstMatch = 0;
                bestBuilding = building;
                bestDistance = distance;
            }
        }
    }

    return bestBuilding;
}

}
