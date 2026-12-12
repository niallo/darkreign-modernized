// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// RVA [0x78ec0, 0x79088) (456 bytes), source unit Ai_team.c.
// Provisional symbol: provisional_sub_78ec0 (binding @routine_78ec0@8).
// Semantic name: AiTeam_GroupUnassignedUnitsIntoSquads.
// Names and aggregate layouts are provisional except where shared headers or
// retail assertions establish them.
#include "aibuild_team_lp64.h"
#include "linklist.h"
#include "retail_strings.h"
#include "unit.h"
#include <stddef.h>

struct AiTeamSquad {
    int id;
};

struct AiStrategicTargets {
    int grid_rows;
    int grid_columns;
};

struct AiTeam {
    int number;
    int active;
    LinkList units;
    LinkList unassigned_squads;
    LinkList active_squads;
    int next_squad_id;
    unsigned char unknown48[0x84 - 0x48];
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_132_0[16];
#endif
    AiStrategicTargets strategic_targets;
#ifdef DR_PORT_LP64
    unsigned char unknown8c[AITEAM_LP64_SQUAD_GRID - 216];
#else
    unsigned char unknown8c[0x1020 - 0x8c];
#endif
    AiTeamSquad ***squad_grid;
};
#ifdef DR_PORT_LP64
static_assert(offsetof(AiTeam, strategic_targets) == 208, "LP64 strategic_targets");
static_assert(offsetof(AiTeam, squad_grid) == AITEAM_LP64_SQUAD_GRID, "LP64 squad_grid");
#endif

struct AiTeamMap {
    AiTeam *teams[9];
    int rows;
    int cols;
    int cell_size;
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
AiTeamSquad *__fastcall Squad_Create(AiTeam *owner);
void __fastcall Squad_AddMember(AiTeamSquad *squad, SquadMember *member, AiTeam *owner);

extern const char retail_source_path_001e8ef4[];
extern const char retail_source_path_001e8f4c[];
extern const char retail_source_path_001e8f84[];
extern const char retail_source_path_001e8fe0[];

extern const char ai_team_assert_cell_row_nonneg[];
extern const char ai_team_assert_cell_row_bounds[];
extern const char ai_team_assert_cell_col_nonneg[];
extern const char ai_team_assert_cell_col_bounds[];
}

extern "C" void __fastcall AiTeam_GroupUnassignedUnitsIntoSquads(AiTeamMap *the_map, AiTeam *the_team) {
    AiTeamSquad ***squad_grid = the_team->squad_grid;
    int col;
    int row;

    for (row = 0; row < the_team->strategic_targets.grid_rows; ++row) {
        for (col = 0; col < the_team->strategic_targets.grid_columns; ++col) {
            squad_grid[row][col] = 0;
        }
    }

    for (row = 0; row < the_team->units.count; ++row) {
        SquadMember *unit = (SquadMember *)List_At(&the_team->units, row);
        int cell_row = unit->y / the_map->cell_size;
        int cell_column = unit->x / the_map->cell_size;

        if (!(cell_row >= 0)) {
            DR_ASSERT_FILE_AT(
                1329,
                retail_source_path_001e8ef4,
                "D:\\Dev\\Projects\\DarkReign\\Ai_team.c",
                ai_team_assert_cell_row_nonneg,
                "cell_row >= 0");
        }
        if (!(cell_row < the_team->strategic_targets.grid_rows)) {
            DR_ASSERT_FILE_AT(
                1330,
                retail_source_path_001e8f4c,
                "D:\\Dev\\Projects\\DarkReign\\Ai_team.c",
                ai_team_assert_cell_row_bounds,
                "cell_row < the_team->strategic_targets.grid_rows");
        }
        if (!(cell_column >= 0)) {
            DR_ASSERT_FILE_AT(
                1331,
                retail_source_path_001e8f84,
                "D:\\Dev\\Projects\\DarkReign\\Ai_team.c",
                ai_team_assert_cell_col_nonneg,
                "cell_column >= 0");
        }
        if (!(cell_column < the_team->strategic_targets.grid_columns)) {
            DR_ASSERT_FILE_AT(
                1332,
                retail_source_path_001e8fe0,
                "D:\\Dev\\Projects\\DarkReign\\Ai_team.c",
                ai_team_assert_cell_col_bounds,
                "cell_column < the_team->strategic_targets.grid_columns");
        }

        if (unit->squad == 0) {
            if (squad_grid[cell_row][cell_column] == 0) {
                squad_grid[cell_row][cell_column] = Squad_Create(the_team);
                squad_grid[cell_row][cell_column]->id = the_team->next_squad_id;
                the_team->next_squad_id++;
                List_Prepend(&the_team->unassigned_squads, squad_grid[cell_row][cell_column]);
            }
            Squad_AddMember(squad_grid[cell_row][cell_column], unit, the_team);
        }
    }

    for (row = 0; row < the_team->strategic_targets.grid_rows; ++row) {
        for (col = 0; col < the_team->strategic_targets.grid_columns; ++col) {
            squad_grid[row][col] = 0;
        }
    }
}
