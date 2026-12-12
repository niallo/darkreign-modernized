// LP64 override for src/ai_get_repair_credits.cpp (Ai_GetRepairCredits, RVA 0x89dc0).
// Uses canonical LP64 g_teamData[teamIndex].funds instead of 32-bit g_teamFundsTable (0x274 stride).

#include "team_data.h"

struct AiRepairTeam {
    int teamIndex;
    int active;
    unsigned char unknown08[248 - 8]; // LP64: credit[0] at 248 (matches aibuild_team_setup.cpp)
    int credit[32];
};

extern "C" {
extern AiRepairTeam **creditTeams;

int __fastcall Ai_GetRepairCredits(int teamIndex) {
    if (teamIndex < 0 || teamIndex >= 9)
        return 0;
    AiRepairTeam *team = creditTeams ? creditTeams[teamIndex] : 0;
    if (team && team->active) {
        return team->credit[0];
    }
    return g_teamData[teamIndex].funds;
}
}
