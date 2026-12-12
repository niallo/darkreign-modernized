// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x88c70, 0x88d1f) (175 bytes).
// Original source unit clue: D:\Dev\Projects\DarkReign\Ai.c (lines 471-486).
// Queue symbol provenance: provisional_sub_88c70.

#include "retail_strings.h"
#include "team_data.h"

struct AiValidatedUnit {
    unsigned char pad_00[4];
    int id;
    unsigned char pad_08[8];
    unsigned char team;
};

struct AiUnitListNode {
    AiValidatedUnit *unit;
    AiUnitListNode *next;
};

struct AiTeamState {
    int team_number;
    unsigned char pad_04[0x10];
    AiUnitListNode *unit_list;
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *expr);

extern const char g_aiValidateTeamAssertTeam[];     // RVA 0x1ebc98 ("the_team")
extern const char retail_source_path_001ebca4[];    // RVA 0x1ebca4 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char g_aiValidateTeamAssertType[];     // RVA 0x1ebcc4 ("teamdata[team_number].type == TT_COMPUTER")
extern const char retail_source_path_001ebcf0[];    // RVA 0x1ebcf0 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char g_aiValidateTeamAssertUnit[];     // RVA 0x1ebd10 ("unit")
extern const char retail_source_path_001ebd18[];    // RVA 0x1ebd18 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char g_aiValidateTeamAssertUnitTeam[]; // RVA 0x1ebd38 ("unit->team == team_number")
extern const char retail_source_path_001ebd54[];    // RVA 0x1ebd54 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char g_aiValidateTeamAssertUnitId[];   // RVA 0x1ebd74 ("unit->id != -1")
extern const char retail_source_path_001ebd84[];    // RVA 0x1ebd84 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")

void __fastcall Ai_ValidateTeamUnits(AiTeamState *the_team) {
    int team_number;
    AiUnitListNode *node;

    if (!the_team) {
        DR_ASSERT_AT(471, retail_source_path_001ebca4, g_aiValidateTeamAssertTeam, "the_team");
    }

    team_number = the_team->team_number;
    if (g_teamData[team_number].type != 2) {
        DR_ASSERT_AT(
            473,
            retail_source_path_001ebcf0,
            g_aiValidateTeamAssertType,
            "teamdata[team_number].type == TT_COMPUTER");
    }

    for (node = the_team->unit_list; node != 0; node = node->next) {
        AiValidatedUnit *unit = node->unit;
        if (!unit) {
            DR_ASSERT_AT(484, retail_source_path_001ebd18, g_aiValidateTeamAssertUnit, "unit");
        }
        if (unit->team != team_number) {
            DR_ASSERT_AT(
                485,
                retail_source_path_001ebd54,
                g_aiValidateTeamAssertUnitTeam,
                "unit->team == team_number");
        }
        if (unit->id == -1) {
            DR_ASSERT_AT(
                486,
                retail_source_path_001ebd84,
                g_aiValidateTeamAssertUnitId,
                "unit->id != -1");
        }
    }
}
}
