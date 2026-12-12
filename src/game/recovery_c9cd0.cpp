// LP64 override for src/recovery_c9cd0.cpp (Build_GetTeamTypeCount, RVA 0xc9cd0).
// Uses canonical LP64 g_teamData[teamId].unknown210 + (0x228 - 0x210) (matching build_adjust_resource.cpp).

#include "team_data.h"

extern "C" int __fastcall Build_GetTeamTypeCount(int teamId, int typeId) {
    if (teamId < 0 || teamId >= 9 || typeId < 0 || typeId >= 5)
        return 0;
    return reinterpret_cast<int *>(g_teamData[teamId].unknown210 + (0x228 - 0x210))[typeId];
}
