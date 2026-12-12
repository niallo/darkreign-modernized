#include "dr_types.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x7ba20, 0x7bb1b) (251 bytes).
// Queue entry: provisional_sub_7ba30 at 0x7ba30 (235 bytes), which omits the
// 16-byte function prologue at [0x7ba20, 0x7ba30) immediately following
// provisional_sub_7b6d0 (ends at 0x7ba1f + 1-byte nop).
// Source file clue: D:\Dev\Projects\DarkReign\Ai_team.c (assert at line 2976).
// Scans the team's strategic grid cells and recalls neighboring reinforcing
// squads whenever a reinforced cell has no enemies and negligible danger.
#include <stddef.h>
#include "retail_strings.h"

struct Squad;

struct AiTeam {
    int id;
};

struct TeamDataRecord {
    int status;
#ifdef DR_PORT_LP64
    unsigned char unknown04[904 - 4];
#else
    unsigned char unknown04[0x270];
#endif
};
#ifdef DR_PORT_LP64
static_assert(sizeof(TeamDataRecord) == 904, "TeamDataRecord LP64 stride");
#endif

struct AiTeamCell {
    unsigned char unknown00[0x18];
    int enemyCount;
    unsigned char unknown1c[0x14];
    float danger;
    unsigned char unknown34[0x10];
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

DR_I386_SIZE_CHECK(check_team_record_size, sizeof(TeamDataRecord) == 0x274);
DR_I386_SIZE_CHECK(check_cell_enemy, offsetof(AiTeamCell, enemyCount) == 0x18);
DR_I386_SIZE_CHECK(check_cell_danger, offsetof(AiTeamCell, danger) == 0x30);
DR_I386_SIZE_CHECK(check_cell_state, offsetof(AiTeamCell, state) == 0x6c);
DR_I386_SIZE_CHECK(check_cell_direction, offsetof(AiTeamCell, direction) == 0x70);
DR_I386_SIZE_CHECK(check_grid_rows, offsetof(AiTeamGrid, rows) == 0x8c);

extern "C" {
extern AiStrategyMap *creditTeams; // RVA 0x1eb7e8
extern TeamDataRecord g_teamData[9];            // RVA 0x3611a0
extern const char data_1ea044[];                // RVA 0x1ea044: "(team_id >= 0) && (team_id < TEAM_MAXTEAMS)"
extern const char data_1ea070[];                // RVA 0x1ea070: "D:\\Dev\\Projects\\DarkReign\\Ai_team.c"

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Ai_RecallNeighborSquads(AiTeamGrid *grid, AiTeamCell *cell);
}

extern "C" void __fastcall AiTeam_RecallSafeCells(AiTeam *team) {
    int y;
    int x;

    for (y = 0; y < creditTeams->rows; ++y) {
        for (x = 0; x < creditTeams->cols; ++x) {
            int team_id = team->id;
            if (g_teamData[team_id].status == 2) {
                if (!((team_id >= 0) && (team_id < 9))) {
                    DR_ASSERT_FILE_AT(
                        2976,
                        data_1ea070,
                        "D:\\Dev\\Projects\\DarkReign\\Ai_team.c",
                        data_1ea044,
                        "(team_id >= 0) && (team_id < TEAM_MAXTEAMS)");
                }
                AiTeamGrid *grid = creditTeams->grids[team_id];
                AiTeamCell *cell = grid->rows[y][x];
                if (cell->state == 1 && cell->direction != 0 &&
                    cell->enemyCount <= 0 && cell->danger <= 0.00001) {
                    Ai_RecallNeighborSquads(grid, cell);
                    cell->state = 0;
                }
            }
        }
    }
}
