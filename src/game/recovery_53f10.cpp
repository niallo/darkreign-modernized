// GOG 2.1.0.46 DKREIGN.EXE [0x53f10, 0x53f7a) (106 bytes).
// UnitList_PruneInvalid (provisional_sub_53f10, Unitlist.c).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Profile: vc42-squad

struct UnitListNode {
    unsigned int unitHandleLo; // +0x00

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_4_0[4];
#endif
    unsigned int unitHandleHi; // +0x04

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_8_1[4];
#endif
    UnitListNode *next;        // +0x08
};

struct UnitList {
    int count;          // +0x00
    UnitListNode *head; // +0x04
    UnitListNode *tail; // +0x08
};

extern "C" {
extern UnitListNode *g_unitListFreeList; // RVA 0x1d9e44

int __fastcall UnitId_IsValid(UnitListNode *node); // RVA 0x260a0
void __fastcall UnitId_Clear(UnitListNode *node);  // RVA 0x25fe0

void __fastcall UnitList_PruneInvalid(UnitList *list) {
    UnitListNode *prev = 0;
    UnitListNode *node = list->head;

    while (node) {
        if (!UnitId_IsValid(node)) {
            UnitListNode *next = node->next;
            if (prev) {
                prev->next = next;
            } else {
                list->head = next;
            }
            if (list->tail == node) {
                list->tail = prev;
            }
            UnitId_Clear(node);
            node->next = g_unitListFreeList;
            g_unitListFreeList = node;
            node = next;
            list->count--;
        } else {
            prev = node;
            node = node->next;
        }
    }
}
}
