// GOG 2.1.0.46 DKREIGN.EXE RVA 0x8ea10, formerly provisional_sub_8ea10.
// Save.c lines 1302-1306: report the second counter for every save type.
// Original function name is unknown. Descriptor layout comes from the shared owner.
#include "save_type_descriptor.h"
#include "game_report.h"
#include "retail_strings.h"
extern "C" {
extern const char retail_source_path_001eefbc[], retail_source_path_001ef014[], retail_source_path_001ef04c[];
extern const char g_saveStatsDividerTop[], g_saveStatsDividerBottom[], g_saveStatsBlockFormat[];
}
extern "C" void __fastcall Save_ReportTypeBlockCounts() {
    g_reportFile = DR_STR(retail_source_path_001eefbc, "D:\\Dev\\Projects\\DarkReign\\Save.c");
    g_reportLine = 1302;
    Game_Report(128, DR_STR(g_saveStatsDividerTop, "-------------------------------------------------"));
    for (const auto &descriptor : g_saveTypeDescriptors) {
        const unsigned count = descriptor.counts[1];
        if (!count) continue;
        g_reportFile = DR_STR(retail_source_path_001ef014, "D:\\Dev\\Projects\\DarkReign\\Save.c");
        g_reportLine = 1305;
        Game_Report(128, DR_STR(g_saveStatsBlockFormat, "%4d %s blocks (%d)"),
                    count, descriptor.name, descriptor.size);
    }
    g_reportFile = DR_STR(retail_source_path_001ef04c, "D:\\Dev\\Projects\\DarkReign\\Save.c");
    g_reportLine = 1306;
    Game_Report(128, DR_STR(g_saveStatsDividerBottom, "-------------------------------------------------"));
}
