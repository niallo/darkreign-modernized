#include "retail_strings.h"

struct AiRepairTeam {
    int teamIndex;
    int active;
    unsigned char unknown08[0xf8 - 0x08];
    int credit[32];
};

extern "C" {
extern AiRepairTeam **creditTeams;                      // RVA 0x1eb7e8
extern const char g_aibuildSpendAssertCreditsBound[];   // RVA 0x1ec878
extern const char retail_source_path_001ec8a0[];        // RVA 0x1ec8a0

void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740
void __fastcall sub_4e9a0(int teamIndex, int credits);          // RVA 0x4e9a0

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x89d70 (67 B, Ai.c; existing binding @Ai_SpendRepairCredits@8).
void __fastcall Ai_SpendRepairCredits(int teamIndex, int credits) {
    AiRepairTeam *team = creditTeams[teamIndex];
    if (!team || !team->active)
        return;
    if (credits > team->credit[0]) {
        DR_ASSERT_FILE_AT(1370,
                          retail_source_path_001ec8a0, "D:\\Dev\\Projects\\DarkReign\\Ai.c",
                          g_aibuildSpendAssertCreditsBound, "credits <= the_team->aibuild.credit[0]");
    }
    sub_4e9a0(teamIndex, credits);
}
}
