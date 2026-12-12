// LP64 override for src/ai_team_create.cpp (AiTeam_Create, RVA 0x77870).
// Sizes AiTeam to AITEAM_LP64_SIZE (4568 bytes) with squad_grid at 4552 so
// all five 40-byte LinkLists (+648..+847), 40*32B build requests (+864..+2143),
// 200*12B searchState/timers (+2144..+4543), and powerToggleTimer (+4544) fit
// cleanly without overlapping squad_grid.
#include "aibuild_team_lp64.h"
#include "linklist.h"
#include "retail_strings.h"
#include <stddef.h>

struct AiTeamSquad;

struct AiTeam {
    int number;
    int active;
    LinkList units;
    LinkList unassigned_squads;
    LinkList active_squads;
    int next_squad_id;
    void *ai_player;
#ifdef DR_PORT_LP64
    unsigned char state_body[AITEAM_LP64_SQUAD_GRID - (AITEAM_LP64_OPTIONS + 8)];
#else
    unsigned char state_body[0x1020 - 0x4c];
#endif
    AiTeamSquad ***squad_grid;
    unsigned int trailing_flags;
};

#ifdef DR_PORT_LP64
static_assert(offsetof(AiTeam, ai_player) == AITEAM_LP64_OPTIONS, "LP64 ai_player");
static_assert(offsetof(AiTeam, squad_grid) == AITEAM_LP64_SQUAD_GRID, "LP64 squad_grid");
static_assert(offsetof(AiTeam, trailing_flags) == AITEAM_LP64_TRAILING_FLAGS, "LP64 trailing_flags");
static_assert(sizeof(AiTeam) == AITEAM_LP64_SIZE, "LP64 sizeof(AiTeam)");
#endif

struct AiTeamMap {
    AiTeam *teams[9];
    int rows;
    int cols;
    int cell_size;
};

extern "C" {
void *__fastcall Game_Allocate(unsigned int size);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall provisional_sub_4f1f0(AiTeam *team);
void __fastcall AIMatch_ResetTeamWeights(AiTeam *team);
void __fastcall AiTeam_InitStrategicGrid(AiTeam *team, int cols, int rows);
void __fastcall AiTeam_InitGrassfireGrids(AiTeam *team, int cols, int rows);
void ***__fastcall NR_Ptr_Matrix(int firstRow, int lastRow, int firstColumn, int lastColumn);

extern const char g_aiTeamCreateSourceFile[];
extern const char ai_team_assert_new_team[];
}

extern "C" AiTeam *__fastcall AiTeam_Create(AiTeamMap *the_map, int team, int active) {
    AiTeam *new_team = (AiTeam *)Game_Allocate(sizeof(AiTeam));
    if (!new_team) {
        DR_ASSERT_FILE_AT(
            364,
            g_aiTeamCreateSourceFile,
            "D:\\Dev\\Projects\\DarkReign\\Ai_team.c",
            ai_team_assert_new_team,
            "new_team");
    }

    new_team->number = team;
    new_team->active = active;
    List_Init(&new_team->units);
    List_Init(&new_team->unassigned_squads);
    List_Init(&new_team->active_squads);
    new_team->next_squad_id = 1000;
    new_team->ai_player = 0;

    provisional_sub_4f1f0(new_team);
    AIMatch_ResetTeamWeights(new_team);
    AiTeam_InitStrategicGrid(new_team, the_map->cols, the_map->rows);
    AiTeam_InitGrassfireGrids(new_team, the_map->cols, the_map->rows);

    new_team->squad_grid = (AiTeamSquad ***)NR_Ptr_Matrix(0, the_map->rows - 1, 0, the_map->cols - 1);

    int row;
    int col;
    for (row = 0; row < the_map->rows; ++row) {
        for (col = 0; col < the_map->cols; ++col) {
            new_team->squad_grid[row][col] = 0;
        }
    }

    return new_team;
}
