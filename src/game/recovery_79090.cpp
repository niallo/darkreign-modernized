// GOG 2.1.0.46 DKREIGN.EXE RVA [0x79090, 0x7913e).
// Queue provenance: provisional_sub_79090. Ai_team.c lines 1393-1406.
// Name follows the diagnostic text; original linkage spelling is unknown.
#include "retail_strings.h"
struct AiTeam;
// Leading map layout agrees with the recovered grouping callee at RVA 0x78ec0.
struct AiTeamMap { AiTeam *teams[9]; };
extern "C" {
extern const char *g_reportFile;
extern int g_reportLine;
extern const char retail_source_path_001e9004[], retail_source_path_001e9060[];
extern const char retail_source_path_001e90ac[], retail_source_path_001e90dc[];
extern const char retail_source_path_001e9100[];
extern const char g_aiTeamInitStrategiesBegin[], g_aiTeamInitStrategiesEnd[];
extern const char g_aiTeamInitMapAssert[], g_aiTeamInitIndexAssert[], g_aiTeamInitTeamAssert[];
void __cdecl Game_Report(int category, const char *format, ...);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall AiTeam_GroupUnassignedUnitsIntoSquads(AiTeamMap *map, AiTeam *team);
}
extern "C" void __fastcall AiTeam_InitAllTeamsStrategies(AiTeamMap *map, int team) {
    g_reportFile = DR_STR(retail_source_path_001e9004, "D:\\Dev\\Projects\\DarkReign\\Ai_team.c");
    g_reportLine = 1393;
    Game_Report(256, DR_STR(g_aiTeamInitStrategiesBegin, "AI_Team::Init_All_Teams_Strategies    Begins\n"));
    if (!map) DR_ASSERT_AT(1395, retail_source_path_001e9060, g_aiTeamInitMapAssert, "the_map");
    if (team < 0 || team >= 9) DR_ASSERT_AT(1396, retail_source_path_001e90ac, g_aiTeamInitIndexAssert, "(team >= 0) && (team < TEAM_MAXTEAMS)");
    AiTeam *selectedTeam = map->teams[team];
    if (!selectedTeam) DR_ASSERT_AT(1398, retail_source_path_001e90dc, g_aiTeamInitTeamAssert, "the_team");
    AiTeam_GroupUnassignedUnitsIntoSquads(map, selectedTeam);
    g_reportFile = DR_STR(retail_source_path_001e9100, "D:\\Dev\\Projects\\DarkReign\\Ai_team.c");
    g_reportLine = 1406;
    Game_Report(256, DR_STR(g_aiTeamInitStrategiesEnd, "AI_Team::Init_All_Teams_Strategies    Ends\n"));
}
