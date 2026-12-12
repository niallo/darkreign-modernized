// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA [0x89d40, 0x89d61) (33 bytes).
// Existing symbol: @AiBuild_AdjustTeamCredits@8.
// Checks whether the specified team is AI-controlled (g_teamData[team].type == 2)
// and, if so, adds credits via Aibuild_AddTeamCredits (RVA 0x4eae0, legacy claim @sub_4eae0@8).

#include "team_data_full.h"

extern "C" {
void __fastcall Aibuild_AddTeamCredits(int teamIndex, int credits); // RVA 0x4eae0

void __fastcall AiBuild_AdjustTeamCredits(int teamIndex, int credits) {
    if (g_teamData[teamIndex].type == 2) {
        Aibuild_AddTeamCredits(teamIndex, credits);
    }
}
}
