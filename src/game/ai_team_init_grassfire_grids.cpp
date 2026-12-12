#include "dr_types.h"
// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// RVA [0x776a0, 0x777d4) (308 bytes), source unit Ai_team.c.
// Queue symbol: @AiTeam_InitGrassfireGrids@12 (AiTeam_InitGrassfireGrids).
// Allocates and initializes the team's base-building and coverage grassfire
// mask/distance grids (+0x90/+0x94 and +0x9c/+0xa0) using NR_Imatrix (0x94be0).
// Local AI struct layout is provisional beyond observed offsets.

#include <stddef.h>

struct AiTeam {
    unsigned char unknown00[152];
    int **base_mask;          // LP64: 152 (gap before grid_rows @ 208)
    int **base_distance;      // LP64: 160
    int max_base_distance;    // LP64: 168
    int **coverage_mask;      // LP64: 176
    int **coverage_distance;  // LP64: 184
    unsigned char pad192[208 - 192];
    int grid_rows;            // +0x84 (arm64: 208)
    int grid_cols;            // +0x88
    void ***cells;            // +0x8c
};

DR_I386_SIZE_CHECK(AiTeamRowsOffsetCheck, offsetof(AiTeam, grid_rows) == 0x84);
DR_I386_SIZE_CHECK(AiTeamColsOffsetCheck, offsetof(AiTeam, grid_cols) == 0x88);
DR_I386_SIZE_CHECK(AiTeamBaseMaskOffsetCheck, offsetof(AiTeam, base_mask) == 0x90);
DR_I386_SIZE_CHECK(AiTeamBaseDistOffsetCheck, offsetof(AiTeam, base_distance) == 0x94);
DR_I386_SIZE_CHECK(AiTeamCovMaskOffsetCheck, offsetof(AiTeam, coverage_mask) == 0x9c);
DR_I386_SIZE_CHECK(AiTeamCovDistOffsetCheck, offsetof(AiTeam, coverage_distance) == 0xa0);

extern "C" {
// Retail RVA 0x94be0 (Nrutil.c: "allocation failure 1/2 in NR_Imatrix()";
// existing placeholder binding @provisional_allocate_94be0@16).
int **__fastcall NR_Imatrix(int firstRow, int lastRow, int firstColumn, int lastColumn);
}

extern "C" void __fastcall AiTeam_InitGrassfireGrids(AiTeam *team, int cols, int rows) {
    int row;
    int col;

    team->base_mask = NR_Imatrix(0, rows - 1, 0, cols - 1);
    team->base_distance = NR_Imatrix(0, rows - 1, 0, cols - 1);

    for (row = 0; row < team->grid_rows; ++row) {
        for (col = 0; col < team->grid_cols; ++col) {
            team->base_mask[row][col] = 0;
            team->base_distance[row][col] = team->grid_rows;
        }
    }

    team->coverage_mask = NR_Imatrix(0, rows - 1, 0, cols - 1);
    team->coverage_distance = NR_Imatrix(0, rows - 1, 0, cols - 1);

    for (row = 0; row < team->grid_rows; ++row) {
        for (col = 0; col < team->grid_cols; ++col) {
            team->coverage_mask[row][col] = 0;
            team->coverage_distance[row][col] = team->grid_rows;
        }
    }
}
