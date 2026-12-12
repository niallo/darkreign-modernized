// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// Target span: RVA [0x8b320, 0x8b4e8) (456 bytes), source unit Ai.c.
// Queue symbol provenance: provisional_sub_8b320.
// Semantic name AI_StrengthGreater is established by the Game_Report format
// string at RVA 0x1ed2d8 ("AI_StrengthGreater::Begins (team %d, percentage %d)\n")
// and the source path strings ("D:\\Dev\\Projects\\DarkReign\\Ai.c") at lines
// 2518..2571.
// Local AiTeamStrengthRecord view matches TeamData stride (0x274 bytes,
// g_teamData at RVA 0x3611a0) with unitCount at offset +0x108 (RVA 0x3612a8).

#include "game_report.h"
#include "retail_strings.h"

struct AiTeamStrengthRecord {
#ifdef DR_PORT_LP64
    unsigned char unknown00[292];
    int unitCount;                    // +0x108 (LP64: 292)
    unsigned char unknown10c[904 - 296];
#else
    unsigned char unknown00[0x108];
    int unitCount;                    // +0x108: total units for team (RVA 0x3612a8)
    unsigned char unknown10c[0x274 - 0x10c];
#endif
};
#ifdef DR_PORT_LP64
static_assert(sizeof(AiTeamStrengthRecord) == 904, "AiTeamStrengthRecord LP64 stride");
#endif

extern "C" {

extern AiTeamStrengthRecord g_teamData[9]; // RVA 0x3611a0

// Externally bound retail .data strings for Ai.c Game_Report sites.
extern const char g_aiStrengthGreaterFileBegins[];        // RVA 0x1ed2b8
extern const char g_aiStrengthGreaterFmtBegins[];         // RVA 0x1ed2d8
extern const char g_aiStrengthGreaterFileUnitCount[];     // RVA 0x1ed310
extern const char g_aiStrengthGreaterFmtUnitCount[];      // RVA 0x1ed330
extern const char g_aiStrengthGreaterFileEnemyFound[];    // RVA 0x1ed344
extern const char g_aiStrengthGreaterFmtEnemyFound[];     // RVA 0x1ed364
extern const char g_aiStrengthGreaterFileEnemyNotFound[]; // RVA 0x1ed374
extern const char g_aiStrengthGreaterFmtEnemyNotFound[];  // RVA 0x1ed394
extern const char g_aiStrengthGreaterFileSummary[];       // RVA 0x1ed3a8
extern const char g_aiStrengthGreaterFmtSummary[];        // RVA 0x1ed3c8
extern const char g_aiStrengthGreaterFileStronger[];      // RVA 0x1ed3e8
extern const char g_aiStrengthGreaterFmtStronger[];       // RVA 0x1ed408
extern const char g_aiStrengthGreaterFileNotStronger[];   // RVA 0x1ed414
extern const char g_aiStrengthGreaterFmtNotStronger[];    // RVA 0x1ed434

int __fastcall Team_GetRelationship(int first, int second); // RVA 0x1a20

int __fastcall AI_StrengthGreater(int team, int percentage)
{
    int otherTeam;
    int teamStrength;
    int maxStrength;
    int enemyFound;
    int result;

    g_reportFile = DR_STR(g_aiStrengthGreaterFileBegins, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
    g_reportLine = 2518;
    Game_Report(0x100,
                DR_STR(g_aiStrengthGreaterFmtBegins, "AI_StrengthGreater::Begins (team %d, percentage %d)\n"),
                team, percentage);

    enemyFound = 0;
    result = 1;
    teamStrength = g_teamData[team].unitCount;

    for (otherTeam = 0; otherTeam < 9; otherTeam++) {
        if (team == otherTeam) {
            continue;
        }
        if (Team_GetRelationship(otherTeam, team) == 1) {
            int units = g_teamData[otherTeam].unitCount;
            g_reportFile = DR_STR(g_aiStrengthGreaterFileUnitCount, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
            g_reportLine = 2535;
            Game_Report(0x100, DR_STR(g_aiStrengthGreaterFmtUnitCount, "  [%d] = %d units\n"), otherTeam, units);
            if (!enemyFound || units > maxStrength) {
                enemyFound = 1;
                maxStrength = units;
            }
        }
    }

    if (enemyFound) {
        g_reportFile = DR_STR(g_aiStrengthGreaterFileEnemyFound, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 2548;
        Game_Report(0x100, DR_STR(g_aiStrengthGreaterFmtEnemyFound, "  enemy found\n"));
    } else {
        g_reportFile = DR_STR(g_aiStrengthGreaterFileEnemyNotFound, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 2551;
        Game_Report(0x100, DR_STR(g_aiStrengthGreaterFmtEnemyNotFound, "  enemy not found\n"));
    }

    if (enemyFound) {
        g_reportFile = DR_STR(g_aiStrengthGreaterFileSummary, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 2559;
        Game_Report(0x100,
                    DR_STR(g_aiStrengthGreaterFmtSummary, "  team strength %d max str %d\n"),
                    teamStrength, maxStrength);
        if (maxStrength * percentage >= teamStrength * 100) {
            result = 0;
        }
    }

    if (result) {
        g_reportFile = DR_STR(g_aiStrengthGreaterFileStronger, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 2568;
        Game_Report(0x100, DR_STR(g_aiStrengthGreaterFmtStronger, "  STRONGER\n"));
        return result;
    } else {
        g_reportFile = DR_STR(g_aiStrengthGreaterFileNotStronger, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 2571;
        Game_Report(0x100, DR_STR(g_aiStrengthGreaterFmtNotStronger, "  NOT STRONGER\n"));
        return result;
    }
}

} // extern "C"
