// Independent provisional reconstruction, decoded GOG 2.1.0.46 DKREIGN.EXE.
#include "unit_full.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Unit_StopMotion(SquadMember *unit);
extern const char retail_source_path_001f64a4[];
extern const char provisional_lit_1f64a0[];
}

// The callers establish ECX = unit and EDX = mode; no receiver ABI is implied.
// +0xc8 and +0xcc are still unnamed storage in the shared unit view.
extern "C" void __fastcall provisional_Unitact_c_routine_at_0xa1ff0(
    SquadMember *unit, int mode)
{
    if (!unit)
        Game_Assert(1189, retail_source_path_001f64a4, provisional_lit_1f64a0);
    Unit_StopMotion(unit);
    unit->destinationX = mode;
    *reinterpret_cast<int *>(unit->unknownc8 + 4) = mode;
    unit->order = 18;
    unit->destinationY = 0;
    *reinterpret_cast<int *>(unit->unknownc8 + 0) = 2;
}
