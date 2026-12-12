// Port LP64 override for src/recovery_58500.cpp (AiParts_DetachUnit).
// Uses canonical LP64 SquadMember::squad (unit_state.h) and Squad::members (squad.h).
#include "retail_strings.h"
#include "squad.h"
#include "unit_state.h"

extern "C" {
extern char g_aiPartsDetachUnitFile[];
extern char g_aiPartsDetachUnitExpr[];
void __fastcall Game_Assert(int line, const char *file, const char *expr);
}

extern "C" void __fastcall AiParts_DetachUnit(SquadMember *subtractUnit)
{
    if (subtractUnit == 0) {
        DR_ASSERT_FILE_AT(
            263,
            g_aiPartsDetachUnitFile,
            "D:\\Dev\\Projects\\DarkReign\\Ai_parts.c",
            g_aiPartsDetachUnitExpr,
            "subtract_unit");
    }

    Squad *owner = subtractUnit->squad;
    if (owner != 0) {
        List_RemoveFirst(&owner->members, subtractUnit);
        subtractUnit->squad = 0;
    }
}
