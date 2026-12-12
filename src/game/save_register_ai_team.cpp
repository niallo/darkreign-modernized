#include "save.h"

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x8ba10..0x8bae2 (210 bytes).
// Registers an AI team's 2D TEAM_MAPGRID pointer table (TeamMapGrid ***grid)
// for save-game serialization.
// Save descriptor tags: 0x01 = VOID (pointer array), 0x76 = TEAM_MAPGRID (0x74 bytes).

struct TeamMapGrid {
    unsigned char raw[0x74];
};

struct AiMapContext {
    void *teams[9];
    int rows;
    int cols;
};

extern "C" {
// Bound .data global at RVA 0x1eb7e8 (AI map context holding teams[9], rows, cols).
extern AiMapContext *creditTeams;

void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);
// Semantic alias proposed for existing @provisional_80d90@4 at RVA 0x80d90
// (save-type 0x76 TEAM_MAPGRID pointer registrar).
void __fastcall Save_RegisterTeamMapGrid(TeamMapGrid *cell);
}

extern "C" void __fastcall Save_RegisterAiTeamMapGrid(TeamMapGrid ***grid) {
    if (grid != 0) {
        for (int row = 0; row < creditTeams->rows; ++row) {
            Save_RegisterPointer(&grid[row], grid[row], 0x01);
            for (int col = 0; col < creditTeams->cols; ++col) {
                Save_RegisterPointer(&grid[row][col], grid[row][col], 0x76);
                if (grid[row][col] != 0) {
                    Save_RegisterTeamMapGrid(grid[row][col]);
                    Save_RegisterBlock(0, grid[row][col], 0x76, sizeof(TeamMapGrid));
                }
            }
            Save_RegisterBlock(0, grid[row], 0x01, creditTeams->cols * sizeof(TeamMapGrid *));
        }
        Save_RegisterBlock(0, grid, 0x01, creditTeams->rows * sizeof(TeamMapGrid **));
    }
}
