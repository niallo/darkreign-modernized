// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x83d90, 0x83dde) (78 bytes).
// Original source unit: Save.c / Saveget.c.
// Existing config/bindings.json symbol: @Save_RegisterUnitList@4.
// Walks a singly linked list of UnitListNode records (12 bytes each, tag 0x23),
// validating each UnitId when `(g_saveFlags & 2)` is set, and registering each
// node's unit pointer (tag 0x20), next pointer (tag 0x23), and block (tag 0x23).

#include "save.h"
#include "unit_id.h"

struct UnitListNode {
    UnitId unitId;
    UnitListNode *next;
};

extern "C" {
extern unsigned g_saveFlags; // RVA 0x318a3c (_g_saveFlags)
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);
}

extern "C" void __fastcall Save_RegisterUnitList(UnitListNode *elem) {
    while (elem) {
        if (g_saveFlags & 2) {
            UnitId_IsValid(&elem->unitId);
        }
        Save_RegisterPointer(&elem->unitId.unit, elem->unitId.unit, 0x20);
        Save_RegisterPointer(&elem->next, elem->next, 0x23);
        Save_RegisterBlock(0, elem, 0x23, sizeof(UnitListNode));
        elem = elem->next;
    }
}
