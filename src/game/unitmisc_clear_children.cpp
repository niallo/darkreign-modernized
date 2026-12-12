// LP64 override for src/unitmisc_clear_children.cpp (provisional_Unitmisc_c_routine_at_0x6e560).
// Uses LP64 UnitList offset 976 matching port/overrides/unitinit_728f0.cpp.

#include "unit.h"
#include "unitlist.h"

namespace { struct UnitListCursor { alignas(8) unsigned state[18]; }; }

extern "C" {
extern const char condition_1e64ec[];
extern const char path_1e64f4[];
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall provisional_sub_6b7d0(UnitListCursor *, UnitList *);
SquadMember *__fastcall provisional_Iterate_06b7e0(UnitListCursor *);
void __fastcall Unit_Destroy(SquadMember *);

void __fastcall provisional_Unitmisc_c_routine_at_0x6e560(SquadMember *unit)
{
    if (!unit)
        Game_Assert(1367, path_1e64f4, condition_1e64ec);
    UnitList *list = reinterpret_cast<UnitList *>(
        reinterpret_cast<unsigned char *>(unit) + 976);
    UnitListCursor cursor;
    provisional_sub_6b7d0(&cursor, list);
    SquadMember *child;
    while ((child = provisional_Iterate_06b7e0(&cursor)) != 0)
        Unit_Destroy(child);
    UnitList_Clear(list);
}
}
