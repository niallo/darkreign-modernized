// LP64 override for src/unitmisc_release_children.cpp (provisional_Unitmisc_c_routine_at_0x6e5c0).
// Uses canonical LP64 Unit (unit_full.h), containedUnits @ +976 (matching unitinit_728f0.cpp),
// and 72-byte UnitListIterator cursor.
#include "unit_full.h"
#include "unit_id.h"
#include "unitlist.h"

namespace {
struct Cursor { alignas(8) unsigned char state[72]; };
static inline UnitList *unitContainedList(Unit *u) {
    return reinterpret_cast<UnitList *>(reinterpret_cast<unsigned char *>(u) + 976);
}
}

extern "C" {
extern const char condition_1e651c[], path_1e6524[], condition_1e64ec[], path_1e64f4[];
void __fastcall Game_Assert(int, const char *, const char *);
void __fastcall provisional_sub_6b7d0(Cursor *, UnitList *);
Unit *__fastcall provisional_Iterate_06b7e0(Cursor *);
UnitId *__fastcall UnitList_FindById(UnitList *, unsigned);
int __fastcall provisional_sub_6d5f0(Unit *, int, int, int *, int *, int);
void __fastcall provisional_UnitList_RemoveId(UnitList *, unsigned);
void __fastcall Unit_SetTilePosition(Unit *, int, int);
void __fastcall Unit_AddToTile(Unit *);
void __fastcall Unit_Destroy(Unit *);
}

static inline void clearChildren(Unit *unit) {
    if (!unit) Game_Assert(0x557, path_1e64f4, condition_1e64ec);
    Cursor cursor;
    provisional_sub_6b7d0(&cursor, unitContainedList(unit));
    Unit *child;
    while ((child = provisional_Iterate_06b7e0(&cursor)) != 0)
        Unit_Destroy(child);
    UnitList_Clear(unitContainedList(unit));
}

extern "C" int __fastcall provisional_Unitmisc_c_routine_at_0x6e5c0(Unit *unit) {
    if (!unit) Game_Assert(0x56b, path_1e6524, condition_1e651c);
    Cursor cursor;
    UnitList *list = unitContainedList(unit);
    provisional_sub_6b7d0(&cursor, list);
    Unit *child;
    while ((child = provisional_Iterate_06b7e0(&cursor)) != 0) {
        UnitId *id = UnitList_FindById(list, static_cast<unsigned>(child->id));
        if (id) {
            child = reinterpret_cast<Unit *>(UnitId_GetUnit(id));
            if (child) {
                int x, y;
                if (provisional_sub_6d5f0(child, unit->x, unit->y, &x, &y, 3)) {
                    provisional_UnitList_RemoveId(list, static_cast<unsigned>(child->id));
                    Unit_SetTilePosition(child, x, y);
                    Unit_AddToTile(child);
                    if (unit->specialMode == 1) unit->specialMode = 0;
                }
            }
        }
    }
    if (UnitList_GetCount(list)) {
        clearChildren(unit);
        return 0;
    }
    return 1;
}
