#include <stdio.h>
#include "retail_strings.h"

// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE
// (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90).
// RVA [0x79970, 0x79c9d) (813 bytes), source unit Ai_team.c / Ai.c.
// Previous queue/provisional symbol: @credits_helper_02@12 (proposed rename to
// @AiTeam_DisplayGridCell@12; called from the AI debug console dispatcher at
// 0x60415).
// Names and aggregate layouts are provisional except where shared headers or
// retail evidence establish them.

struct AiAssignedSquadView {
    int id;                 // 0x00
};

struct AiGridCellView {
    float priority;         // 0x00
    float rawPriority;      // 0x04
    float potential;        // 0x08
    int threat;             // 0x0c
    int reserved10;         // 0x10
    float danger;           // 0x14
    int enemyUnits;         // 0x18
    int groundStrength;     // 0x1c
    int airStrength;        // 0x20
    int nonCombat;          // 0x24
    int ourUnits;           // 0x28
    int reserved2c;         // 0x2c
    float enemyBuildings;   // 0x30
    float ourBuildings;     // 0x34
    int scriptedValue;      // 0x38
    char reserved3c[0x24];  // 0x3c..0x5f
    AiAssignedSquadView *assignedSquad; // 0x60
    int reserved64;         // 0x64
    int goalType;           // 0x68
};

struct AiTeamGridView {
    int number;             // 0x00
    char reserved04[0x80];  // 0x04..0x83
    int rows;               // 0x84
    int cols;               // 0x88
    AiGridCellView ***grid; // 0x8c
    int **inBase;           // 0x90
    int **baseDistance;     // 0x94
    int reserved98;         // 0x98
    int **scouted;          // 0x9c
};

extern "C" {

void __fastcall Progress_DrawRow(const char *text);

// Retail .data string literals in [0x1e9298, 0x1e9514) (30 distinct addresses):
extern char g_aiteamCellInvalidNumberMsg[];   // 0x1e9298: "Invalid Cell Number"
extern char g_aiteamCellNullPtrMsg[];         // 0x1e92ac: "Invalid Cell: NULL Pointer"
extern char g_aiteamCellHeaderFmt[];          // 0x1e92c8: "TEAM %d.  GRIDCELL ( %d, %d):"
extern char g_aiteamCellHeaderBlank1[];       // 0x1e92e8: ""
extern char g_aiteamCellHeaderBlank2[];       // 0x1e92ec: ""
extern char g_aiteamCellGoalNoGoal[];         // 0x1e92f0: "Goal Type: NO_GOAL"
extern char g_aiteamCellGoalDefendBase[];     // 0x1e9304: "Goal Type: DEFEND_BASE"
extern char g_aiteamCellGoalAttackTroops[];   // 0x1e931c: "Goal Type: ATTACK_TROOPS"
extern char g_aiteamCellGoalSeige[];          // 0x1e9338: "Goal Type: SEIGE"
extern char g_aiteamCellGoalExploration[];    // 0x1e934c: "Goal Type: EXPLORATION"
extern char g_aiteamCellGoalManualScript[];   // 0x1e9364: "Goal Type: MANUALLY SCRIPTED"
extern char g_aiteamCellGoalPerimeter[];      // 0x1e9384: "Goal Type: PERIMETER"
extern char g_aiteamCellGoalResource[];       // 0x1e939c: "Goal Type: RESOURCE_GOAL"
extern char g_aiteamCellGoalRecon[];          // 0x1e93b8: "Goal Type: RECON_GOAL"
extern char g_aiteamCellGoalUndefined[];      // 0x1e93d0: "Goal Type: UNDEFINED"
extern char g_aiteamCellPriorityFmt[];        // 0x1e93e8: "Priority: %10.2f"
extern char g_aiteamCellRawPriorityFmt[];     // 0x1e93fc: "Raw Priority: %10.2f"
extern char g_aiteamCellThreatFmt[];          // 0x1e9414: "Threat: %d              Enemy Units:  %d"
extern char g_aiteamCellOurUnitsFmt[];        // 0x1e9440: "Our Units:  %d"
extern char g_aiteamCellStrengthFmt[];        // 0x1e9450: "Ground Strength: %d     Air Strength: %d"
extern char g_aiteamCellNonCombatFmt[];       // 0x1e947c: "Non Combat: %d"
extern char g_aiteamCellBuildingsFmt[];       // 0x1e948c: "Enemy Buildings: %f     Ours: %f"
extern char g_aiteamCellScriptedFmt[];        // 0x1e94b0: "Scripted Value:  %d"
extern char g_aiteamCellDistanceFmt[];        // 0x1e94c4: "Distance from Base: %d"
extern char g_aiteamCellScoutedMsg[];         // 0x1e94dc: "SCOUTED"
extern char g_aiteamCellUnexploredMsg[];      // 0x1e94e4: "UNEXPLORED"
extern char g_aiteamCellInBaseMsg[];          // 0x1e94f0: "IN BASE"
extern char g_aiteamCellSquadNoneMsg[];       // 0x1e94f8: "SQUAD: None"
extern char g_aiteamCellSquadIdFmt[];         // 0x1e9504: "SQUAD: %d"
extern char g_aiteamCellTrailerBlank[];       // 0x1e9510: ""

// GOG 2.1.0.46 DKREIGN.EXE [0x79970, 0x79c9d) (813 bytes).
// Previous provisional symbol: @credits_helper_02@12.
void __fastcall AiTeam_DisplayGridCell(AiTeamGridView *team, int col, int row) {
    char lineBuf[200];
    AiGridCellView *cell;

    if (col < 0 || row < 0 || col >= team->cols || row >= team->rows) {
        Progress_DrawRow(DR_STR(g_aiteamCellInvalidNumberMsg, "Invalid Cell Number"));
        return;
    }

    cell = team->grid[row][col];
    if (cell == 0) {
        Progress_DrawRow(DR_STR(g_aiteamCellNullPtrMsg, "Invalid Cell: NULL Pointer"));
        return;
    }

    sprintf(lineBuf, DR_STR(g_aiteamCellHeaderFmt, "TEAM %d.  GRIDCELL ( %d, %d):"), team->number, col, row);
    Progress_DrawRow(DR_STR(g_aiteamCellHeaderBlank1, ""));
    Progress_DrawRow(lineBuf);
    Progress_DrawRow(DR_STR(g_aiteamCellHeaderBlank2, ""));

    switch (cell->goalType) {
    case 0:
        sprintf(lineBuf, DR_STR(g_aiteamCellGoalNoGoal, "Goal Type: NO_GOAL"));
        break;
    case 1:
        sprintf(lineBuf, DR_STR(g_aiteamCellGoalDefendBase, "Goal Type: DEFEND_BASE"));
        break;
    case 2:
        sprintf(lineBuf, DR_STR(g_aiteamCellGoalAttackTroops, "Goal Type: ATTACK_TROOPS"));
        break;
    case 3:
        sprintf(lineBuf, DR_STR(g_aiteamCellGoalSeige, "Goal Type: SEIGE"));
        break;
    case 4:
        sprintf(lineBuf, DR_STR(g_aiteamCellGoalExploration, "Goal Type: EXPLORATION"));
        break;
    case 5:
        sprintf(lineBuf, DR_STR(g_aiteamCellGoalManualScript, "Goal Type: MANUALLY SCRIPTED"));
        break;
    case 6:
        sprintf(lineBuf, DR_STR(g_aiteamCellGoalPerimeter, "Goal Type: PERIMETER"));
        break;
    case 7:
        sprintf(lineBuf, DR_STR(g_aiteamCellGoalRecon, "Goal Type: RECON_GOAL"));
        break;
    case 8:
        sprintf(lineBuf, DR_STR(g_aiteamCellGoalResource, "Goal Type: RESOURCE_GOAL"));
        break;
    default:
        sprintf(lineBuf, DR_STR(g_aiteamCellGoalUndefined, "Goal Type: UNDEFINED"));
        break;
    }
    Progress_DrawRow(lineBuf);

    sprintf(lineBuf, DR_STR(g_aiteamCellPriorityFmt, "Priority: %10.2f"), cell->priority);
    Progress_DrawRow(lineBuf);

    sprintf(lineBuf, DR_STR(g_aiteamCellRawPriorityFmt, "Raw Priority: %10.2f"), cell->rawPriority);
    Progress_DrawRow(lineBuf);

    sprintf(lineBuf, DR_STR(g_aiteamCellThreatFmt, "Threat: %d              Enemy Units:  %d"), cell->threat, cell->enemyUnits);
    Progress_DrawRow(lineBuf);

    sprintf(lineBuf, DR_STR(g_aiteamCellOurUnitsFmt, "Our Units:  %d"), cell->ourUnits);
    Progress_DrawRow(lineBuf);

    sprintf(lineBuf, DR_STR(g_aiteamCellStrengthFmt, "Ground Strength: %d     Air Strength: %d"), cell->groundStrength, cell->airStrength);
    Progress_DrawRow(lineBuf);

    sprintf(lineBuf, DR_STR(g_aiteamCellNonCombatFmt, "Non Combat: %d"), cell->nonCombat);
    Progress_DrawRow(lineBuf);

    sprintf(lineBuf, DR_STR(g_aiteamCellBuildingsFmt, "Enemy Buildings: %f     Ours: %f"), cell->enemyBuildings, cell->ourBuildings);
    Progress_DrawRow(lineBuf);

    sprintf(lineBuf, DR_STR(g_aiteamCellScriptedFmt, "Scripted Value:  %d"), cell->scriptedValue);
    Progress_DrawRow(lineBuf);

    sprintf(lineBuf, DR_STR(g_aiteamCellDistanceFmt, "Distance from Base: %d"), team->baseDistance[row][col]);
    Progress_DrawRow(lineBuf);

    if (team->scouted[row][col]) {
        sprintf(lineBuf, DR_STR(g_aiteamCellScoutedMsg, "SCOUTED"));
    } else {
        sprintf(lineBuf, DR_STR(g_aiteamCellUnexploredMsg, "UNEXPLORED"));
    }
    Progress_DrawRow(lineBuf);

    if (team->inBase[row][col]) {
        sprintf(lineBuf, DR_STR(g_aiteamCellInBaseMsg, "IN BASE"));
        Progress_DrawRow(lineBuf);
    }

    if (cell->assignedSquad == 0) {
        sprintf(lineBuf, DR_STR(g_aiteamCellSquadNoneMsg, "SQUAD: None"));
    } else {
        sprintf(lineBuf, DR_STR(g_aiteamCellSquadIdFmt, "SQUAD: %d"), cell->assignedSquad->id);
    }
    Progress_DrawRow(lineBuf);
    Progress_DrawRow(DR_STR(g_aiteamCellTrailerBlank, ""));
}

} // extern "C"
