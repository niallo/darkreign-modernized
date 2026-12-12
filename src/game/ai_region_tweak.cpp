// LP64 override for src/ai_region_tweak.cpp (AI_RegionTweak, RVA 0x8ae60).
// Aligns AiTeamView::rows (+208), cols (+212), and grid (+216) with canonical LP64 AiTeam.
#include "game_report.h"
#include "retail_strings.h"
#include "team_data.h"
#include <stddef.h>

struct AiGridCell {
    unsigned char unknown00[0x38];
    int regionTweakValue;
    int regionTweakArg1;
    int regionTweakArg2;
};

struct AiTeamView {
#ifdef DR_PORT_LP64
    unsigned char unknown00[208];
#else
    unsigned char unknown00[0x84];
#endif
    int rows;
    int cols;
    AiGridCell ***grid;
};

#ifdef DR_PORT_LP64
static_assert(offsetof(AiTeamView, rows) == 208, "LP64 rows");
static_assert(offsetof(AiTeamView, cols) == 212, "LP64 cols");
static_assert(offsetof(AiTeamView, grid) == 216, "LP64 grid");
#endif

extern "C" {
extern AiTeamView **creditTeams;
extern const char retail_source_path_001ecf48[];
extern const char retail_source_path_001ecfa0[];

void __fastcall AI_ReportRegionTweakGrid(int team);
}

extern "C" void __fastcall AI_RegionTweak(
    int team,
    int value,
    int tweakArg1,
    int tweakArg2,
    int x1,
    int y1,
    int x2,
    int y2)
{
    if (g_teamData[team].type != 2) {
        return;
    }

    g_reportFile = DR_STR(retail_source_path_001ecf48, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
    g_reportLine = 2319;
    Game_Report(
        256,
        "AI_RegionTweak team %d, value %d (%d, %d) -> (%d, %d)\n",
        team,
        value,
        x1,
        y1,
        x2,
        y2);

    AiTeamView *teamView = creditTeams[team];

    int minCol = x1 / 8;
    if (minCol < 0) {
        minCol = 0;
    }

    int minRow = y1 / 8;
    if (minRow < 0) {
        minRow = 0;
    }

    int maxCol = x2 / 8;
    if (maxCol >= teamView->cols) {
        maxCol = teamView->cols - 1;
    }

    int maxRow = y2 / 8;
    if (maxRow >= teamView->rows) {
        maxRow = teamView->rows - 1;
    }

    for (int row = minRow; row <= maxRow; ++row) {
        for (int col = minCol; col <= maxCol; ++col) {
            AiGridCell *cell = teamView->grid[row][col];
            cell->regionTweakValue = value;
            cell->regionTweakArg1 = tweakArg1;
            cell->regionTweakArg2 = tweakArg2;
        }
    }

    AI_ReportRegionTweakGrid(team);

    g_reportFile = DR_STR(retail_source_path_001ecfa0, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
    g_reportLine = 2357;
    Game_Report(256, "AI_RegionTweak Ends");
}
