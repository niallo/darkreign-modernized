#include "dr_types.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA 0x7b6d0..0x7ba1f (847 bytes).
// Provisional views: unknown fields describe observed storage, not recovered owners.
#include <stddef.h>
#include <stdlib.h>

struct AiTeamCell {
    unsigned char unknown00[0x44];
    short x;
    short y;
    unsigned char unknown48[0x18];
    void *squad;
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

struct AiTeamRoot {
    AiTeamGrid *grids[9];
    int unknown24[2];
    int scale;
};

struct TeamDataRecord {
    int state;
#ifdef DR_PORT_LP64
    unsigned char unknown04[904 - 4];
#else
    int unknown04[156];
#endif
};
#ifdef DR_PORT_LP64
static_assert(sizeof(TeamDataRecord) == 904, "TeamDataRecord LP64 stride");
#endif

DR_I386_SIZE_CHECK(check_cell_x, offsetof(AiTeamCell, x) == 0x44);
DR_I386_SIZE_CHECK(check_cell_y, offsetof(AiTeamCell, y) == 0x46);
DR_I386_SIZE_CHECK(check_cell_squad, offsetof(AiTeamCell, squad) == 0x60);
DR_I386_SIZE_CHECK(check_cell_kind, offsetof(AiTeamCell, kind) == 0x68);
DR_I386_SIZE_CHECK(check_cell_state, offsetof(AiTeamCell, state) == 0x6c);
DR_I386_SIZE_CHECK(check_cell_direction, offsetof(AiTeamCell, direction) == 0x70);
DR_I386_SIZE_CHECK(check_grid_rows, offsetof(AiTeamGrid, rows) == 0x8c);
DR_I386_SIZE_CHECK(check_root_scale, offsetof(AiTeamRoot, scale) == 0x2c);
DR_I386_SIZE_CHECK(check_team_record, sizeof(TeamDataRecord) == 0x274);

extern "C" {
extern TeamDataRecord g_teamData[];
extern AiTeamRoot *creditTeams;
extern const char retail_source_path_001ea0c0[];
extern const char provisional_assert_condition_1ea094[];
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Squad_MoveToPartner(AiTeamRoot *root, void *squad);
void __fastcall Ai_DispatchNeighborSquads(AiTeamGrid *grid, AiTeamCell *cell, int tx, int ty);
void __fastcall Squad_MoveToCoordinates(AiTeamRoot *root, void *squad, int tx, int ty);
}

static inline void clear_cell(AiTeamCell *cell) {
    if (cell->squad) {
        cell->state = 0;
        cell->direction = 0;
        Squad_MoveToPartner(creditTeams, cell->squad);
    }
}

extern "C" void __fastcall provisional_sub_7b6d0(int team, int x, int y, int convert, int tx, int ty) {
    int same = 0;
    if (g_teamData[team].state != 2)
        return;
    if (convert) {
        int scale = creditTeams->scale;
        x /= scale;
        y /= scale;
    }
    if (tx >= 0) {
        int scale = creditTeams->scale;
        int gx = tx / scale;
        int gy = ty / scale;
        if (gx == x && gy == y)
            same = 1;
        else
            same = 0;
        if (abs(gx - x) > 1 || abs(gy - y) > 1)
            tx = ty = -1;
    }
    if (team < 0 || team >= 9)
        Game_Assert(3063, retail_source_path_001ea0c0, provisional_assert_condition_1ea094);
    AiTeamGrid *grid = creditTeams->grids[team];
    AiTeamCell ***rows = grid->rows;
    AiTeamCell *cell = rows[y][x];
    if (cell->kind != 6 && cell->kind != 1)
        return;
    if (cell->state) {
        if (cell->state != 2)
            return;
        AiTeamCell *neighbor;
        AiTeamCell *opposite;
        if (cell->direction == 1) {
            neighbor = rows[y - 1][x - 1];
            opposite = rows[neighbor->y + 1][neighbor->x + 1];
            clear_cell(opposite);
            neighbor->direction &= 127;
        } else if (cell->direction == 8) {
            neighbor = rows[y + 0][x - 1];
            opposite = rows[neighbor->y + 0][neighbor->x + 1];
            clear_cell(opposite);
            neighbor->direction &= 239;
        } else if (cell->direction == 32) {
            neighbor = rows[y + 1][x - 1];
            opposite = rows[neighbor->y - 1][neighbor->x + 1];
            clear_cell(opposite);
            neighbor->direction &= 251;
        } else if (cell->direction == 2) {
            neighbor = rows[y - 1][x + 0];
            opposite = rows[neighbor->y + 1][neighbor->x + 0];
            clear_cell(opposite);
            neighbor->direction &= 191;
        } else if (cell->direction == 64) {
            neighbor = rows[y + 1][x + 0];
            opposite = rows[neighbor->y - 1][neighbor->x + 0];
            clear_cell(opposite);
            neighbor->direction &= 253;
        } else if (cell->direction == 4) {
            neighbor = rows[y - 1][x + 1];
            opposite = rows[neighbor->y + 1][neighbor->x - 1];
            clear_cell(opposite);
            neighbor->direction &= 223;
        } else if (cell->direction == 16) {
            neighbor = rows[y + 0][x + 1];
            opposite = rows[neighbor->y + 0][neighbor->x - 1];
            clear_cell(opposite);
            neighbor->direction &= 247;
        } else if (cell->direction == 128) {
            neighbor = rows[y + 1][x + 1];
            opposite = rows[neighbor->y - 1][neighbor->x - 1];
            clear_cell(opposite);
            neighbor->direction &= 254;
        }
    }
    cell->state = 1;
    Ai_DispatchNeighborSquads(grid, cell, tx, ty);
    if (same && cell->squad)
        Squad_MoveToCoordinates(creditTeams, cell->squad, tx, ty);
}
