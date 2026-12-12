#include "unit.h"
#include "unit_type.h"
#include "unit_part.h"

// Provisional names; the decoded image establishes these operations and offsets,
// but does not establish the original function name or complete TU boundary.
extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall UnitPart_FireSelfDestruct(UnitPart *part);
extern const char match421a0UnitCondition[] = "u";
extern const char match421a0UnitFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmove.c";
extern const char match421a0TypeCondition[] = "u->type";
extern const char match421a0TypeFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmove.c";
}

extern "C" void __fastcall provisional_sub_421a0(SquadMember *unit) {
    if (!unit)
        Game_Assert(2141, match421a0UnitFile, match421a0UnitCondition);
    if (!unit->type)
        Game_Assert(2142, match421a0TypeFile, match421a0TypeCondition);
    if (unit->type->flags & 0x02000000) {
        for (UnitPart *part = unit->parts; part; part = part->next) {
            if (UnitPart_FireSelfDestruct(part))
                break;
        }
    }
}
