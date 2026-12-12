// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// RVA [0x78b60, 0x78c13) (179 bytes), queue symbol @routine_78b60@4,
// source unit Ai_team.c.
// Runs the 8-neighbour grassfire distance transform on team->coverage into
// team->distanceGrid, then randomly promotes coverage cells equal to 1 to 2
// when Random_NextLevelSeeded(roll) == roll - 1.
// Names and aggregate layouts are provisional except where shared headers or
// retail assertions establish them.

struct AiProfile {
    int multiplier;
    int reserved04;
    int reserved08;
    int coverageUpgradeRoll;
};

struct AiTeamView {
    char reserved00[136];
    AiProfile *profile;     // LP64: 136
    char pad144[176 - 144];
    int **coverage;         // LP64: 176
    int **distanceGrid;     // LP64: 184
    char pad192[208 - 192];
    int rows;               // LP64: 208
    int cols;               // LP64: 212
};

extern "C" {
int __fastcall provisional_sub_62420(
    int **input,
    int **output,
    int value,
    int invert,
    int outside,
    int neighbours,
    int rows,
    int columns);
unsigned __fastcall Random_NextLevelSeeded(unsigned limit);
}

extern "C" void __fastcall AiTeam_UpdateCoverageDistance(AiTeamView *team) {
    int row;
    int col;

    provisional_sub_62420(
        team->coverage,
        team->distanceGrid,
        1,
        0,
        0,
        8,
        team->rows,
        team->cols);

    for (row = 0; row < team->rows; ++row) {
        for (col = 0; col < team->cols; ++col) {
            if (team->coverage[row][col] == 1) {
                int upgradeRoll = team->profile->coverageUpgradeRoll;
                if ((int)Random_NextLevelSeeded((unsigned)upgradeRoll) == upgradeRoll - 1) {
                    team->coverage[row][col] = 2;
                }
            }
        }
    }
}
