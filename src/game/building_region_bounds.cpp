// LP64 override for src/building_region_bounds.cpp (Ai_CheckBuildingRegionBounds).
// Uses canonical LP64 Building (building_full.h), AiStrategyMap (grid_cell_size @ 80),
// and AiTeam (grid_rows @ 208, grid_cols @ 212).
#include "building_full.h"

struct AiTeamBounds {
    unsigned char unknown_00[208];
    int grid_rows;
    int grid_cols;
};

struct AiStrategyMapBounds {
    AiTeamBounds *teams[9];
    int rows;
    int cols;
    int grid_cell_size;
};

extern "C" {
extern AiStrategyMapBounds *creditTeams;
extern const char condition_1de8a4[], file_1de8b8[];
extern const char condition_1de8e0[], file_1de8f8[];
extern const char condition_1de920[], file_1de954[];
extern const char condition_1de97c[], file_1de9b4[];
void __fastcall Game_Assert(int line, const char *file, const char *condition);

void __fastcall Ai_CheckBuildingRegionBounds(Building *building) {
    if (!building || !creditTeams || building->team < 0 || building->team >= 9) return;
    AiTeamBounds *region = creditTeams->teams[building->team];
    if (!region || creditTeams->grid_cell_size <= 0) return;
    int row = building->tileY / creditTeams->grid_cell_size;
    int column = building->tileX / creditTeams->grid_cell_size;
    if (row < 0) Game_Assert(102, file_1de8b8, condition_1de8a4);
    if (column < 0) Game_Assert(103, file_1de8f8, condition_1de8e0);
    if (row >= region->grid_rows) Game_Assert(104, file_1de954, condition_1de920);
    if (column >= region->grid_cols) Game_Assert(105, file_1de9b4, condition_1de97c);
}
}
