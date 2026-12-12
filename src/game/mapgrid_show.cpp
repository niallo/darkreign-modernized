// Retail provenance: GOG 2.1.0.46 DKREIGN.EXE, Mapgrid.c
// RVA 0x1ec90..0x1ee35 (421 bytes), provisional_sub_1ec90 -> Mapgrid_Show
// Profile: vc42-squad

#include "unit.h"
#include "game_report.h"
#include "retail_strings.h"

struct MapgridLinks {
    SquadMember *next;
    SquadMember *previous;
};

static inline MapgridLinks &mapgridUnitLinks(SquadMember *unit) {
    return *reinterpret_cast<MapgridLinks *>(reinterpret_cast<char *>(unit) + 0x224);
}

struct MapgridCell {
    int counts[9];
    char unknown24[0x48 - 0x24];
    SquadMember *heads[9];
    char unknown6c[0xa0 - 0x6c];
    SquadMember *classes[9][16];
    char unknown2e0[0x75c - 0xa0 - 9 * 64];
};

extern "C" {
extern MapgridCell **g_mapgridRows;
extern int g_mapgridWidth;
extern int g_mapgridHeight;

// Retail .data string symbols (missing underscore-prefixed bindings in config/bindings.json):
extern const char g_mapgridShowHeaderFile[];    // 0x1ce744 (retail_source_path_001ce744): "D:\\Dev\\Projects\\DarkReign\\Mapgrid.c"
extern const char g_mapgridShowHeaderMsg[];     // 0x1ce768: "Mapgrid_Show:"
extern const char g_mapgridShowCellFile[];      // 0x1ce778 (retail_source_path_001ce778): "D:\\Dev\\Projects\\DarkReign\\Mapgrid.c"
extern const char g_mapgridShowCellFmt[];       // 0x1ce79c: " grid[%d][%d], team=%d, nrunits=%d, units="
extern const char g_mapgridShowUnitFile[];      // 0x1ce7c8 (retail_source_path_001ce7c8): "D:\\Dev\\Projects\\DarkReign\\Mapgrid.c"
extern const char g_mapgridShowUnitFmt[];       // 0x1ce7ec: "  id=%d, u=%08x"
extern const char g_mapgridShowOverflowFile[];  // 0x1ce7fc (retail_source_path_001ce7fc): "D:\\Dev\\Projects\\DarkReign\\Mapgrid.c"
extern const char g_mapgridShowOverflowMsg[];   // 0x1ce820: "  ERROR!! too many units!!!\n"
extern const char g_mapgridShowMismatchFile[];  // 0x1ce840 (retail_source_path_001ce840): "D:\\Dev\\Projects\\DarkReign\\Mapgrid.c"
extern const char g_mapgridShowMismatchFmt[];   // 0x1ce864: "  ERROR!! found %d units but expecting %d!!!\n"
}

extern "C" void __fastcall Mapgrid_Show() {
    g_reportFile = DR_STR(g_mapgridShowHeaderFile, "D:\\Dev\\Projects\\DarkReign\\Mapgrid.c");
    g_reportLine = 1289;
    Game_Report(64, DR_STR(g_mapgridShowHeaderMsg, "Mapgrid_Show:"));

    if (!g_mapgridRows) {
        return;
    }

    for (int y = 0; y < g_mapgridHeight; ++y) {
        for (int x = 0; x < g_mapgridWidth; ++x) {
            MapgridCell *cell = &g_mapgridRows[y][x];
            for (int team = 0; team < 9; ++team) {
                int foundCount = 0;
                int limit = 257;

                g_reportFile = DR_STR(g_mapgridShowCellFile, "D:\\Dev\\Projects\\DarkReign\\Mapgrid.c");
                g_reportLine = 1303;
                Game_Report(
                    64,
                    DR_STR(g_mapgridShowCellFmt, " grid[%d][%d], team=%d, nrunits=%d, units="),
                    y,
                    x,
                    team,
                    cell->counts[team]);

                SquadMember *unit = cell->heads[team];
                while (unit && limit--) {
                    ++foundCount;
                    g_reportFile = DR_STR(g_mapgridShowUnitFile, "D:\\Dev\\Projects\\DarkReign\\Mapgrid.c");
                    g_reportLine = 1308;
                    Game_Report(
                        64,
                        DR_STR(g_mapgridShowUnitFmt, "  id=%d, u=%08x"),
                        unit->id,
                        unit);
                    unit = mapgridUnitLinks(unit).next;
                }

                if (limit <= 0) {
                    g_reportFile = DR_STR(g_mapgridShowOverflowFile, "D:\\Dev\\Projects\\DarkReign\\Mapgrid.c");
                    g_reportLine = 1313;
                    Game_Report(
                        64,
                        DR_STR(g_mapgridShowOverflowMsg, "  ERROR!! too many units!!!\n"));
                }

                if (cell->counts[team] != foundCount) {
                    g_reportFile = DR_STR(g_mapgridShowMismatchFile, "D:\\Dev\\Projects\\DarkReign\\Mapgrid.c");
                    g_reportLine = 1317;
                    Game_Report(
                        64,
                        DR_STR(g_mapgridShowMismatchFmt, "  ERROR!! found %d units but expecting %d!!!\n"),
                        foundCount,
                        cell->counts[team]);
                }
            }
        }
    }
}
