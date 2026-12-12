// LP64 override for src/recovered_1d20.cpp (provisional_Team_c_routine_at_0x1d20).
// Increments unitsDestroyed (+0x210) and unitsLost (+0x218) in TeamData::unknown210
// instead of clobbering globalTrailPtrs[60].
#include "team_data.h"

extern "C" void __fastcall AiTeam_AddCellDanger(int, int, int, int, int);

extern "C" void __fastcall provisional_Team_c_routine_at_0x1d20(
    int first, int second, int word0, int word1)
{
    if (first >= 0 && first < 9 && second >= 0 && second < 9) {
        if (first != second)
            ++(*reinterpret_cast<int *>(g_teamData[first].unknown210 + 0));
        ++(*reinterpret_cast<int *>(g_teamData[second].unknown210 + 8));
    }
    AiTeam_AddCellDanger(first, 1, word0, word1, 1);
    AiTeam_AddCellDanger(second, -1, word0, word1, 1);
}
