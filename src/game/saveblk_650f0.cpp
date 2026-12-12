// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE (decoded SHA-256
// c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// Target RVA: 0x650f0, span [0x650f0, 0x6527c) (396 bytes)
// Queue / provisional symbol: sub_650f0
//
// Doubly-linked header-prefixed list item swap routine (called by selection
// sort at RVA 0x650bc). Each payload pointer is preceded by an 8-byte
// PooledListNode header { prev, next }, and the list header holds { head, tail }.

struct PooledListNode {
    PooledListNode *prev;
    PooledListNode *next;
};

struct PooledListHead {
    PooledListNode *head;
    PooledListNode *tail;
};

enum PooledListInsertMode {
    POOLED_LIST_INSERT_BEFORE = 3,
    POOLED_LIST_INSERT_AFTER = 4
};

extern "C" {
// Unbound retail callee at RVA 0x649f0 (provisional sub_649f0, 107 bytes):
// inserts `item` before (mode == 3) or after (mode == 4) `anchor` in `list`.
void __fastcall PooledList_InsertRelative(void *item, int mode, void *anchor,
                                          PooledListHead *list);
}

static inline void unlinkItem(void *item, PooledListHead *list) {
    if (item) {
        PooledListNode *node = static_cast<PooledListNode *>(item) - 1;
        if (node->next) {
            node->next->prev = node->prev;
        }
        if (node->prev) {
            node->prev->next = node->next;
        }
        if (list->head == node) {
            list->head = node->next;
        }
        if (list->tail == node) {
            list->tail = node->prev;
        }
    }
}

extern "C" void __fastcall PooledList_SwapItems(void *firstItem,
                                                void *secondItem,
                                                PooledListHead *list) {
    if (!firstItem || !secondItem || !list || secondItem == firstItem) {
        return;
    }

    PooledListNode *firstNode = static_cast<PooledListNode *>(firstItem) - 1;
    PooledListNode *secondNode = static_cast<PooledListNode *>(secondItem) - 1;

    if (firstNode->next == secondNode) {
        unlinkItem(firstItem, list);
        PooledList_InsertRelative(firstItem, POOLED_LIST_INSERT_AFTER,
                                  secondItem, list);
        return;
    }

    PooledListNode *firstPrev = firstNode->prev;
    if (firstPrev == secondNode) {
        unlinkItem(secondItem, list);
        PooledList_InsertRelative(secondItem, POOLED_LIST_INSERT_AFTER,
                                  firstItem, list);
        return;
    }

    unlinkItem(firstItem, list);
    PooledList_InsertRelative(firstItem, POOLED_LIST_INSERT_BEFORE,
                              secondItem, list);
    unlinkItem(secondItem, list);

    if (!firstPrev) {
        PooledList_InsertRelative(secondItem, POOLED_LIST_INSERT_BEFORE,
                                  list->head + 1, list);
        return;
    }

    PooledList_InsertRelative(secondItem, POOLED_LIST_INSERT_AFTER,
                              firstPrev + 1, list);
}
