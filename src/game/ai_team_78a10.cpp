// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// RVA [0x78a10, 0x78b58) (328 bytes), queue symbol @routine_78a10@4,
// source unit Ai_team.c.
// Decays cell danger toward zero by profile->danger_diminishment (zeroing when
// |danger| <= |danger_diminishment|), builds the team's base-building mask from
// cell->myBuildingsBits, runs the 8-neighbour grassfire distance transform into
// team->baseDistance, and stores the maximum distance in team->maxBaseDistance.

#include <math.h>

struct AiGridCell {
    char unknown00[0x14];
    float danger;           // 0x14
    char unknown18[0x1c];
    int myBuildingsBits;    // 0x34
};

struct AiProfile {
    char unknown00[0x38];
    float dangerDiminishment; // 0x38
};

struct AiTeamView {
    char unknown00[136];
    AiProfile *profile;     // LP64: 136
    char pad144[152 - 144];
    int **baseMask;         // LP64: 152
    int **baseDistance;     // LP64: 160
    int maxBaseDistance;    // LP64: 168
    char pad172[208 - 172];
    int rows;               // LP64: 208
    int cols;               // LP64: 212
    AiGridCell ***grid;     // LP64: 216
};

extern "C" {
int __fastcall provisional_sub_62420(int **input, int **output,
    int value, int invert, int outside, int neighbours, int rows, int columns);
}

extern "C" void __fastcall AiTeam_UpdateDangerAndBaseDistance(AiTeamView *team) {
    int maxDistance = 0;
    int row;
    int col;

    for (row = 0; row < team->rows; ++row) {
        for (col = 0; col < team->cols; ++col) {
            AiGridCell *cell = team->grid[row][col];
            if (fabs(cell->danger) <= fabs(team->profile->dangerDiminishment)) {
                cell->danger = 0.0f;
            } else {
                cell->danger += (cell->danger < 0.0f) * team->profile->dangerDiminishment;
            }

            if (cell->myBuildingsBits > 0) {
                team->baseMask[row][col] = 1;
            } else {
                team->baseMask[row][col] = 0;
            }
        }
    }

    provisional_sub_62420(
        team->baseMask,
        team->baseDistance,
        1,
        0,
        0,
        8,
        team->rows,
        team->cols);

    for (row = 0; row < team->rows; row++) {
        for (col = 0; col < team->cols; col++) {
            if (maxDistance < team->baseDistance[row][col]) {
                maxDistance = team->baseDistance[row][col];
            }
        }
    }

    team->maxBaseDistance = maxDistance;
}
