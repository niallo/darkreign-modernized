#include "dr_types.h"
// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x77d20, 0x77ffb) (731 bytes).
// Original source unit clue: D:\Dev\Projects\DarkReign\Ai_team.c (lines 560, 568..571).
// Queue symbol provenance: @provisional_sub_77d20@20.
// Surveys a single unit into an AI team's strategic target grid:
//   - bounds-checks unit and grid coordinates
//   - optionally reveals a disguised enemy unit if its cell is covered
//   - for visible/eligible enemy units, increments cell & total enemy counts,
//     accumulates unit weight by kind (RVA 0x6d210), and updates max enemies in a cell
//   - for friendly/allied/neutral units, increments cell non-enemy count and, for own
//     or allied units, marks coverage cells within seeingRange around the unit.
// Local AI struct layouts are provisional beyond observed offsets.

#include <stddef.h>

#include "retail_strings.h"
#include "team_data.h"
#include "unit_full.h"
#include "unit_type.h"

struct AiStrategyMap {
    unsigned char unknown00[80]; // LP64: 9*8 + rows(4) + cols(4) = 80
    int grid_cell_size;
};

struct AiTeamProfile {
    unsigned char unknown00[0x10];
    int spyDetectionChance;
};

struct AiStrategicCell {
    unsigned char unknown00[0x18];
    int enemyUnitCount;
    int enemyOtherKindWeight;
    int enemyKindZeroWeight;
    unsigned char unknown24[0x04];
    int friendlyUnitCount;
};

struct AiStrategicTargets {
    int **coverage;           // LP64: 176 (coverage_mask)
    unsigned char pad184[204 - 184];
    int max_my_buildings;     // LP64: 204
    int grid_rows;            // LP64: 208
    int grid_columns;         // LP64: 212
    AiStrategicCell ***cells; // LP64: 216
};

struct AiTeam {
    int number;
    unsigned char unknown04[136 - 4];
    AiTeamProfile *profile;   // LP64: 136
    unsigned char unknown4c[176 - 144];
    AiStrategicTargets strategic_targets; // LP64: 176
};

DR_I386_SIZE_CHECK(AiStrategyMapCellSizeCheck, offsetof(AiStrategyMap, grid_cell_size) == 0x2c);
DR_I386_SIZE_CHECK(AiTeamProfileSpyCheck, offsetof(AiTeamProfile, spyDetectionChance) == 0x10);
DR_I386_SIZE_CHECK(AiStrategicCellEnemyCountCheck, offsetof(AiStrategicCell, enemyUnitCount) == 0x18);
DR_I386_SIZE_CHECK(AiStrategicCellOtherWeightCheck, offsetof(AiStrategicCell, enemyOtherKindWeight) == 0x1c);
DR_I386_SIZE_CHECK(AiStrategicCellKindZeroWeightCheck, offsetof(AiStrategicCell, enemyKindZeroWeight) == 0x20);
DR_I386_SIZE_CHECK(AiStrategicCellFriendlyCountCheck, offsetof(AiStrategicCell, friendlyUnitCount) == 0x28);
DR_I386_SIZE_CHECK(AiTeamProfileOffsetCheck, offsetof(AiTeam, profile) == 0x48);
DR_I386_SIZE_CHECK(AiTeamTargetsOffsetCheck, offsetof(AiTeam, strategic_targets) == 0x80);
DR_I386_SIZE_CHECK(AiTeamRowsOffsetCheck, offsetof(AiTeam, strategic_targets.grid_rows) == 0x84);
DR_I386_SIZE_CHECK(AiTeamColsOffsetCheck, offsetof(AiTeam, strategic_targets.grid_columns) == 0x88);
DR_I386_SIZE_CHECK(AiTeamCellsOffsetCheck, offsetof(AiTeam, strategic_targets.cells) == 0x8c);
DR_I386_SIZE_CHECK(AiTeamCoverageOffsetCheck, offsetof(AiTeam, strategic_targets.coverage) == 0x9c);

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740
int __fastcall SquadMember_Weight(SquadMember *unit, AiTeam *team);             // RVA 0x5bb00
int __fastcall provisional_sub_6d210(SquadMember *unit);                              // RVA 0x6d210 (provisional_sub_6d210)
int __fastcall Random_NextLevelSeeded(int range);                               // RVA 0x94690

// Externally bound retail .data string symbols (Ai_team.c lines 560, 568..571).
extern const char g_aiTeamSurveyCondUnit[];       // RVA 0x1e89a4 ("unit")
extern const char g_aiTeamSurveyFileLine560[];    // RVA 0x1e89ac ("D:\\Dev\\Projects\\DarkReign\\Ai_team.c")
extern const char g_aiTeamSurveyCondRowNonNeg[];  // RVA 0x1e89d0 ("gridrow >= 0")
extern const char g_aiTeamSurveyFileLine568[];    // RVA 0x1e89e0 ("D:\\Dev\\Projects\\DarkReign\\Ai_team.c")
extern const char g_aiTeamSurveyCondColNonNeg[];  // RVA 0x1e8a04 ("gridcolumn >= 0")
extern const char g_aiTeamSurveyFileLine569[];    // RVA 0x1e8a14 ("D:\\Dev\\Projects\\DarkReign\\Ai_team.c")
extern const char g_aiTeamSurveyCondRowInRange[]; // RVA 0x1e8a38 ("gridrow < team->strategic_targets.grid_rows")
extern const char g_aiTeamSurveyFileLine570[];    // RVA 0x1e8a64 ("D:\\Dev\\Projects\\DarkReign\\Ai_team.c")
extern const char g_aiTeamSurveyCondColInRange[]; // RVA 0x1e8a88 ("gridcolumn < team->strategic_targets.grid_columns")
extern const char g_aiTeamSurveyFileLine571[];    // RVA 0x1e8abc ("D:\\Dev\\Projects\\DarkReign\\Ai_team.c")
}

extern "C" void __fastcall AiTeam_SurveyUnit(
    AiStrategyMap *strategyMap,
    SquadMember *unit,
    AiTeam *team,
    int *enemyCount,
    int *maxEnemiesInCell)
{
    if (!unit)
        DR_ASSERT_AT(560, g_aiTeamSurveyFileLine560, g_aiTeamSurveyCondUnit, "unit");

    int gridrow = unit->y / strategyMap->grid_cell_size;
    int gridcolumn = unit->x / strategyMap->grid_cell_size;

    if (gridrow < 0)
        DR_ASSERT_AT(568, g_aiTeamSurveyFileLine568, g_aiTeamSurveyCondRowNonNeg, "gridrow >= 0");
    if (gridcolumn < 0)
        DR_ASSERT_AT(569, g_aiTeamSurveyFileLine569, g_aiTeamSurveyCondColNonNeg, "gridcolumn >= 0");
    if (gridrow >= team->strategic_targets.grid_rows)
        DR_ASSERT_AT(570, g_aiTeamSurveyFileLine570, g_aiTeamSurveyCondRowInRange, "gridrow < team->strategic_targets.grid_rows");
    if (gridcolumn >= team->strategic_targets.grid_columns)
        DR_ASSERT_AT(571, g_aiTeamSurveyFileLine571, g_aiTeamSurveyCondColInRange, "gridcolumn < team->strategic_targets.grid_columns");

    AiStrategicCell *cell = team->strategic_targets.cells[gridrow][gridcolumn];

    if (team->strategic_targets.coverage[gridrow][gridcolumn] != 0 &&
        g_teamData[team->number].relationships[unit->teamIndex] == 1 &&
        unit->displayTeamForViewer[team->number] != unit->teamIndex &&
        Random_NextLevelSeeded(team->profile->spyDetectionChance) == 1)
    {
        unit->displayTeamForViewer[team->number] = unit->teamIndex;
    }

    if (unit->teamIndex != team->number &&
        g_teamData[team->number].relationships[unit->teamIndex] == 1)
    {
        int cov = team->strategic_targets.coverage[gridrow][gridcolumn];
        if (cov != 1 && cov != 2)
            return;
        if ((unit->flags & 0xc) != 0)
            return;
        if (unit->specialMode == 3 || unit->specialMode == 2)
            return;
        if (unit->field08 == 4)
            return;

        ++cell->enemyUnitCount;
        ++(*enemyCount);

        int weight = SquadMember_Weight(unit, team);
        if (provisional_sub_6d210(unit))
            cell->enemyKindZeroWeight += weight;
        else
            cell->enemyOtherKindWeight += weight;

        if (*maxEnemiesInCell < cell->enemyUnitCount)
            *maxEnemiesInCell = cell->enemyUnitCount;
        return;
    }

    ++cell->friendlyUnitCount;

    if (g_teamData[team->number].relationships[unit->teamIndex] == 4 ||
        unit->teamIndex == team->number)
    {
        int radius = unit->type->seeingRange;
        int centerRow = unit->y;
        int centerCol = unit->x;

        int left = (centerCol - radius) / 8;
        if (left < 0)
            left = 0;
        int right = (centerCol + radius) / 8;
        if (right >= team->strategic_targets.grid_columns)
            right = team->strategic_targets.grid_columns - 1;

        int top = (centerRow - radius) / 8;
        if (top < 0)
            top = 0;
        int bottom = (centerRow + radius) / 8;
        if (bottom >= team->strategic_targets.grid_rows)
            bottom = team->strategic_targets.grid_rows - 1;

        for (int y = top; y <= bottom; ++y) {
            for (int x = left; x <= right; ++x) {
                team->strategic_targets.coverage[y][x] = 1;
            }
        }
    }
}
