// LP64 override for src/ai_reset_active_team_unit_lists.cpp (Ai_ResetActiveTeamUnitLists).
// Uses canonical LP64 g_teamData[teamId].unknownE0 + 48 (UnitList) instead of i386 0x274 stride.
#include "team_data.h"
#include "unitlist.h"

extern "C" {
int __fastcall Ai_IsTeamActive(int teamId);

void __cdecl Ai_ResetActiveTeamUnitLists(void)
{
    for (int teamId = 0; teamId < 9; ++teamId) {
        if (Ai_IsTeamActive(teamId)) {
            UnitList_Reset(reinterpret_cast<UnitList *>(g_teamData[teamId].unknownE0 + 48));
        }
    }
}
}
