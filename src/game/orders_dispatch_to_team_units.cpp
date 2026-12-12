// GOG 2.1.0.46 DKREIGN.EXE decoded [0xce720, 0xce773) (83 bytes).
// Orders.c helper: filters the player's selected unit list by team and dispatches
// a per-unit order callback for each remaining unit.
// Queue provisional symbol: provisional_sub_ce720.

#include "file_record.h"
#include "unitlist_layout.h"

struct Unit;

struct UnitListIterator {
    unsigned char state[64];
};

typedef void (__fastcall *OrdersUnitHandler)(Unit *unit, FileRecord *record);

extern "C" {
extern UnitList g_fileRecordLists2[];                                               // RVA 0x3178a0 (_g_fileRecordLists2)
void __fastcall UnitList_FilterByTeam(UnitList *list, unsigned team);               // RVA 0x53f80 (@UnitList_FilterByTeam@8)
void __fastcall provisional_sub_6b7d0(UnitListIterator *iter, UnitList *list);      // RVA 0x6b7d0 (@UnitListIterator_Init@8)
Unit *__fastcall provisional_Iterate_06b7e0(UnitListIterator *iter);                     // RVA 0x6b7e0 (@UnitListIterator_Next@4)
}

extern "C" void __fastcall Orders_DispatchToTeamUnits(FileRecord *record, OrdersUnitHandler handler)
{
    UnitListIterator iter;

    UnitList_FilterByTeam(&g_fileRecordLists2[record->flags], record->flags);
    provisional_sub_6b7d0(&iter, &g_fileRecordLists2[record->flags]);

    Unit *unit;
    while ((unit = provisional_Iterate_06b7e0(&iter)) != 0) {
        handler(unit, record);
    }
}
