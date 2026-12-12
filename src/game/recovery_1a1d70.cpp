// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x1a1d70, 0x1a1de3) (115 bytes).
// Queue symbol: provisional_sub_1a1d70 -> semantic name: UIListBox::DetachItem.
// Compiler profile: vc42-squad.
//
// Unlinks item from the doubly linked list this->items (+0x94), decrements
// items.count, and recalculates contentWidth (+0x6c) and contentHeight (+0x70).

class UIListBox;

struct UIListItem {
    void *vtable;             // +0x00
    UIListItem *next;         // +0x04
    UIListItem *prev;         // +0x08
    unsigned char pad0C[0x14];
    unsigned int flags;       // +0x20
    UIListBox *owner;         // +0x24
};

struct UIListItemList {
    UIListItem *head;         // +0x00 (UIListBox +0x94)
    UIListItem *tail;         // +0x04 (UIListBox +0x98)
    int count;                // +0x08 (UIListBox +0x9c)
};

class UIListBox {
public:
    void *vtable;             // +0x00
    unsigned char pad04[0x54];
    int columnCount;          // +0x58
    unsigned char pad5C[0x10];
    int contentWidth;         // +0x6c
    int contentHeight;        // +0x70
    unsigned char pad74[0x04];
    int maxItemWidth;         // +0x78
    int maxItemHeight;        // +0x7c
    unsigned char pad80[0x14];
    UIListItemList items;     // +0x94

    void DetachItem(UIListItem *item);
};

void UIListBox::DetachItem(UIListItem *item) {
    if (item->prev != 0) {
        item->prev->next = item->next;
    } else {
        items.head = item->next;
    }
    if (item->next != 0) {
        item->next->prev = item->prev;
    } else {
        items.tail = item->prev;
    }
    item->prev = 0;
    item->next = 0;
    items.count--;

    contentWidth = maxItemWidth * columnCount;
    contentHeight = ((items.count + columnCount - 1) / columnCount) * maxItemHeight;
}
