// LP64 override for src/ai_7b420.cpp (Ai_RecallNeighborSquads, RVA 0x7b420).
// Aligns AiTeamGrid::rows (+216) with canonical LP64 AiTeam::grid.
#include "dr_types.h"
#include <stddef.h>

struct Squad;

struct AiTeamCell {
    unsigned char unknown00[0x44];
    short x;
    short y;
    unsigned char unknown48[0x18];
    Squad *squad;
    int unknown64;
    int kind;
    int state;
    unsigned char direction;
};

struct AiTeamGrid {
#ifdef DR_PORT_LP64
    unsigned char unknown00[216];
#else
    unsigned char unknown00[0x8c];
#endif
    AiTeamCell ***rows;
};

struct AiStrategyMap {
    AiTeamGrid *grids[9];
    int rows;
    int cols;
};

#ifdef DR_PORT_LP64
static_assert(offsetof(AiTeamGrid, rows) == 216, "LP64 AiTeam::grid");
static_assert(offsetof(AiTeamCell, squad) == 96, "LP64 AiTeamCell::squad");
static_assert(offsetof(AiTeamCell, state) == 112, "LP64 AiTeamCell::state");
static_assert(offsetof(AiTeamCell, direction) == 116, "LP64 AiTeamCell::direction");
#endif

extern "C" {
extern AiStrategyMap *creditTeams;
void __fastcall Squad_MoveToPartner(AiStrategyMap *map, Squad *squad);
}

static inline void RecallNeighborCell(AiTeamCell *neighbor) {
    if (neighbor->squad) {
        neighbor->state = 0;
        neighbor->direction = 0;
        Squad_MoveToPartner(creditTeams, neighbor->squad);
    }
}

extern "C" void __fastcall Ai_RecallNeighborSquads(AiTeamGrid *grid, AiTeamCell *cell) {
    if (cell->direction & 0x01) {
        RecallNeighborCell(grid->rows[cell->y - 1][cell->x - 1]);
        cell->direction &= ~0x01;
    }
    if (cell->direction & 0x08) {
        RecallNeighborCell(grid->rows[cell->y][cell->x - 1]);
        cell->direction &= ~0x08;
    }
    if (cell->direction & 0x20) {
        RecallNeighborCell(grid->rows[cell->y + 1][cell->x - 1]);
        cell->direction &= ~0x20;
    }
    if (cell->direction & 0x02) {
        RecallNeighborCell(grid->rows[cell->y - 1][cell->x]);
        cell->direction &= ~0x02;
    }
    if (cell->direction & 0x40) {
        RecallNeighborCell(grid->rows[cell->y + 1][cell->x]);
        cell->direction &= ~0x40;
    }
    if (cell->direction & 0x04) {
        RecallNeighborCell(grid->rows[cell->y - 1][cell->x + 1]);
        cell->direction &= ~0x04;
    }
    if (cell->direction & 0x10) {
        RecallNeighborCell(grid->rows[cell->y][cell->x + 1]);
        cell->direction &= ~0x10;
    }
    if (cell->direction & 0x80) {
        RecallNeighborCell(grid->rows[cell->y + 1][cell->x + 1]);
        cell->direction &= ~0x80;
    }
    cell->direction = 0;
}
