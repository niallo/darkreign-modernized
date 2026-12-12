// LP64 override for src/recovered_1cf0.cpp (provisional_Team_c_routine_at_0x1cf0).
// Increments kill/loss counters in TeamData::unknown210 (+0x214 and +0x21c on i386)
// instead of clobbering globalTrailPtrs[60].
#include "team_data.h"

extern "C" void __fastcall provisional_Team_c_routine_at_0x1cf0(int first, int second)
{
    if (first < 0 || first >= 9 || second < 0 || second >= 9)
        return;
    if (second != first)
        ++(*reinterpret_cast<int *>(g_teamData[first].unknown210 + 4));
    ++(*reinterpret_cast<int *>(g_teamData[second].unknown210 + 12));
}
