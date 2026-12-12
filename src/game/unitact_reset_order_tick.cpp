// Independent reconstruction of decoded GOG 2.1.0.46 DKREIGN.EXE
// [0xa1190, 0xa11c3). The routine name and helper names are provisional.
#include "unit.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall provisional_sub_42210(SquadMember *unit);
void __fastcall provisional_sub_a0d50(SquadMember *unit);
extern unsigned g_gameTick;
extern const char retail_condition_001f60cc[];
extern const char retail_source_path_001f60d0[];
}

extern "C" void __fastcall provisional_Unitact_c_routine_at_0xa1190(SquadMember *unit)
{
    if (!unit)
        Game_Assert(296, retail_source_path_001f60d0, retail_condition_001f60cc);
    provisional_sub_42210(unit);
    provisional_sub_a0d50(unit);
    unit->orderTick = g_gameTick;
}
