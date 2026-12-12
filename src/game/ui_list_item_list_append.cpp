// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1a22d0, 0x1a230a) (58 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Existing binding / queue symbol: ?Append@UIListItemList@@QAEXPAUUIListItem@@@Z.
// Callers at 0x1a1bec and 0x1a1c14 (UIListBox::AddItemSorted) append UIListItem nodes
// to an intrusive doubly-linked UIListItemList (head at +0x00, tail at +0x04, count at +0x08;
// node next at +0x04, prev at +0x08).
// Compiler profile: vc42-squad.

struct UIListItem {
    const void *vtable; // +0x00
    UIListItem *next;   // +0x04
    UIListItem *prev;   // +0x08
};

struct UIListItemList {
    UIListItem *head;   // +0x00
    UIListItem *tail;   // +0x04
    int count;          // +0x08

    void Append(UIListItem *item);
};

void UIListItemList::Append(UIListItem *item) {
    if (item) {
        if (tail) {
            item->prev = tail;
            tail->next = item;
            tail = item;
        } else {
            head = item;
            tail = item;
        }
        count++;
    }
}
