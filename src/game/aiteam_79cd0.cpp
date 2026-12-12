#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "retail_strings.h"

// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE
// (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90).
// RVA [0x79cd0, 0x7a254) (1412 bytes), source unit Ai_team.c / Ai.c.
// Previous queue/provisional symbol: @credits_helper_03@8 (renamed to
// @AiTeam_DisplayMap@8; called from the AI debug console dispatcher at 0x603d7).
// Names and aggregate layouts are provisional except where shared headers or
// retail evidence establish them.

struct AiGridCell {
    int primaryValue;       // 0x00
    int reserved04;         // 0x04
    float potential;        // 0x08
    int threatValue;        // 0x0c
    int reserved10;         // 0x10
    float danger;           // 0x14
    char reserved18[0x48];  // 0x18..0x5f
    int assignedSquad;      // 0x60
    int reserved64;         // 0x64
    int goalType;           // 0x68
    int goalSubType;        // 0x6c
};

struct AiTeamMapView {
    int number;             // 0x00
    char reserved04[0x5c];  // 0x04..0x5f
    double maxPotential;    // 0x60
    double minPotential;    // 0x68
    int maxThreat;          // 0x70
    char reserved74[0x10];  // 0x74..0x83
    int rows;               // 0x84
    int cols;               // 0x88
    AiGridCell ***grid;     // 0x8c
    int **reserved90;       // 0x90
    int **baseDistance;     // 0x94
};

extern "C" {

void __fastcall Progress_DrawRow(const char *text);

// Retail .data string literals in [0x1e9514, 0x1e95e4) (40 distinct addresses):
extern char g_aiteamMapHeaderFmt[];          // 0x1e9514: "MAP for team %d"
extern char g_aiteamMapRowEmpty[];           // 0x1e9524: ""
extern char g_aiteamMapNullCellMsg[];        // 0x1e9528: "Invalid Cell: NULL Pointer"
extern char g_aiteamMapBaseOverflow[];       // 0x1e9544: "*"
extern char g_aiteamMapBaseDigitFmt[];       // 0x1e9548: "%d"
extern char g_aiteamMapDangerHigh[];         // 0x1e954c: "++ "
extern char g_aiteamMapDangerPosFmt[];       // 0x1e9550: "+%d "
extern char g_aiteamMapDangerNegFmt[];       // 0x1e9558: "-%d "
extern char g_aiteamMapDangerLow[];          // 0x1e9560: "-- "
extern char g_aiteamMapGoalNone[];           // 0x1e9564: "_"
extern char g_aiteamMapGoalDefendActive[];   // 0x1e9568: "X"
extern char g_aiteamMapGoalDefendSub[];      // 0x1e956c: "d"
extern char g_aiteamMapGoalDefendOther[];    // 0x1e9570: "D"
extern char g_aiteamMapGoalAttack[];         // 0x1e9574: "A"
extern char g_aiteamMapGoalScript[];         // 0x1e9578: "S"
extern char g_aiteamMapGoalEnemy[];          // 0x1e957c: "E"
extern char g_aiteamMapGoalMove[];           // 0x1e9580: "M"
extern char g_aiteamMapGoalPerimeterSub[];   // 0x1e9584: "p"
extern char g_aiteamMapGoalPerimeter[];      // 0x1e9588: "P"
extern char g_aiteamMapGoalResource[];       // 0x1e958c: "R"
extern char g_aiteamMapGoalExplore[];        // 0x1e9590: "e"
extern char g_aiteamMapGoalDefault[];        // 0x1e9594: "*"
extern char g_aiteamMapThreatFmt[];          // 0x1e9598: "%d"
extern char g_aiteamMapSquadUnassigned[];    // 0x1e959c: "."
extern char g_aiteamMapSquadGoalNone[];      // 0x1e95a0: "_"
extern char g_aiteamMapSquadDefendActive[];  // 0x1e95a4: "X"
extern char g_aiteamMapSquadDefendSub[];     // 0x1e95a8: "d"
extern char g_aiteamMapSquadDefendOther[];   // 0x1e95ac: "D"
extern char g_aiteamMapSquadAttack[];        // 0x1e95b0: "A"
extern char g_aiteamMapSquadScript[];        // 0x1e95b4: "S"
extern char g_aiteamMapSquadEnemy[];         // 0x1e95b8: "E"
extern char g_aiteamMapSquadMove[];          // 0x1e95bc: "M"
extern char g_aiteamMapSquadPerimeterSub[];  // 0x1e95c0: "p"
extern char g_aiteamMapSquadPerimeter[];     // 0x1e95c4: "P"
extern char g_aiteamMapSquadResource[];      // 0x1e95c8: "R"
extern char g_aiteamMapSquadExplore[];       // 0x1e95cc: "e"
extern char g_aiteamMapSquadDefault[];       // 0x1e95d0: "*"
extern char g_aiteamMapPotentialFmt[];       // 0x1e95d4: "%d"
extern char g_aiteamMapPotentialZeroRange[]; // 0x1e95d8: "*"
extern char g_aiteamMapModeDefault[];        // 0x1e95dc: "*"
extern char g_aiteamMapTrailerEmpty[];       // 0x1e95e0: ""

// GOG 2.1.0.46 DKREIGN.EXE [0x79cd0, 0x7a254) (1412 bytes).
// Previous provisional symbol: @credits_helper_03@8.
void __fastcall AiTeam_DisplayMap(AiTeamMapView *team, const char *mode) {
    char lineBuf[200];
    char cellBuf[10];
    int threatVal;
    int potentialVal;
    unsigned char modeChar;
    int row;
    int col;

    modeChar = (unsigned char)mode[0];
    sprintf(lineBuf, DR_STR(g_aiteamMapHeaderFmt, "MAP for team %d"), team->number);
    Progress_DrawRow(lineBuf);

    for (row = 0; row < team->rows; row++) {
        lineBuf[0] = DR_STR(g_aiteamMapRowEmpty, "")[0];
        for (col = 0; col < team->cols; col++) {
            AiGridCell *cell = team->grid[row][col];
            if (cell == 0) {
                Progress_DrawRow(DR_STR(g_aiteamMapNullCellMsg, "Invalid Cell: NULL Pointer"));
                return;
            }

            switch (modeChar) {
            case 'b':
                if (team->baseDistance[row][col] > 9) {
                    sprintf(cellBuf, DR_STR(g_aiteamMapBaseOverflow, "*"));
                } else {
                    sprintf(cellBuf, DR_STR(g_aiteamMapBaseDigitFmt, "%d"), team->baseDistance[row][col]);
                }
                break;

            case 'd':
                if (cell->danger > 9.0f) {
                    sprintf(cellBuf, DR_STR(g_aiteamMapDangerHigh, "++ "));
                } else if (cell->danger >= 0.0f) {
                    sprintf(cellBuf, DR_STR(g_aiteamMapDangerPosFmt, "+%d "), (int)cell->danger);
                } else if (cell->danger >= -9.0f) {
                    sprintf(cellBuf, DR_STR(g_aiteamMapDangerNegFmt, "-%d "), abs((int)cell->danger));
                } else {
                    sprintf(cellBuf, DR_STR(g_aiteamMapDangerLow, "-- "));
                }
                break;

            case 'g':
                switch (cell->goalType) {
                case 0:
                    sprintf(cellBuf, DR_STR(g_aiteamMapGoalNone, "_"));
                    break;
                case 1:
                    if (cell->goalSubType == 1) {
                        sprintf(cellBuf, DR_STR(g_aiteamMapGoalDefendActive, "X"));
                    } else if (cell->goalSubType == 2) {
                        sprintf(cellBuf, DR_STR(g_aiteamMapGoalDefendSub, "d"));
                    } else {
                        sprintf(cellBuf, DR_STR(g_aiteamMapGoalDefendOther, "D"));
                    }
                    break;
                case 2:
                    sprintf(cellBuf, DR_STR(g_aiteamMapGoalAttack, "A"));
                    break;
                case 3:
                    sprintf(cellBuf, DR_STR(g_aiteamMapGoalScript, "S"));
                    break;
                case 4:
                    sprintf(cellBuf, DR_STR(g_aiteamMapGoalEnemy, "E"));
                    break;
                case 5:
                    sprintf(cellBuf, DR_STR(g_aiteamMapGoalMove, "M"));
                    break;
                case 6:
                    if (cell->goalSubType == 2) {
                        sprintf(cellBuf, DR_STR(g_aiteamMapGoalPerimeterSub, "p"));
                    } else {
                        sprintf(cellBuf, DR_STR(g_aiteamMapGoalPerimeter, "P"));
                    }
                    break;
                case 8:
                    sprintf(cellBuf, DR_STR(g_aiteamMapGoalResource, "R"));
                    break;
                case 7:
                    sprintf(cellBuf, DR_STR(g_aiteamMapGoalExplore, "e"));
                    break;
                default:
                    sprintf(cellBuf, DR_STR(g_aiteamMapGoalDefault, "*"));
                    break;
                }
                break;

            case 't': {
                int maxThreat;
                threatVal = cell->threatValue;
                if (threatVal < 0) {
                    threatVal = 0;
                }
                maxThreat = team->maxThreat;
                if (threatVal > maxThreat) {
                    threatVal = maxThreat;
                }
                if (maxThreat != 0) {
                    threatVal = (threatVal * 9) / maxThreat;
                }
                sprintf(cellBuf, DR_STR(g_aiteamMapThreatFmt, "%d"), threatVal);
                break;
            }

            case 's':
                if (cell->assignedSquad == 0) {
                    sprintf(cellBuf, DR_STR(g_aiteamMapSquadUnassigned, "."), threatVal);
                } else {
                    switch (cell->goalType) {
                    case 0:
                        sprintf(cellBuf, DR_STR(g_aiteamMapSquadGoalNone, "_"));
                        break;
                    case 1:
                        if (cell->goalSubType == 1) {
                            sprintf(cellBuf, DR_STR(g_aiteamMapSquadDefendActive, "X"));
                        } else if (cell->goalSubType == 2) {
                            sprintf(cellBuf, DR_STR(g_aiteamMapSquadDefendSub, "d"));
                        } else {
                            sprintf(cellBuf, DR_STR(g_aiteamMapSquadDefendOther, "D"));
                        }
                        break;
                    case 2:
                        sprintf(cellBuf, DR_STR(g_aiteamMapSquadAttack, "A"));
                        break;
                    case 3:
                        sprintf(cellBuf, DR_STR(g_aiteamMapSquadScript, "S"));
                        break;
                    case 4:
                        sprintf(cellBuf, DR_STR(g_aiteamMapSquadEnemy, "E"));
                        break;
                    case 5:
                        sprintf(cellBuf, DR_STR(g_aiteamMapSquadMove, "M"));
                        break;
                    case 6:
                        if (cell->goalSubType == 2) {
                            sprintf(cellBuf, DR_STR(g_aiteamMapSquadPerimeterSub, "p"));
                        } else {
                            sprintf(cellBuf, DR_STR(g_aiteamMapSquadPerimeter, "P"));
                        }
                        break;
                    case 8:
                        sprintf(cellBuf, DR_STR(g_aiteamMapSquadResource, "R"));
                        break;
                    case 7:
                        sprintf(cellBuf, DR_STR(g_aiteamMapSquadExplore, "e"));
                        break;
                    default:
                        sprintf(cellBuf, DR_STR(g_aiteamMapSquadDefault, "*"));
                        break;
                    }
                }
                break;

            case 'p': {
                int potentialRange;
                potentialVal = (int)(-team->minPotential) + (int)cell->potential;
                if (potentialVal < 0) {
                    potentialVal = 0;
                }
                potentialRange = (int)(team->maxPotential - team->minPotential);
                if (potentialVal > potentialRange) {
                    potentialVal = potentialRange;
                }
                if (potentialRange != 0) {
                    potentialVal = (potentialVal * 9) / potentialRange;
                    sprintf(cellBuf, DR_STR(g_aiteamMapPotentialFmt, "%d"), potentialVal);
                } else {
                    sprintf(cellBuf, DR_STR(g_aiteamMapPotentialZeroRange, "*"));
                }
                break;
            }

            default:
                sprintf(cellBuf, DR_STR(g_aiteamMapModeDefault, "*"), potentialVal);
                break;
            }

            strcat(lineBuf, cellBuf);
        }
        Progress_DrawRow(lineBuf);
    }

    Progress_DrawRow(DR_STR(g_aiteamMapTrailerEmpty, ""));
}

}
