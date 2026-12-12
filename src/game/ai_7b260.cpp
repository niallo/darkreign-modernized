// LP64 override for src/ai_7b260.cpp (Ai_DispatchNeighborSquad, RVA 0x7b260).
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
void __fastcall Squad_MoveToCoordinates(AiStrategyMap *map, Squad *squad, int x, int y);
void __fastcall Squad_MoveToTarget(AiStrategyMap *map, Squad *squad, AiTeamCell *target);
}

extern "C" void __fastcall Ai_DispatchNeighborSquad(
    AiTeamGrid *grid,
    AiTeamCell *cell,
    int dx,
    int dy,
    int cellDirMask,
    int neighborDirMask,
    int targetX,
    int targetY) {
    int nx = cell->x + dx;
    int ny = cell->y + dy;
    if (nx < 0 || ny < 0 || nx >= creditTeams->cols || ny >= creditTeams->rows)
        return;

    AiTeamCell *neighbor = grid->rows[ny][nx];
    if (!neighbor->squad || neighbor->state != 0)
        return;
    if (neighbor->kind != 6 && neighbor->kind != 1)
        return;

    neighbor->state = 2;
    neighbor->direction = neighborDirMask;
    if (targetX >= 0) {
        Squad_MoveToCoordinates(creditTeams, neighbor->squad, targetX, targetY);
    } else {
        Squad_MoveToTarget(creditTeams, neighbor->squad, cell);
    }
    cell->direction |= cellDirMask;
}
