#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x777e0, 0x77861) (129 bytes).
// Source unit: Ai_team.c (queue alias: provisional_sub_777e0).
// Semantic name: AiTeam_FreeGrassfireGrids (companion to AiTeam_InitGrassfireGrids at 0x776a0).

#include <stddef.h>

struct AiTeam {
    unsigned char unknown00[152];
    int **base_mask;         // LP64: 152
    int **base_distance;     // LP64: 160
    int max_base_distance;   // LP64: 168
    int **coverage_mask;     // LP64: 176
    int **coverage_distance; // LP64: 184
    unsigned char pad192[208 - 192];
    int grid_rows;           // LP64: 208
    int grid_cols;           // LP64: 212
    void ***cells;           // LP64: 216
};

DR_I386_SIZE_CHECK(AiTeamRowsOffsetCheck, offsetof(AiTeam, grid_rows) == 0x84);
DR_I386_SIZE_CHECK(AiTeamColsOffsetCheck, offsetof(AiTeam, grid_cols) == 0x88);
DR_I386_SIZE_CHECK(AiTeamBaseMaskOffsetCheck, offsetof(AiTeam, base_mask) == 0x90);
DR_I386_SIZE_CHECK(AiTeamBaseDistOffsetCheck, offsetof(AiTeam, base_distance) == 0x94);
DR_I386_SIZE_CHECK(AiTeamCovMaskOffsetCheck, offsetof(AiTeam, coverage_mask) == 0x9c);
DR_I386_SIZE_CHECK(AiTeamCovDistOffsetCheck, offsetof(AiTeam, coverage_distance) == 0xa0);

extern "C" {
void __fastcall Grassfire_FreeGrid(int **grid, int firstRow, int lastRow, int firstColumn, int lastColumn);
}

extern "C" void __fastcall AiTeam_FreeGrassfireGrids(AiTeam *team) {
    Grassfire_FreeGrid(team->base_mask, 0, team->grid_rows - 1, 0, team->grid_cols - 1);
    Grassfire_FreeGrid(team->base_distance, 0, team->grid_rows - 1, 0, team->grid_cols - 1);
    Grassfire_FreeGrid(team->coverage_mask, 0, team->grid_rows - 1, 0, team->grid_cols - 1);
    Grassfire_FreeGrid(team->coverage_distance, 0, team->grid_rows - 1, 0, team->grid_cols - 1);
}
