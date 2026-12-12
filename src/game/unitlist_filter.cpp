// GOG 2.1.0.46 DKREIGN.EXE decoded [0x53f80, 0x54004) (132 bytes).
// Queue symbol: @provisional_filter@8.
// Walks a UnitList and removes entries whose UnitId is invalid or whose unit
// does not belong to the specified team, returning removed nodes to
// g_unitListFreeList.

#include "unit.h"
#include "unit_id.h"
#include "unitlist_layout.h"

struct UnitListNode {
    UnitId id;
    UnitListNode *next;
};

extern "C" {
extern UnitListNode *g_unitListFreeList;

void __fastcall UnitList_FilterByTeam(UnitList *list, int team)
{
    UnitListNode *node = list->head;
    UnitListNode *prev = 0;

    while (node != 0) {
        if (UnitId_IsValid(&node->id) && node->id.unit->teamIndex == team) {
            prev = node;
            node = node->next;
        } else {
            UnitListNode *next = node->next;
            if (prev != 0) {
                prev->next = next;
            } else {
                list->head = next;
            }
            if (list->tail == node) {
                list->tail = prev;
            }
            UnitId_Clear(&node->id);
            node->next = g_unitListFreeList;
            g_unitListFreeList = node;
            node = next;
            list->count--;
        }
    }
}
}
