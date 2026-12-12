// LP64 override for src/ai_helper_78000.cpp (AiTeam_ClearStrategicGrid, RVA 0x78000).
// Aligns AiTeamView::rows (+208), cols (+212), and grid (+216) with canonical LP64 AiTeam.
#include <stddef.h>

struct AiGridCell {
    int primaryValue;       // 0x00
    int reservedPrimary;    // 0x04 (preserved across clear)
    int secondaryValue;     // 0x08
    int weightedAmount;     // 0x0c
    int diffusedAmount;     // 0x10 (preserved across clear)
    float danger;           // 0x14 (preserved across clear)
    int unitAmount;         // 0x18
    int unitMetricA;        // 0x1c
    int unitMetricB;        // 0x20
    int unitMetricC;        // 0x24
    int unitMetricD;        // 0x28
    int unitMetricE;        // 0x2c
    int enemyBuildingsBits; // 0x30
    int myBuildingsBits;    // 0x34
};

struct AiTeamView {
#ifdef DR_PORT_LP64
    unsigned char reservedHeader[208];
#else
    char reservedHeader[0x84];
#endif
    int rows;               // LP64: 208
    int cols;               // LP64: 212
    AiGridCell ***grid;     // LP64: 216
};

#ifdef DR_PORT_LP64
static_assert(offsetof(AiTeamView, rows) == 208, "LP64 rows");
static_assert(offsetof(AiTeamView, cols) == 212, "LP64 cols");
static_assert(offsetof(AiTeamView, grid) == 216, "LP64 grid");
#endif

extern "C" void __fastcall AiTeam_ClearStrategicGrid(AiTeamView *team) {
    int col;
    int row;
    AiGridCell *cell;

    for (row = 0; row < team->rows; ++row) {
        for (col = 0; col < team->cols; ++col) {
            cell = team->grid[row][col];
            cell->unitAmount = 0;
            cell->unitMetricD = 0;
            cell->unitMetricA = 0;
            cell->unitMetricB = 0;
            cell->unitMetricC = 0;
            cell->primaryValue = 0;
            cell->secondaryValue = 0;
            cell->weightedAmount = 0;
            cell->unitMetricE = 0;
            cell->enemyBuildingsBits = 0;
            cell->myBuildingsBits = 0;
        }
    }
}
