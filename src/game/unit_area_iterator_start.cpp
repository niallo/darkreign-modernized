// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x6b820, 0x6b95e) (318 bytes).
// Iterate.c: UnitAreaIterator_Start (mode == IT_MAPGRIDUNIT == 3).
// Queue symbol: @UnitAreaIterator_Start@32 (provisional aliases:
// @A3070RectIterator_Start@32, @iterator_begin@32, @provisional_06b820@32,
// provisional_sub_6b820).

#include "unit_area_providers.h"

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
}

extern "C" void __fastcall UnitAreaIterator_Start(
    UnitAreaIterator *iterator,
    int team,
    int relationshipMask,
    int movementType,
    int minX,
    int minY,
    int maxX,
    int maxY) {
    if (minX < 0)
        minX = 0;
    if (maxX >= g_mapWidth)
        maxX = g_mapWidth - 1;
    if (minY < 0)
        minY = 0;
    if (maxY >= g_mapHeight)
        maxY = g_mapHeight - 1;

    if (maxX < minX || maxY < minY) {
        iterator->current = 0;
        return;
    }

    iterator->mode = 3;
    iterator->team = team;
    iterator->relationshipMask = relationshipMask;
    iterator->movementType = movementType;

    int firstColumn = minX / 16;
    iterator->firstColumn = firstColumn;
    int firstRow = minY / 16;
    iterator->firstRow = firstRow;
    iterator->lastColumn = maxX / 16;
    iterator->lastRow = maxY / 16;

    iterator->minX = minX;
    iterator->minY = minY;
    iterator->maxX = maxX;
    iterator->maxY = maxY;

    if (relationshipMask) {
        iterator->currentTeam = 0;
        while (!(relationshipMask & g_teamData[team].relationships[iterator->currentTeam])) {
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
    UnitAreaIterator_SeekFirst(iterator);
}
