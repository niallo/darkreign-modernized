// LP64 override for src/aiteam_rebuild_strategic_grid.cpp (RVA 0x78c20).
// Aligns AiTeamView with LP64 AiTeam (profile@136, coverage@176, distanceGrid@184,
// maximum@200, rows@208, cols@212, grid@216).

struct AiGridCell {
    int primaryValue;
    int reserved04;
    int secondaryValue;
    int weightedAmount;
    int reserved10;
    int reserved14;
    int amount;
    int metric1c;
    int metric20;
    int metric24;
    int metric28;
    int metric2c;
    int enemyBuildingsBits;
    int myBuildingsBits;
};

struct AiProfile {
    int multiplier;
    int reserved04;
    int reserved08;
    int coverageUpgradeRoll;
};

struct AiTeamView {
    int number;
    int active;
#ifdef DR_PORT_LP64
    char unknown08[136 - 8];
    AiProfile *profile;       // arm64: 136
    char unknown4c_pre[176 - 144];
    int **coverage;           // arm64: 176 (coverage_mask)
    int **distanceGrid;       // arm64: 184 (coverage_distance)
    char unknown4c_post[200 - 192];
    int maximum;              // arm64: 200
    char unknown74[208 - 204];
    int rows;                 // arm64: 208
    int cols;                 // arm64: 212
    AiGridCell ***grid;       // arm64: 216
#else
    char unknown08[0x40];
    AiProfile *profile;
    char unknown4c[0x24];
    int maximum;
    char unknown74[0x10];
    int rows;
    int cols;
    AiGridCell ***grid;
    char unknown90[0x0c];
    int **coverage;
    int **distanceGrid;
#endif
};

struct AiContextView {
    AiTeamView *teams[9];
    int rows;
    int cols;
};

struct BuildTeamIterator {
    unsigned storage[16];
};

extern "C" {
void __fastcall BuildTeamIterator_Start(BuildTeamIterator *iterator, int team, int relationshipMask);
void * __fastcall BuildTeamIterator_Next(BuildTeamIterator *iterator);
void __fastcall provisional_sub_78090(AiTeamView *the_team, AiContextView *context);
void __fastcall provisional_sub_78210(AiContextView *context, void *building, AiTeamView *the_team, int *count, int *maximum);
void __fastcall AiTeam_DiffuseStrategicGrid(AiTeamView *the_team);
void __fastcall AiTeam_UpdateDangerAndBaseDistance(AiTeamView *the_team);
int __fastcall provisional_sub_62420(int **input, int **output, int value, int invert, int outside, int neighbours, int rows, int columns);
unsigned __fastcall Random_NextLevelSeeded(unsigned limit);
}

static inline void AiTeam_ClearStrategicGrid(AiTeamView *the_team) {
    for (int row = 0; row < the_team->rows; ++row) {
        for (int col = 0; col < the_team->cols; ++col) {
            AiGridCell *cell = the_team->grid[row][col];
            cell->amount = 0;
            cell->metric28 = 0;
            cell->metric1c = 0;
            cell->metric20 = 0;
            cell->metric24 = 0;
            cell->primaryValue = 0;
            cell->secondaryValue = 0;
            cell->weightedAmount = 0;
            cell->metric2c = 0;
            cell->enemyBuildingsBits = 0;
            cell->myBuildingsBits = 0;
        }
    }
}

static inline void AiTeam_UpdateCoverageDistance(AiTeamView *the_team) {
    provisional_sub_62420(
        the_team->coverage,
        the_team->distanceGrid,
        1,
        0,
        0,
        8,
        the_team->rows,
        the_team->cols);
    for (int row = 0; row < the_team->rows; ++row) {
        for (int col = 0; col < the_team->cols; ++col) {
            if (the_team->coverage[row][col] == 1) {
                int roll = the_team->profile->coverageUpgradeRoll;
                if ((int)Random_NextLevelSeeded((unsigned)roll) == roll - 1) {
                    the_team->coverage[row][col] = 2;
                }
            }
        }
    }
}

extern "C" void __fastcall AiTeam_RebuildStrategicGrid(AiContextView *context, AiTeamView *the_team) {
    AiTeam_ClearStrategicGrid(the_team);
    provisional_sub_78090(the_team, context);
    {
        int count;
        int maximum;
        maximum = 0;
        count = 0;
        BuildTeamIterator iterator;
        BuildTeamIterator_Start(&iterator, 0, 7);
        void *building;
        while ((building = BuildTeamIterator_Next(&iterator)) != 0) {
            provisional_sub_78210(context, building, the_team, &count, &maximum);
        }
    }
    for (int row = 0; row < the_team->rows; ++row) {
        for (int col = 0; col < the_team->cols; ++col) {
            AiGridCell *entry = the_team->grid[row][col];
            entry->weightedAmount = entry->amount * the_team->profile->multiplier;
            if (the_team->maximum < entry->weightedAmount) {
                the_team->maximum = entry->weightedAmount;
            }
        }
    }
    AiTeam_DiffuseStrategicGrid(the_team);
    AiTeam_UpdateDangerAndBaseDistance(the_team);
    AiTeam_UpdateCoverageDistance(the_team);
}
