// Independent recovery of decoded GOG 2.1.0.46 DKREIGN.EXE [0x1fa0,0x1ff4).
// Names are provisional; TeamData layout and storage come from team_data.h.
#include "team_data.h"

extern "C" void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern "C" const char provisional_side_condition_1c2494[];
extern "C" const char retail_source_path_001c24b0[];

extern "C" void __fastcall provisional_Team_c_routine_at_0x1fa0(int team, int side)
{
    if (side < -1 || side >= 6)
        Game_Assert(240, retail_source_path_001c24b0, provisional_side_condition_1c2494);
    if (team == 8)
        g_teamData[team].side = 2;
    else
        g_teamData[team].side = side;
}
