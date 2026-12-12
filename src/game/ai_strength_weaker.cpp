// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// Target span: RVA [0x8b4f0, 0x8b66c) (380 bytes), source unit Ai.c.
// Queue symbol: provisional_sub_8b4f0.
// Original name AI_StrengthWeaker is established by the Game_Report format string
// at RVA 0x1ed464 ("AI_StrengthWeaker::Begins (team %d, percentage %d)\n") and
// the Ai.c source paths at lines 2591, 2607, 2622, 2630, and 2633.

#include "game_report.h"
#include "retail_strings.h"

struct TeamStrengthEntry {
#ifdef DR_PORT_LP64
    unsigned char unknown00[292];
    int unitCount;                  // +0x108 (LP64: 292)
    unsigned char unknown10C[904 - 296];
#else
    unsigned char unknown00[0x108];
    int unitCount;                  // +0x108 (slice alias _p_3612a8 = _g_teamData + 0x108)
    unsigned char unknown10C[0x274 - 0x10c];
#endif
};
#ifdef DR_PORT_LP64
static_assert(sizeof(TeamStrengthEntry) == 904, "TeamStrengthEntry LP64 stride");
#endif

extern "C" {

extern TeamStrengthEntry g_teamData[9]; // RVA 0x3611a0, stride 0x274

int __fastcall Team_GetRelationship(int first, int second); // RVA 0x1a20

// Externally bound retail .data source-path copies (Ai.c at RVAs 0x1ed444,
// 0x1ed498, 0x1ed4cc, 0x1ed50c, 0x1ed538; provenance: retail_source_path_001ed444,
// retail_source_path_001ed498, retail_source_path_001ed4cc,
// retail_source_path_001ed50c, retail_source_path_001ed538).
extern const char g_aiStrengthWeakerBeginsFile[];     // RVA 0x1ed444: "D:\\Dev\\Projects\\DarkReign\\Ai.c"
extern const char g_aiStrengthWeakerUnitFile[];       // RVA 0x1ed498: "D:\\Dev\\Projects\\DarkReign\\Ai.c"
extern const char g_aiStrengthWeakerSummaryFile[];    // RVA 0x1ed4cc: "D:\\Dev\\Projects\\DarkReign\\Ai.c"
extern const char g_aiStrengthWeakerWeakerFile[];     // RVA 0x1ed50c: "D:\\Dev\\Projects\\DarkReign\\Ai.c"
extern const char g_aiStrengthWeakerNotWeakerFile[];  // RVA 0x1ed538: "D:\\Dev\\Projects\\DarkReign\\Ai.c"

int __fastcall AI_StrengthWeaker(int team, int percentage)
{
    int weaker;
    int maxStrength;
    int foundEnemy;
    int teamStrength;
    int i;

    g_reportFile = DR_STR(g_aiStrengthWeakerBeginsFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
    g_reportLine = 2591;
    Game_Report(0x100, "AI_StrengthWeaker::Begins (team %d, percentage %d)\n", team, percentage);

    weaker = 0;
    foundEnemy = 0;
    teamStrength = g_teamData[team].unitCount;

    for (i = 0; i < 9; ++i) {
        if (team != i && Team_GetRelationship(i, team) == 1) {
            int enemyStrength = g_teamData[i].unitCount;

            g_reportFile = DR_STR(g_aiStrengthWeakerUnitFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
            g_reportLine = 2607;
            Game_Report(0x100, "  [%d] = %d units\n", i, enemyStrength);

            if (!foundEnemy || enemyStrength > maxStrength) {
                foundEnemy = 1;
                maxStrength = enemyStrength;
            }
        }
    }

    if (foundEnemy) {
        g_reportFile = DR_STR(g_aiStrengthWeakerSummaryFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 2622;
        Game_Report(0x100, "  team strength %d max str %d\n", teamStrength, maxStrength);

        if (maxStrength * percentage > teamStrength * 100) {
            weaker = 1;
        }
    }

    if (weaker) {
        g_reportFile = DR_STR(g_aiStrengthWeakerWeakerFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 2630;
        Game_Report(0x100, "  WEAKER\n");
    } else {
        g_reportFile = DR_STR(g_aiStrengthWeakerNotWeakerFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 2633;
        Game_Report(0x100, "  NOT WEAKER\n");
    }

    return weaker;
}

} // extern "C"
