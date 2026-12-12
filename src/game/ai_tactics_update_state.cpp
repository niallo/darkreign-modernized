// GOG 2.1.0.46 DKREIGN.EXE RVA 0x80440..0x8052e (Endcond.c: Endcond_LoadAIPs).
// Former queue label: @provisional_sub_80440@0.
// Iterates over all 9 teams, logging each team and visiting the team's
// end-condition state list with Endcond_LoadAIPForState for teams of type 1 or 2.

#include "game_report.h"
#include "genllist_types.h"
#include "retail_strings.h"
#include "team_data.h"

struct EndcondTeamState {
    GenList *stateList;
};

typedef int (__fastcall *GenListVisitor)(int data, int index);

extern "C" {
extern EndcondTeamState *g_endcondTeamStates[9];
extern int g_endcondLoadAipTeam;

extern const char g_endcondLoadAipsBeginsFile[];
extern const char g_endcondLoadAipsBeginsMsg[];
extern const char g_endcondLoadAipsCheckFile[];
extern const char g_endcondLoadAipsCheckMsg[];
extern const char g_endcondLoadAipsProcessFile[];
extern const char g_endcondLoadAipsProcessMsg[];
extern const char g_endcondLoadAipsEndsFile[];
extern const char g_endcondLoadAipsEndsMsg[];

int __fastcall GLL_Visit(GenList *gll, GenListVisitor visit);
int __fastcall Endcond_LoadAIPForState(int stateData, int stateIndex);

void __fastcall Endcond_LoadAIPs(void)
{
    int team;

    g_reportFile = DR_STR(g_endcondLoadAipsBeginsFile, "D:\\Dev\\Projects\\DarkReign\\Endcond.c");
    g_reportLine = 2488;
    Game_Report(0x100, DR_STR(g_endcondLoadAipsBeginsMsg, "Endcond_LoadAIPs::Begins\n"));

    for (team = 0; team < 9; ++team) {
        g_reportFile = DR_STR(g_endcondLoadAipsCheckFile, "D:\\Dev\\Projects\\DarkReign\\Endcond.c");
        g_reportLine = 2492;
        Game_Report(0x100, DR_STR(g_endcondLoadAipsCheckMsg, "   checking team %d\n"), team);

        if (g_teamData[team].type == 2 || g_teamData[team].type == 1) {
            if (g_endcondTeamStates[team] && g_endcondTeamStates[team]->stateList) {
                g_reportFile = DR_STR(g_endcondLoadAipsProcessFile, "D:\\Dev\\Projects\\DarkReign\\Endcond.c");
                g_reportLine = 2498;
                Game_Report(0x100, DR_STR(g_endcondLoadAipsProcessMsg, "   calling process team %d\n"), team);

                g_endcondLoadAipTeam = team;
                GLL_Visit(g_endcondTeamStates[team]->stateList, Endcond_LoadAIPForState);
            }
        }
    }

    g_reportFile = DR_STR(g_endcondLoadAipsEndsFile, "D:\\Dev\\Projects\\DarkReign\\Endcond.c");
    g_reportLine = 2504;
    Game_Report(0x100, DR_STR(g_endcondLoadAipsEndsMsg, "Endcond_LoadAIPs::Ends\n"));
}
}
