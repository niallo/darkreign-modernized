// LP64 override for src/ai_squad_plan_helper.cpp (AiSquadPlan_ComputeMatch).
// Uses LP64 grassfire grid offsets matching port/overrides/ai_team_init_grassfire_grids.cpp:
// contestedGrid (base_distance) = 160, visibilityGrid (coverage_mask) = 176,
// frontierGrid (coverage_distance) = 184.

struct AiPlanContext;

struct AiGridCell {
    unsigned char unknown00[0x0c];
    int friendlyPresence;       // +0x0c
    unsigned char unknown10[0x1c];
    int objectiveCount;         // +0x2c
    float enemyThreat;          // +0x30
    float friendlyStrength;     // +0x34
    int structureCount;         // +0x38
    unsigned char unknown3c[0x2c];
    int matchRole;              // +0x68
};

struct AiTeamPlanState {
#ifdef DR_PORT_LP64
    unsigned char unknown00[160];
    int **contestedGrid;        // LP64: 160 (base_distance)
    unsigned char unknown98[8]; // LP64: 168 (max_base_distance + pad)
    int **visibilityGrid;       // LP64: 176 (coverage_mask)
    int **frontierGrid;         // LP64: 184 (coverage_distance)
#else
    unsigned char unknown00[0x94];
    int **contestedGrid;        // +0x94
    unsigned char unknown98[0x04];
    int **visibilityGrid;       // +0x9c
    int **frontierGrid;         // +0xa0
#endif
};

extern "C" void __fastcall AiSquadPlan_ComputeMatch(
    AiPlanContext *,
    AiTeamPlanState *team,
    AiGridCell *cell,
    int row,
    int col) {
    int visibility = team->visibilityGrid[row][col];
    int beyondFrontier = (team->frontierGrid[row][col] > 1);
    int isContested;

    if (visibility == 0) {
        if (beyondFrontier) {
            cell->matchRole = 0;
        } else {
            cell->matchRole = 4;
        }
    } else {
        isContested = (team->contestedGrid[row][col] == 1);
        if (cell->friendlyPresence == 0 &&
            cell->friendlyStrength == 0.0f &&
            cell->enemyThreat == 0.0f &&
            cell->objectiveCount == 0 &&
            visibility == 1 &&
            cell->structureCount == 0 &&
            !isContested) {
            cell->matchRole = 0;
        } else if (cell->enemyThreat > 0.0f) {
            cell->matchRole = 3;
        } else if (cell->friendlyPresence == 0 && cell->friendlyStrength > 0.0f) {
            cell->matchRole = 1;
        } else if (cell->friendlyPresence > 0) {
            cell->matchRole = 2;
        } else if (cell->objectiveCount > 0) {
            cell->matchRole = 8;
        } else if (cell->structureCount > 0) {
            cell->matchRole = 5;
        } else if (isContested) {
            cell->matchRole = 6;
        } else if (visibility == 2) {
            cell->matchRole = 7;
        } else {
            cell->matchRole = 0;
        }
    }
}
