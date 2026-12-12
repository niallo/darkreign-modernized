// LP64 override for src/recovered_1d80.cpp (Team_IncrementUnitCount, RVA 0x1d80).
// Increments TeamData::unitCount at unknown210 + 0x10 (i386 +0x220).
#include "team_data.h"

extern "C" void __fastcall provisional_Team_c_routine_at_0x1d80(int team)
{
    ++*reinterpret_cast<int *>(g_teamData[team].unknown210 + 0x10);
}
