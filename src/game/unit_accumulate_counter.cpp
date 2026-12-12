#include "unit.h"
#include "unit_type.h"

// Provisional counter and threshold meanings; shared source-supported layouts.
extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_unitmiscSourcePath[];
extern const char g_unitmiscAssertUnitCondition[];
void __fastcall UnitAct_SetOrder20(SquadMember *u);

void __fastcall provisional_Unitmisc_c_routine_at_0x6cda0(SquadMember *u, unsigned increment)
{
    if (!u)
        Game_Assert(284, g_unitmiscSourcePath, g_unitmiscAssertUnitCondition);
    *reinterpret_cast<unsigned *>(u->unknowne4) += increment;
    if ((u->type->flags & 0x8000) && *reinterpret_cast<unsigned *>(u->type->unknownce8 + (0xee0 - 0xce8)) <= *reinterpret_cast<unsigned *>(u->unknowne4))
        UnitAct_SetOrder20(u);
}
}
