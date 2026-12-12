// LP64 override for src/mapgrid_building_iterator_seek_first.cpp (MapgridBuildingIterator_SeekFirst).
// Uses 4096B MapgridCell stride (buildingHeads @ 144) and canonical Building from building_full.h.
#include "building_full.h"
#include "team_data.h"

struct BuildingGridIterator {
    int mode;
    int firstColumn, firstRow, lastColumn, lastRow;
    int minX, minY, maxX, maxY;
    int team, relationshipMask, currentTeam, column, row;
    Building *current;
};

struct MapgridBuildingCell {
    int unitCounts[9];
    int buildingCounts[9];
    void *unitHeads[9];
    Building *buildingHeads[9];
};

extern "C" {
extern unsigned char **g_mapgridRows;
}

static inline int relationship(int team, int other) {
    return g_teamData[team].relationships[other];
}

static inline Building *head(int row, int column, int team) {
    const unsigned char *cellPtr = g_mapgridRows[row] + static_cast<size_t>(column) * 4096u;
    const MapgridBuildingCell *cell = reinterpret_cast<const MapgridBuildingCell *>(cellPtr);
    return cell->buildingHeads[team];
}

extern "C" void __fastcall MapgridBuildingIterator_SeekFirst(BuildingGridIterator *iterator) {
    iterator->current = head(iterator->row, iterator->column, iterator->currentTeam);
    for (;;) {
        while (!iterator->current) {
            do {
                if (++iterator->currentTeam >= 9 || !iterator->relationshipMask) {
                    if (!iterator->relationshipMask)
                        iterator->currentTeam = iterator->team;
                    else
                        iterator->currentTeam = 0;
                    if (++iterator->column > iterator->lastColumn) {
                        ++iterator->row;
                        iterator->column = iterator->firstColumn;
                        if (iterator->row > iterator->lastRow) {
                            iterator->current = 0;
                            return;
                        }
                    }
                }
            } while (iterator->relationshipMask &&
                     !(relationship(iterator->team, iterator->currentTeam) & iterator->relationshipMask));
            iterator->current = head(iterator->row, iterator->column, iterator->currentTeam);
        }
        int x = iterator->current->tileX;
        if (x >= iterator->minX && x <= iterator->maxX &&
            iterator->current->tileY >= iterator->minY && iterator->current->tileY <= iterator->maxY)
            return;
        iterator->current = iterator->current->mapgridNext;
    }
}
