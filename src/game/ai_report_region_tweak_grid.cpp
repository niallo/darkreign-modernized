// LP64 override for src/ai_report_region_tweak_grid.cpp (AI_ReportRegionTweakGrid, RVA 0x8acf0).
// Aligns AiTeamView::rows (+208), cols (+212), and grid (+216) with canonical LP64 AiTeam.
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "game_report.h"
#include "retail_strings.h"

struct AiGridCell {
    unsigned char unknown00[0x38];
    int regionTweakValue;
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
extern const char g_aiReportGridBlankLine1File[];
extern const char g_aiReportGridBlankLine1Fmt[];
extern const char g_aiReportGridBlankLine2File[];
extern const char g_aiReportGridBlankLine2Fmt[];
extern const char g_aiReportGridCellFmt[];
extern const char g_aiReportGridRowFile[];
extern const char g_aiReportGridRowFmt[];
}

extern "C" void __fastcall AI_ReportRegionTweakGrid(int team)
{
    char lineBuf[4192];
    char cellBuf[12];
    AiTeamView *teamView;
    int row;
    int col;

    g_reportFile = DR_STR(g_aiReportGridBlankLine1File, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
    g_reportLine = 2276;
    Game_Report(256, DR_STR(g_aiReportGridBlankLine1Fmt, "\n"));

    g_reportFile = DR_STR(g_aiReportGridBlankLine2File, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
    g_reportLine = 2277;
    Game_Report(256, DR_STR(g_aiReportGridBlankLine2Fmt, "\n"));

    teamView = creditTeams[team];
    for (row = 0; row < teamView->rows; ++row) {
        lineBuf[0] = '\0';
        for (col = 0; col < teamView->cols; ++col) {
            sprintf(cellBuf, DR_STR(g_aiReportGridCellFmt, " %4d"), teamView->grid[row][col]->regionTweakValue);
            strcat(lineBuf, cellBuf);
        }
        g_reportFile = DR_STR(g_aiReportGridRowFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 2292;
        Game_Report(256, DR_STR(g_aiReportGridRowFmt, "  %s\n"), lineBuf);
    }
}
