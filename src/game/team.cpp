#include <stddef.h>
#include "team_data.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
TeamData g_teamData[9];

extern const char g_teamMutualFirstCondition[] = "team1>=0 && team1<TEAM_MAXTEAMS";
extern const char g_teamMutualFirstFile[] = "D:\\Dev\\Projects\\DarkReign\\Team.c";
extern const char g_teamMutualSecondCondition[] = "team2>=0 && team2<TEAM_MAXTEAMS";
extern const char g_teamMutualSecondFile[] = "D:\\Dev\\Projects\\DarkReign\\Team.c";
extern const char g_teamDirectionalFirstCondition[] = "team1>=0 && team1<TEAM_MAXTEAMS";
extern const char g_teamDirectionalFirstFile[] = "D:\\Dev\\Projects\\DarkReign\\Team.c";
extern const char g_teamDirectionalSecondCondition[] = "team2>=0 && team2<TEAM_MAXTEAMS";
extern const char g_teamDirectionalSecondFile[] = "D:\\Dev\\Projects\\DarkReign\\Team.c";
extern const char g_teamCompareFirstCondition[] = "team1>=0 && team1<TEAM_MAXTEAMS";
extern const char g_teamCompareFirstFile[] = "D:\\Dev\\Projects\\DarkReign\\Team.c";
extern const char g_teamCompareSecondCondition[] = "team2>=0 && team2<TEAM_MAXTEAMS";
extern const char g_teamCompareSecondFile[] = "D:\\Dev\\Projects\\DarkReign\\Team.c";
}

extern "C" int __fastcall Team_GetMutualRelationship(int first, int second) {
    if (first < 0 || first >= 9)
        Game_Assert(42, g_teamMutualFirstFile, g_teamMutualFirstCondition);
    if (second < 0 || second >= 9)
        Game_Assert(43, g_teamMutualSecondFile, g_teamMutualSecondCondition);
    int one = g_teamData[first].relationships[second];
    int other = g_teamData[second].relationships[first];
    return one < other ? one : other;
}

extern "C" int __fastcall Team_GetRelationship(int first, int second) {
    if (first < 0 || first >= 9)
        Game_Assert(54, g_teamDirectionalFirstFile, g_teamDirectionalFirstCondition);
    if (second < 0 || second >= 9)
        Game_Assert(55, g_teamDirectionalSecondFile, g_teamDirectionalSecondCondition);
    return g_teamData[first].relationships[second];
}

extern "C" unsigned char __fastcall Team_HasMutualRelationship(int first, int second, int relationship) {
    if (first < 0 || first >= 9)
        Game_Assert(64, g_teamCompareFirstFile, g_teamCompareFirstCondition);
    if (second < 0 || second >= 9)
        Game_Assert(65, g_teamCompareSecondFile, g_teamCompareSecondCondition);
    if (g_teamData[first].relationships[second] == relationship &&
        g_teamData[second].relationships[first] == relationship)
        return 1;
    return 0;
}
extern "C" {
void __fastcall Units_RefreshTeamRelations(int team);
void __fastcall Build_RefreshTeamRelations(int team);
extern const char g_teamSetFirstCondition[] = "team1>=0 && team1<TEAM_MAXTEAMS";
extern const char g_teamSetFirstFile[] = "D:\\Dev\\Projects\\DarkReign\\Team.c";
extern const char g_teamSetSecondCondition[] = "team2>=0 && team2<TEAM_MAXTEAMS";
extern const char g_teamSetSecondFile[] = "D:\\Dev\\Projects\\DarkReign\\Team.c";
}

extern "C" void __fastcall Team_SetRelationship(int first, int second, int relationship) {
    if (first < 0 || first >= 9)
        Game_Assert(75, g_teamSetFirstFile, g_teamSetFirstCondition);
    if (second < 0 || second >= 9)
        Game_Assert(76, g_teamSetSecondFile, g_teamSetSecondCondition);
    int effective = 4;
    if (second != first)
        effective = relationship;
    if (first >= 8 || second >= 8)
        effective = 2;
    unsigned char *table = reinterpret_cast<unsigned char *>(&g_teamData);
    int index = first * (sizeof(TeamData) / sizeof(int)) + second;
    *reinterpret_cast<int *>(table + offsetof(TeamData, relationships) + index * sizeof(int)) = effective;
    Units_RefreshTeamRelations(first);
    Units_RefreshTeamRelations(second);
    Build_RefreshTeamRelations(first);
    Build_RefreshTeamRelations(second);
}

extern "C" {
extern const char g_teamFundsCondition[] = "team>=0 && team<TEAM_MAXTEAMS";
extern const char g_teamFundsFile[] = "D:\\Dev\\Projects\\DarkReign\\Team.c";
}

extern "C" void __fastcall Team_SetFunds(int team, int funds) {
    if (team < 0 || team >= 9)
        Game_Assert(115, g_teamFundsFile, g_teamFundsCondition);
    if (funds <= 0)
        funds = 0;
    g_teamData[team].funds = funds;
}

#include "game_report.h"

extern "C" {
extern const int g_playerPaletteOrder[];
extern const char g_teamDefaultsFile[], g_teamDefaultsMessage[];
extern const char g_teamPaletteTeamFile[], g_teamPaletteTeamCondition[];
extern const char g_teamPaletteColourFile[], g_teamPaletteColourCondition[];
}

inline void SetTeamColour(int team, int colour) {
    if (team < 0 || team >= 9)
        Game_Assert(254, g_teamPaletteTeamFile, g_teamPaletteTeamCondition);
    if (colour >= 8 || colour < 0)
        Game_Assert(255, g_teamPaletteColourFile, g_teamPaletteColourCondition);
    g_teamData[team].palette = colour;
    g_teamData[team].paletteRamp = g_playerPaletteOrder[colour] * 8 + 39;
}

extern "C" void __fastcall Team_SetDefaults() {
    int i, j;
    TeamData *team;
    g_reportFile = g_teamDefaultsFile;
    g_reportLine = 278;
    Game_Report(0x1000, g_teamDefaultsMessage);
    for (i = 0; i < 9; ++i) {
        SetTeamColour(i, i & 7);
        team = &g_teamData[i];
        for (j = 0; j < 9; ++j) {
            if (j >= 8)
                team->relationships[j] = 2;
            else
                team->relationships[j] = j == i ? 4 : 1;
            team->values44[j] = 0;
            team->values68[j] = 0;
        }
        team->funds = 0;
        team->valueD0 = 0;
        team->valueD4 = 0;
        team->valueDC = 0;
        team->value24C = -1;
        team->value250 = -1;
        team->funds = 15000;
        if (i != 8) {
            g_teamData[i].side = 2;
            g_teamData[i].side = -1;
        } else {
            g_teamData[i].side = 2;
        }
        team->unknown110[0] = 0;
        team->type = 2;
        team->value04 = 2;
    }
}
