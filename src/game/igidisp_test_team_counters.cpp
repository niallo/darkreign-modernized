// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE .text RVA 0x2c020 (59 bytes).
// @IgiDisp_TestTeamCounters@0: checks whether the current view team has an
// active minimap/status counter (> 0) and sufficient power supply (>= demand).

#include "team_data_full.h"

extern "C" {

extern int g_viewTeam; // RVA 0x34d664

unsigned char __fastcall IgiDisp_TestTeamCounters(void) {
    int team = g_viewTeam;
    if (g_teamData[team].minimapAvailable > 0 &&
        g_teamData[team].powerSupply >= g_teamData[team].powerDemand) {
        return 1;
    }
    return 0;
}

} // extern "C"
