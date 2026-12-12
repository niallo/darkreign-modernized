// LP64 override for src/mapgrid_building_next.cpp (MapgridBuildingIterator_Next).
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
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_gridBuildingIteratorCondition[];
extern const char retail_source_path_001e59c0[];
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

extern "C" Building *__fastcall MapgridBuildingIterator_Next(BuildingGridIterator *i) {
    if (i->mode != 4)
        Game_Assert(595, retail_source_path_001e59c0, g_gridBuildingIteratorCondition);
    Building *result = i->current;
    if (!result)
        return 0;

    int x;
    do {
        i->current = i->current->mapgridNext;
        while (!i->current) {
            do {
                if (++i->currentTeam >= 9 || !i->relationshipMask) {
                    if (!i->relationshipMask)
                        i->currentTeam = i->team;
                    else
                        i->currentTeam = 0;
                    if (++i->column > i->lastColumn) {
                        ++i->row;
                        i->column = i->firstColumn;
                        if (i->row > i->lastRow) {
                            i->current = 0;
                            return result;
                        }
                    }
                }
            } while (i->relationshipMask && !(relationship(i->team, i->currentTeam) & i->relationshipMask));
            i->current = head(i->row, i->column, i->currentTeam);
        }
        x = i->current->tileX;
    } while (x < i->minX || x > i->maxX ||
             i->current->tileY < i->minY || i->current->tileY > i->maxY);
    return result;
}
