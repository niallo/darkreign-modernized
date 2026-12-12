// LP64 override for src/unitmisc_insert_held_unit.cpp (RVA 0x6e3b0).
// On LP64, SquadMember::cargoList is initialized at offset 976 (unitinit_728f0.cpp:231).

#include "unit.h"

struct UnitInsertList;

extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
void __fastcall Unit_RemoveFromTile(SquadMember *);
void __fastcall provisional_ListInsert(UnitInsertList *, void *, unsigned, int);
extern const char condition_1e6490[], condition_1e64c0[];
extern const char file_1e6498[], file_1e64c4[];

void __fastcall provisional_Unitmisc_c_routine_at_0x6e3b0(
    SquadMember *uhold, SquadMember *u) {
    if (!uhold)
        Game_Assert(1299, file_1e6498, condition_1e6490);
    if (!u)
        Game_Assert(1300, file_1e64c4, condition_1e64c0);
    if (u->flags & 2)
        Unit_RemoveFromTile(u);
    provisional_ListInsert(reinterpret_cast<UnitInsertList *>(
        reinterpret_cast<unsigned char *>(uhold) + 976), u, u->id, u->teamIndex);
}
}
