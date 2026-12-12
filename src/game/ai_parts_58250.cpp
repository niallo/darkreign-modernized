// LP64 override for src/ai_parts_58250.cpp (AiParts_AddBuilding).
// Aligns AiTeam::grid_rows (208), grid_columns (212), cells (216) with ai_team_init_strategic_grid.cpp.

#include "dr_types.h"
#include "retail_strings.h"
#include <stddef.h>

struct AiBuilding {
    unsigned char unknown00[0x50];
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_80_0[72];
#endif
    int team;
    unsigned char unknown54[0x70 - 0x54];
    int column;
    int row;
};

struct AiStrategicCell {
    unsigned char unknown00[0x34];
    float myBuildings;
};

struct AiTeam {
    unsigned char unknown00[0x80];
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_128_0[76];
#endif
    float max_my_buildings;         // arm64: 204
    int grid_rows;                  // arm64: 208
    int grid_columns;               // arm64: 212
    AiStrategicCell ***cells;       // arm64: 216
};

struct AiStrategyMap {
    AiTeam *teams[9];
    int rows;
    int cols;
    int grid_cell_size;
};

extern "C" {
extern AiStrategyMap *creditTeams; // RVA 0x1eb7e8 (AI strategy map root)

extern const char g_aiPartsAssertCondRowNonNeg[];
extern const char g_aiPartsAssertFileLine62[];
extern const char g_aiPartsAssertCondColNonNeg[];
extern const char g_aiPartsAssertFileLine63[];
extern const char g_aiPartsAssertCondRowInRange[];
extern const char g_aiPartsAssertFileLine64[];
extern const char g_aiPartsAssertCondColInRange[];
extern const char g_aiPartsAssertFileLine65[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Aibuild_RegisterBuilding(AiTeam *team, AiBuilding *building);
}

extern "C" void __fastcall AiParts_AddBuilding(AiBuilding *building) {
    AiTeam *team = creditTeams->teams[building->team];
    Aibuild_RegisterBuilding(team, building);

    int build_gridrow = building->row / creditTeams->grid_cell_size;
    int build_gridcolumn = building->column / creditTeams->grid_cell_size;

    if (build_gridrow < 0)
        DR_ASSERT_AT(62, g_aiPartsAssertFileLine62, g_aiPartsAssertCondRowNonNeg, "build_gridrow >= 0");
    if (build_gridcolumn < 0)
        DR_ASSERT_AT(63, g_aiPartsAssertFileLine63, g_aiPartsAssertCondColNonNeg, "build_gridcolumn >= 0");
    if (build_gridrow >= team->grid_rows)
        DR_ASSERT_AT(64, g_aiPartsAssertFileLine64, g_aiPartsAssertCondRowInRange, "build_gridrow < team->strategic_targets.grid_rows");
    if (build_gridcolumn >= team->grid_columns)
        DR_ASSERT_AT(65, g_aiPartsAssertFileLine65, g_aiPartsAssertCondColInRange, "build_gridcolumn < team->strategic_targets.grid_columns");

    AiStrategicCell *cell = team->cells[build_gridrow][build_gridcolumn];
    if (cell->myBuildings > team->max_my_buildings) {
        team->max_my_buildings = cell->myBuildings;
    }
}
