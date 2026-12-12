// GOG 2.1.0.46 DKREIGN.EXE RVA 0x54120, 70 retail bytes ([0x54120, 0x54166)).
// Source unit: Unitlist.c (immediately following UnitList_Reset at RVA 0x540d0).
// Legacy placeholder binding to rename: @ordersListsEqual_54120@8 -> @UnitList_Equals@8.

#include "unit_id_handle.h"
#include "unitlist_layout.h"

struct UnitListNode {
    UnitId id;
    UnitListNode *next;
};

extern "C" int __fastcall UnitList_Equals(const UnitList *first, const UnitList *second) {
    int mismatch = 0;
    UnitListNode *firstNode = first->head;
    UnitListNode *secondNode = second->head;

    while (firstNode != 0 && secondNode != 0 && !mismatch) {
        mismatch = (firstNode->id.id != secondNode->id.id);
        firstNode = firstNode->next;
        secondNode = secondNode->next;
    }

    return (!mismatch && firstNode == 0 && secondNode == 0);
}
