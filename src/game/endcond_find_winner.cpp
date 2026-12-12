// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x80210, 0x802df) (207 B).
// Existing queue/binding @findWinner@4.
// Signed remainder and counter wrap follow pinned VC4.2 x86 semantics.
#include "team_data.h"

struct EndcondTable;

extern "C" {
extern int g_endcondCurrentTeam;
extern int g_endcondTickCounter;
extern int g_runFlag;
extern EndcondTable *g_endcondWinConditions[];
extern EndcondTable *g_endcondTeamStates[];
int __fastcall Endcond_UpdateFsm(EndcondTable *table, int team, unsigned char isFsm);
}

extern "C" int __fastcall findWinner(int *team)
{
    int result = 0;
    int tick = ++g_endcondTickCounter;
    *team = g_endcondCurrentTeam;
    if (tick % 4 == 0) {
        if (g_runFlag || g_teamData[g_endcondCurrentTeam].value04) {
            result = Endcond_UpdateFsm(g_endcondWinConditions[g_endcondCurrentTeam], g_endcondCurrentTeam, 0);
        }
    } else if ((tick + 2) % 4 == 0) {
        if (g_runFlag || g_teamData[g_endcondCurrentTeam].value04) {
            result = Endcond_UpdateFsm(g_endcondTeamStates[g_endcondCurrentTeam], g_endcondCurrentTeam, 1);
        }
        g_endcondCurrentTeam = (g_endcondCurrentTeam + 1) % 9;
    }
    return result;
}
