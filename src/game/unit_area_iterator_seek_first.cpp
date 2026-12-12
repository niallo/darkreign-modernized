// LP64 override for src/unit_area_iterator_seek_first.cpp (UnitAreaIterator_SeekFirst).
// Uses LP64 MapgridCell stride (4096 bytes, matching port/overrides/mapgrid_add_unit_cell.cpp)
// and LP64 mapgrid unit link offset (752 = next, 760 = previous).

#include "unit_area_providers.h"

struct Lp64MapgridLinks {
    SquadMember *next;
    SquadMember *previous;
};

struct Lp64MapgridCell {
    int counts[9];
    int buildingCounts[9];
    SquadMember *heads[9];
    void *buildingHeads[9];
    void *overviewHead;
    void *overlayHead;
    SquadMember *classes[9][16];
    unsigned char padTail[4096 - 72 - 72 - 72 - 16 - 9 * 16 * 8];
};

static_assert(sizeof(Lp64MapgridCell) == 4096, "MapgridCell LP64 stride");

extern "C" {
extern unsigned char **g_mapgridRows;
}

static inline int unitAreaRelationship(int team, int other) {
    return g_teamData[team].relationships[other];
}

static inline MapgridUnit *unitAreaCellHead(int row, int column, int team) {
    Lp64MapgridCell *cell = reinterpret_cast<Lp64MapgridCell *>(g_mapgridRows[row]) + column;
    return reinterpret_cast<MapgridUnit *>(cell->heads[team]);
}

static inline MapgridUnit *unitAreaNextInCell(MapgridUnit *unit) {
    Lp64MapgridLinks *links = reinterpret_cast<Lp64MapgridLinks *>(
        reinterpret_cast<char *>(unit) + 752);
    return reinterpret_cast<MapgridUnit *>(links->next);
}

extern "C" void __fastcall UnitAreaIterator_SeekFirst(UnitAreaIterator *i) {
    i->current = unitAreaCellHead(i->row, i->column, i->currentTeam);
    for (;;) {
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
                            return;
                        }
                    }
                }
            } while (i->relationshipMask &&
                     !(unitAreaRelationship(i->team, i->currentTeam) & i->relationshipMask));
            i->current = unitAreaCellHead(i->row, i->column, i->currentTeam);
        }

        int x = i->current->base.x;
        if (x >= i->minX && x <= i->maxX) {
            int y = i->current->base.y;
            if (y >= i->minY && y <= i->maxY &&
                (i->movementType == 6 || i->current->base.field08 == i->movementType)) {
                return;
            }
        }
        i->current = unitAreaNextInCell(i->current);
    }
}
