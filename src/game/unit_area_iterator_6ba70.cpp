// LP64 override for src/unit_area_iterator_6ba70.cpp (UnitAreaIterator_Next).
// Uses LP64 MapgridCell stride (4096 bytes, matching port/overrides/mapgrid_add_unit_cell.cpp)
// and LP64 mapgrid unit link offset (752 = next, 760 = previous).

#include "retail_strings.h"
#include "team_data.h"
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
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_gridUnitIteratorCondition[];
extern const char retail_source_path_001e597c[];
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

extern "C" MapgridUnit *__fastcall UnitAreaIterator_Next(UnitAreaIterator *i) {
    if (i->mode != 3) {
        DR_ASSERT_FILE_AT(
            388,
            retail_source_path_001e597c,
            "D:\\Dev\\Projects\\DarkReign\\Iterate.c",
            g_gridUnitIteratorCondition,
            "i->mode == IT_MAPGRIDUNIT");
    }
    MapgridUnit *result = i->current;
    if (!result)
        return 0;

    int x;
    do {
        i->current = unitAreaNextInCell(i->current);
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
            } while (i->relationshipMask &&
                     !(unitAreaRelationship(i->team, i->currentTeam) & i->relationshipMask));
            i->current = unitAreaCellHead(i->row, i->column, i->currentTeam);
        }
        x = i->current->base.x;
    } while (x < i->minX || x > i->maxX ||
             i->current->base.y < i->minY || i->current->base.y > i->maxY ||
             (i->movementType != 6 && i->current->base.field08 != i->movementType));
    return result;
}
