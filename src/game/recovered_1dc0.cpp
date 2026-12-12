#include "team_data.h"

// GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x1dc0, 0x1dd5).
// Provisional function name; original name and counter semantics are unknown.
// Caller 0xa2188 supplies independent integer indices in ECX and EDX.
extern "C" void __fastcall provisional_Team_001dc0(int team, int other)
{
    ++g_teamData[team].values68[other];
}
