// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA 0x53cb0.
// Names are provisional; remove the first node whose stored ID matches.
#include "unit_id_handle.h"
#include "unitlist_layout.h"
struct UnitListNode {
    UnitId id;
    UnitListNode *next;
};
extern "C" {
extern UnitListNode *g_unitListFreeList;
void __fastcall provisional_UnitList_RemoveId(UnitList *list, int id)
{
    UnitListNode *node = list->head;
    UnitListNode *previous = 0;
    while (node) {
        if (node->id.id == id) {
            if (previous) previous->next = node->next;
            else list->head = node->next;
            if (list->tail == node) list->tail = previous;
            UnitId_Clear(&node->id);
            node->next = g_unitListFreeList;
            g_unitListFreeList = node;
            --list->count;
            return;
        }
        previous = node;
        node = node->next;
    }
}
}
