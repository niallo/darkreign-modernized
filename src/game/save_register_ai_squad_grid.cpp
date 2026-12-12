// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// RVA [0x8bd80, 0x8be2c) (172 bytes), provisional name sub_8bd80.
// Semantic name: Save_RegisterAiSquadGrid (@Save_RegisterAiSquadGrid@4).
// Called from 0x8c8e4 with team->squad_grid (AiTeam + 0x1020), a 2D array of
// squad pointers (save tag 0x29, "squad") dimensioned by
// aibuildWeightCreditTeams->rows (+0x24) x cols (+0x28).

struct AiSquad;

struct AiTeamMapView {
    void *teams[9];
    int rows;
    int cols;
};

extern "C" {
extern AiTeamMapView *creditTeams;

void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);
void __fastcall Save_RegisterBlock(int mode, void *data, int tag, unsigned size);
}

extern "C" void __fastcall Save_RegisterAiSquadGrid(AiSquad ***squadGrid) {
    if (squadGrid == 0) {
        return;
    }

    for (int row = 0; row < creditTeams->rows; ++row) {
        Save_RegisterPointer(&squadGrid[row], squadGrid[row], 0x01);
        for (int col = 0; col < creditTeams->cols; ++col) {
            Save_RegisterPointer(&squadGrid[row][col], squadGrid[row][col], 0x29);
        }
        Save_RegisterBlock(0, squadGrid[row], 0x01, creditTeams->cols * sizeof(AiSquad *));
    }
    Save_RegisterBlock(0, squadGrid, 0x01, creditTeams->rows * sizeof(AiSquad **));
}
