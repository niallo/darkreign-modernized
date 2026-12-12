// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// RVA [0x78610, 0x78a05) (1013 bytes), queue symbol @routine_78610@4,
// source unit Ai_team.c.
// Diffuses cell weightedAmount across 8-connected neighbors (cardinal weight
// spreadDecay, diagonal weight spreadDecay / 1.41f) for spreadIterations
// passes, updating team->maximum.

struct AiGridCell {
    char unknown00[0x0c];
    int weightedAmount;
    int diffusedAmount;
};

struct AiProfile {
    char unknown00[0x78];
    int spreadIterations;
    float spreadDecay;
};

struct AiTeamView {
#ifdef DR_PORT_LP64
    char unknown00[136];
    AiProfile *profile;
    char unknown4c[200 - 144];
    int maximum;
    char unknown74[208 - 204];
#else
    char unknown00[0x48];
    AiProfile *profile;
    char unknown4c[0x24];
    int maximum;
    char unknown74[0x10];
#endif
    int rows;
    int cols;
    AiGridCell ***grid;
};

static inline int AiTeam_IsValidCell(AiTeamView *team, int row, int col) {
    return row >= 0 && col >= 0 && row < team->rows && col < team->cols;
}

extern "C" {
extern const float g_aiTeamDiagSpreadScale; // RVA 0x1b22c4 (.rdata float 0x3f358f6f = 1.0f / 1.41f)
}

extern "C" void __fastcall AiTeam_DiffuseStrategicGrid(AiTeamView *team) {
    int col;
    int row;
    int pass;

    for (row = 0; row < team->rows; ++row) {
        for (col = 0; col < team->cols; ++col) {
            AiGridCell *cell = team->grid[row][col];
            cell->diffusedAmount = cell->weightedAmount;
        }
    }

    for (pass = 0; pass < team->profile->spreadIterations; ++pass) {
        for (row = 0; row < team->rows; ++row) {
            for (col = 0; col < team->cols; ++col) {
                AiGridCell *cell = team->grid[row][col];

                if (AiTeam_IsValidCell(team, row - 1, col)) {
                    cell->diffusedAmount += (int)(team->grid[row - 1][col]->weightedAmount * team->profile->spreadDecay);
                    if (team->maximum < cell->diffusedAmount) {
                        team->maximum = cell->diffusedAmount;
                    }
                }
                if (AiTeam_IsValidCell(team, row + 1, col)) {
                    cell->diffusedAmount += (int)(team->grid[row + 1][col]->weightedAmount * team->profile->spreadDecay);
                    if (team->maximum < cell->diffusedAmount) {
                        team->maximum = cell->diffusedAmount;
                    }
                }
                if (AiTeam_IsValidCell(team, row, col - 1)) {
                    cell->diffusedAmount += (int)(team->grid[row][col - 1]->weightedAmount * team->profile->spreadDecay);
                    if (team->maximum < cell->diffusedAmount) {
                        team->maximum = cell->diffusedAmount;
                    }
                }
                if (AiTeam_IsValidCell(team, row, col + 1)) {
                    cell->diffusedAmount += (int)(team->grid[row][col + 1]->weightedAmount * team->profile->spreadDecay);
                    if (team->maximum < cell->diffusedAmount) {
                        team->maximum = cell->diffusedAmount;
                    }
                }
                if (AiTeam_IsValidCell(team, row - 1, col - 1)) {
                    cell->diffusedAmount += (int)(team->grid[row - 1][col - 1]->weightedAmount * team->profile->spreadDecay * g_aiTeamDiagSpreadScale);
                    if (team->maximum < cell->diffusedAmount) {
                        team->maximum = cell->diffusedAmount;
                    }
                }
                if (AiTeam_IsValidCell(team, row - 1, col + 1)) {
                    cell->diffusedAmount += (int)(team->grid[row - 1][col + 1]->weightedAmount * team->profile->spreadDecay * g_aiTeamDiagSpreadScale);
                    if (team->maximum < cell->diffusedAmount) {
                        team->maximum = cell->diffusedAmount;
                    }
                }
                if (AiTeam_IsValidCell(team, row + 1, col - 1)) {
                    cell->diffusedAmount += (int)(team->grid[row + 1][col - 1]->weightedAmount * team->profile->spreadDecay * g_aiTeamDiagSpreadScale);
                    if (team->maximum < cell->diffusedAmount) {
                        team->maximum = cell->diffusedAmount;
                    }
                }
                if (AiTeam_IsValidCell(team, row + 1, col + 1)) {
                    cell->diffusedAmount += (int)(team->grid[row + 1][col + 1]->weightedAmount * team->profile->spreadDecay * g_aiTeamDiagSpreadScale);
                    if (team->maximum < cell->diffusedAmount) {
                        team->maximum = cell->diffusedAmount;
                    }
                }
            }
        }

        for (row = 0; row < team->rows; ++row) {
            for (col = 0; col < team->cols; ++col) {
                AiGridCell *cell = team->grid[row][col];
                cell->weightedAmount = cell->diffusedAmount;
            }
        }
    }
}
