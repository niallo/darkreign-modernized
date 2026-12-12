// Clean-room reconstruction of RVA 0x649f0 ([0x649f0, 0x64a5b), 107 bytes)
// Queue symbol: sub_649f0 (GOG 2.1.0.46 DKREIGN.EXE, decoded build/game.pe)
//
// Inserts a payload item's preceding 8-byte doubly-linked list node header
// either before (mode == 3) or after (mode == 4) an anchor item's node header
// within a {head, tail} doubly-linked list.

struct DListNode {
    DListNode *prev;
    DListNode *next;
};

struct DListHeader {
    DListNode *head;
    DListNode *tail;
};

enum DListInsertMode {
    DLIST_INSERT_BEFORE = 3,
    DLIST_INSERT_AFTER = 4
};

extern "C" void __fastcall PooledList_InsertRelative(
    void *item, int mode, void *anchor, DListHeader *list) {
    if (!item || !anchor || !list || anchor == item) {
        return;
    }

    DListNode *node = (DListNode *)item - 1;
    DListNode *anchorNode = (DListNode *)anchor - 1;

    if (mode == DLIST_INSERT_AFTER) {
        if (anchorNode->next != 0) {
            anchorNode->next->prev = node;
        }
        node->next = anchorNode->next;
        anchorNode->next = node;
        node->prev = anchorNode;
        if (list->tail == anchorNode) {
            list->tail = node;
        }
    } else if (mode == DLIST_INSERT_BEFORE) {
        if (anchorNode->prev != 0) {
            anchorNode->prev->next = node;
        }
        node->prev = anchorNode->prev;
        anchorNode->prev = node;
        node->next = anchorNode;
        if (list->head == anchorNode) {
            list->head = node;
        }
    }
}
