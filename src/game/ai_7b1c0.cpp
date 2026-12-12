// LP64 override for src/ai_7b1c0.cpp (AiTeam_AddCellDanger).
// Uses canonical LP64 AiTeam (grid @ 216) and AiStrategyMap (teams[9] @ 0, grid_cell_size @ 80).
#include "dr_types.h"
#include "retail_strings.h"
#include "team_data.h"
#include <stddef.h>

struct AiStrategicCell {
    unsigned char unknown00[0x14];
    float danger; // +0x14
};

struct AiTeam {
    unsigned char unknown00[216];
    AiStrategicCell ***grid; // LP64: 216
};

struct AiStrategyMap {
    AiTeam *teams[9];   // LP64: 0..71
    int rows;           // LP64: 72
    int cols;           // LP64: 76
    int grid_cell_size; // LP64: 80
};

extern "C" {
extern AiStrategyMap *creditTeams;
extern const char g_aiTeamDangerAssertExpr[];
extern const char g_aiTeamDangerAssertFile[];
void __fastcall Game_Assert(int line, const char *file, const char *condition);
}

extern "C" void __fastcall AiTeam_AddCellDanger(
    int team_id,
    int danger_delta,
    int column,
    int row,
    int convert_coords) {
    if (team_id < 0 || team_id >= 9)
        DR_ASSERT_AT(
            2712,
            g_aiTeamDangerAssertFile,
            g_aiTeamDangerAssertExpr,
            "(team_id >= 0) && (team_id < TEAM_MAXTEAMS)");
    if (g_teamData[team_id].type == 2) {
        if (!creditTeams || !creditTeams->teams[team_id] ||
            !creditTeams->teams[team_id]->grid ||
            creditTeams->grid_cell_size <= 0) {
            return;
        }
        if (convert_coords) {
            column /= creditTeams->grid_cell_size;
            row /= creditTeams->grid_cell_size;
        }
        if (row < 0 || row >= creditTeams->rows ||
            column < 0 || column >= creditTeams->cols) {
            return;
        }
        AiStrategicCell *cell = creditTeams->teams[team_id]->grid[row][column];
        if (cell) {
            cell->danger = cell->danger + (float)danger_delta;
        }
    }
}
