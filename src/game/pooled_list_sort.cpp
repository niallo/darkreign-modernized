// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE (decoded SHA-256
// c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// Target RVA: 0x65010, span [0x65010, 0x650e6) (214 bytes)
// Queue / provisional symbol: provisional_sub_65010
//
// In-place selection sort for a doubly-linked header-prefixed pooled list.
// Each item pointer is preceded by an 8-byte PooledListNode header { prev, next }.

struct PooledListNode {
    PooledListNode *prev;
    PooledListNode *next;
};

struct PooledListHead {
    PooledListNode *head;
    PooledListNode *tail;
};

struct PooledList {
    void *pool;
    PooledListHead items;
};

typedef short (__fastcall *PooledListCompareFn)(const void *lhs, const void *rhs);

extern "C" {
void __fastcall PooledList_SwapItems(void *firstItem,
                                     void *secondItem,
                                     PooledListHead *list);
}

static inline void *getHeadItem(PooledList *list) {
    if (list && list->items.head) {
        return list->items.head + 1;
    }
    return 0;
}

static inline void *getNextItem(void *item) {
    if (item) {
        PooledListNode *next = (static_cast<PooledListNode *>(item) - 1)->next;
        item = next ? static_cast<void *>(next + 1) : 0;
    }
    return item;
}

extern "C" void __fastcall PooledList_Sort(PooledList *list,
                                           short direction,
                                           int fieldOffset,
                                           PooledListCompareFn compare) {
    void *current = getHeadItem(list);
    void *selected;
    void *candidate;
    while (current != 0) {
        if (!getNextItem(current)) {
            break;
        }

        selected = current;
        candidate = getNextItem(current);
        while (candidate != 0) {
            short cmp = compare(static_cast<char *>(selected) + fieldOffset,
                                static_cast<char *>(candidate) + fieldOffset);
            if ((direction < 0 && cmp < 0) || (direction > 0 && cmp > 0)) {
                selected = candidate;
            }
            candidate = getNextItem(candidate);
        }

        if (selected != current) {
            PooledList_SwapItems(selected, current, &list->items);
        }

        current = getNextItem(selected);
    }
}
