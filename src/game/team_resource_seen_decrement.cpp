#include "team_data.h"
// GOG 2.1.0.46 DKREIGN.EXE RVA [0x1de0,0x1e18).
// Provisional aliases only. The 157-word row stride is observed machine
// arithmetic, not a recovered complete Team layout or array bound.
extern "C" {
extern const char provisional_condition_1c2334[];
extern const char provisional_path_1c2360[];
void __fastcall Game_Assert(int line, const char *file, const char *condition);

void __fastcall provisional_Team_001de0(int source_team, int destination_team)
{
    int *counter = &g_teamData[source_team].values68[destination_team];
    if (*counter <= 0)
        Game_Assert(190, provisional_path_1c2360, provisional_condition_1c2334);
    --*counter;
}
}
