// LP64 override for src/unit_path_cost.cpp (provisional_sub_61f0).
// Aligns PathGridRootView (AiStrategyMap) and PathMapView (AiTeam::cells @ 216) to LP64.
#include "unit.h"
#include "unit_type.h"
#include "team_data.h"
#include <stdlib.h>

struct PathEffectsView {
    unsigned char unknown00[0x161];
    unsigned char costClass;
};
struct PathCellView {
    unsigned char unknown00[0x14];
    float modifier;
};
struct PathMapView {
    unsigned char unknown00[216]; // AiTeam::cells at offset 216 on LP64
    PathCellView ***rows;
};
struct PathGridRootView {
    PathMapView *maps[9];
    int rows;
    int cols;
    unsigned tileSize;
};
extern "C" {
extern const char retail_source_path_001c3968[];
unsigned __fastcall Line_HypotenuseAt(int, int, const char *, int);
extern float pathCostByClass[];
extern PathGridRootView *creditTeams;
}

extern "C" int __fastcall provisional_sub_61f0(SquadMember *unit, int fromX,
        int fromY, unsigned toX, unsigned toY, int unused) {
    int deltaX = abs((int)toX - fromX);
    int deltaY = abs((int)toY - fromY);
    float cost = (float)Line_HypotenuseAt(deltaX,
        deltaY, retail_source_path_001c3968, 702) *
        pathCostByClass[reinterpret_cast<PathEffectsView *>(unit->type->effects)->costClass] * 0.01f;
    if (g_teamData[unit->teamIndex].type == 2) {
        PathCellView *cell = creditTeams->maps[unit->teamIndex]->rows
            [toY / creditTeams->tileSize][toX / creditTeams->tileSize];
        if (cell->modifier < 0.0f)
            cost *= -cell->modifier;
    }
    return (int)cost;
}
