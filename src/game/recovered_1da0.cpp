// LP64 override for src/recovered_1da0.cpp (Team_IncrementBuildingCount, RVA 0x1da0).
// Increments TeamData::buildingCount at unknown210 + 0x14 (i386 +0x224).
#include "team_data.h"

extern "C" void __fastcall provisional_Team_c_routine_at_0x1da0(int team)
{
    ++*reinterpret_cast<int *>(g_teamData[team].unknown210 + 0x14);
}
