// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// RVA [0x78e00, 0x78ebf) (191 bytes), queue symbol provisional_sub_78e00, source unit Ai_team.c.
// Names and aggregate layouts are provisional except where shared headers or
// retail assertions establish them.

struct AiTeamView {
    char reserved00[0x84];
    int rows;
    int cols;
    char reserved8c[0x10];
    int **coverage;
};

extern "C" void __fastcall AiTeam_MarkCoverageArea(AiTeamView *team, int tileCol, int tileRow, int radius) {
    int minCol = (tileCol - radius) / 8;
    if (minCol < 0) {
        minCol = 0;
    }
    int maxCol = (tileCol + radius) / 8;
    if (maxCol >= team->cols) {
        maxCol = team->cols - 1;
    }
    int minRow = (tileRow - radius) / 8;
    if (minRow < 0) {
        minRow = 0;
    }
    int maxRow = (tileRow + radius) / 8;
    if (maxRow >= team->rows) {
        maxRow = team->rows - 1;
    }
    for (int row = minRow; row <= maxRow; ++row) {
        for (int col = minCol; col <= maxCol; ++col) {
            team->coverage[row][col] = 1;
        }
    }
}
