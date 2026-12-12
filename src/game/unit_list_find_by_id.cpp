// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// RVA [0x540a0, 0x540c7), size 39 bytes.
// Source unit: Unitlist.c (immediately preceding UnitList_Reset at 0x540d0 and UnitList_Equals at 0x54120).
// Queue symbol: @UnitList_FindById@8 (legacy placeholder binding to rename: @helper_540a0@8).

#include "unit_id_handle.h"
#include "unitlist_layout.h"

struct UnitListNode {
    UnitId id;
    UnitListNode *next;
};

extern "C" {

int __fastcall UnitId_GetId(const UnitId *unitId); // RVA 0x26160

UnitListNode *__fastcall UnitList_FindById(const UnitList *list, int unitId) {
    UnitListNode *node = list->head;
    while (node != 0) {
        if (UnitId_GetId(&node->id) == unitId) {
            return node;
        }
        node = node->next;
    }
    return 0;
}

} // extern "C"
