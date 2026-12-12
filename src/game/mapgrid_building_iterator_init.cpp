#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE RVA 0x6bbc0, formerly
// provisional_Direct_call_target_routine_at_0x6bbc0. Semantic names inferred.
#include "team_data.h"

struct Building;
// First 0x3c bytes agree with src/mapgrid_building_next.cpp. The extra word
// at 0x3c is written on invalid bounds only; its consumer/name is unknown.
struct BuildingGridIterator {
    int mode;
    int firstColumn, firstRow, lastColumn, lastRow;
    int minX, minY, maxX, maxY;
    int team, relationshipMask, currentTeam, column, row;
    Building *current;
    int invalidBoundsState;
};
DR_I386_SIZE_CHECK(TeamDataSizeCheck, sizeof(TeamData) == 0x274);
DR_I386_SIZE_CHECK(IteratorSizeCheck, sizeof(BuildingGridIterator) == 0x40);
extern "C" {
extern int g_mapWidth, g_mapHeight;
// Proposed binding: RVA 0x6bd00; ECX receiver, no stack arguments, plain RET.
void __fastcall MapgridBuildingIterator_SeekFirst(BuildingGridIterator *iterator);
}

extern "C" void __fastcall MapgridBuildingIterator_Init(
    BuildingGridIterator *iterator, int team, int relationshipMask,
    int minX, int minY, int maxX, int maxY)
{
    if (minX < 0) minX = 0;
    if (maxX >= g_mapWidth) maxX = g_mapWidth - 1;
    if (minY < 0) minY = 0;
    if (maxY >= g_mapHeight) maxY = g_mapHeight - 1;
    if (maxX < minX || maxY < minY) {
        iterator->invalidBoundsState = 0;
        return;
    }
    iterator->mode = 4;
    iterator->team = team;
    iterator->relationshipMask = relationshipMask;
    int firstColumn = minX / 16;
    int firstRow = minY / 16;
    iterator->firstColumn = firstColumn;
    iterator->firstRow = firstRow;
    iterator->lastColumn = maxX / 16;
    iterator->lastRow = maxY / 16;
    iterator->minX = minX;
    iterator->maxX = maxX;
    iterator->minY = minY;
    iterator->maxY = maxY;
    if (relationshipMask) {
        iterator->currentTeam = 0;
        const int *relationship = g_teamData[team].relationships;
        while (!(relationshipMask & *relationship)) {
            ++relationship;
            if (++iterator->currentTeam == 9) {
                iterator->current = 0;
                return;
            }
        }
    } else {
        iterator->currentTeam = team;
    }
    iterator->column = firstColumn;
    iterator->row = firstRow;
    MapgridBuildingIterator_SeekFirst(iterator);
}
