// LP64 override for src/recovery_704a0.cpp (Unit_StartPartOperation).
// Uses canonical LP64 SquadMember and UnitPart layouts.

#include "retail_strings.h"
#include "unit.h"
#include "unit_part.h"

extern "C" {
extern char assertStartUnit[];
extern char assertStartFile[];

void __fastcall Game_Assert(int line, const char *file, const char *cond);
void __fastcall Anim_Start(UnitPart *part, int animId, int rate, int loopFlag);
void __fastcall Unit_StartPartOperation(SquadMember *u, int animId, int loopFlag);
}

void __fastcall Unit_StartPartOperation(SquadMember *u, int animId, int loopFlag) {
    UnitPart *part;

    if (!u) {
        DR_ASSERT_FILE_AT(
            2751,
            assertStartFile,
            "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c",
            assertStartUnit,
            "u");
    }

    for (part = u->parts; part != 0; part = part->next) {
        Anim_Start(part, animId, 0x10000, loopFlag);
    }

    u->flags |= 0x10;
}
