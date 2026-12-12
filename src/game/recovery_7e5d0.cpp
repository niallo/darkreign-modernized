// LP64 override for src/recovery_7e5d0.cpp (Endcond_HasTeamFunds, RVA 0x7e5d0).
// Uses canonical LP64 g_teamData[teamIndex].funds instead of detached 32-bit g_teamFundsTable.

#include "team_data.h"

struct EndcondFundsParam {
    int reserved;
    int requiredFunds;
};

extern "C" int __fastcall Endcond_HasTeamFunds(int teamIndex, const EndcondFundsParam *param) {
    if (teamIndex < 0 || teamIndex >= 9 || !param)
        return 0;
    return (g_teamData[teamIndex].funds >= param->requiredFunds) ? 1 : 0;
}
