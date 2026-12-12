// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x1a1ad0, 0x1a1c9f) (463 bytes)
// Provisional queue symbol: provisional_sub_1a1ad0
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Vtable / caller evidence:
// - Referenced by UIListBox vtable slot at RVA 0x1b31c8 (adjacent to 0x1a1990
//   unsorted AddItem at 0x1b31c4 and 0x1a1ca0 RemoveItem at 0x1b31cc; same
//   vtable contains 0x1a17f0 input handler which calls UIListBox::SelectHoveredItem
//   at 0x1a1460).
// - Thiscall ABI (`this` in ECX, single stack parameter `UIListItem *item`,
//   callee cleanup `ret 0x4`).
//
// Callee evidence:
// - Direct callee at retail RVA 0x1a22d0 (`UIListItemList::Append`) is called
//   twice (sites 0x1a1bed and 0x1a1c15) with `this = &items` (`this + 0x94`)
//   in ECX and `item` pushed on the stack (`ret 0x4`). Currently unbound in
//   config/bindings.json.

class UIListBox;

struct UIListItem {
    virtual ~UIListItem();                                  // +0x00 (scalar deleting dtor)
    virtual void OnAttach();                                // +0x04
    virtual void VSlot08();                                 // +0x08
    virtual int GetHeight();                                // +0x0C
    virtual int GetWidth();                                 // +0x10
    virtual void VSlot14();                                 // +0x14
    virtual void VSlot18();                                 // +0x18
    virtual int IsGreaterThan(UIListItem *other);           // +0x1C

    UIListItem *next;                                       // +0x04
    UIListItem *prev;                                       // +0x08
    unsigned char pad0C[0x14];
    unsigned int flags;                                     // +0x20
    UIListBox *owner;                                       // +0x24
};

struct UIListItemList {
    UIListItem *head;                                       // +0x00 (UIListBox +0x94)
    UIListItem *tail;                                       // +0x04 (UIListBox +0x98)
    int count;                                              // +0x08 (UIListBox +0x9C)

    // Non-inline callee at retail RVA 0x1a22d0 (unbound in config/bindings.json).
    void Append(UIListItem *item);

    void Prepend(UIListItem *item) {
        if (item) {
            if (head) {
                item->next = head;
                head->prev = item;
                head = item;
            } else {
                head = item;
                tail = item;
            }
            count++;
        }
    }

    void InsertAfter(UIListItem *after, UIListItem *item) {
        if (item) {
            if (after) {
                if (tail == after) {
                    Append(item);
                } else {
                    item->prev = after;
                    item->next = after->next;
                    after->next->prev = item;
                    after->next = item;
                    count++;
                }
            } else {
                Append(item);
            }
        }
    }

    void Unlink(UIListItem *item) {
        if (item) {
            if (item->prev) {
                item->prev->next = item->next;
            } else {
                head = item->next;
            }
            if (item->next) {
                item->next->prev = item->prev;
            } else {
                tail = item->prev;
            }
            item->next = 0;
            item->prev = 0;
            count--;
        }
    }

    void InsertSorted(UIListItem *item) {
        if (item) {
            UIListItem *cur = tail;
            if (!cur) {
                Prepend(item);
            } else {
                while (cur && cur->IsGreaterThan(item)) {
                    cur = cur->prev;
                }
                if (cur) {
                    InsertAfter(cur, item);
                } else {
                    Prepend(item);
                }
            }
        }
    }
};

enum UIWidgetFlags {
    UIWIDGET_FLAG_DIRTY_SCROLL = 0x200
};

enum UIListScrollMode {
    UILIST_SCROLL_MODE_MASK   = 0x30,
    UILIST_SCROLL_MODE_BOTTOM = 0x10
};

class UIListBox {
public:
    virtual void _dr_no_vtable_key();
    virtual void AddItemSorted(UIListItem *item);

    unsigned char pad04[0x1C];
    int viewHeight;                                         // +0x20
    unsigned int widgetFlags;                               // +0x24
    unsigned char pad28[0x20];
    unsigned int listFlags;                                 // +0x48
    int maxItems;                                           // +0x4C
    int selectedIndex;                                      // +0x50
    int hoverIndex;                                         // +0x54
    int columnCount;                                        // +0x58
    unsigned char pad5C[0x08];
    int scrollY;                                            // +0x64
    unsigned char pad68[0x04];
    int contentWidth;                                       // +0x6C
    int contentHeight;                                      // +0x70
    unsigned char pad74[0x04];
    int maxItemWidth;                                       // +0x78
    int maxItemHeight;                                      // +0x7C
    unsigned char pad80[0x14];
    UIListItemList items;                                   // +0x94
};

void UIListBox::AddItemSorted(UIListItem *item) {
    if (!item) {
        return;
    }

    item->owner = this;
    item->OnAttach();

    if (item->GetWidth() > maxItemWidth) {
        maxItemWidth = item->GetWidth();
    }
    if (item->GetHeight() > maxItemHeight) {
        maxItemHeight = item->GetHeight();
    }

    if (maxItems == items.count) {
        UIListItem *oldest = items.head;
        if (oldest) {
            items.Unlink(oldest);
            delete oldest;
        }
    }

    items.InsertSorted(item);

    contentWidth = maxItemWidth * columnCount;
    contentHeight = ((items.count + columnCount - 1) / columnCount) * maxItemHeight;

    if ((listFlags & UILIST_SCROLL_MODE_MASK) == UILIST_SCROLL_MODE_BOTTOM) {
        scrollY = (items.count / columnCount) * maxItemHeight - viewHeight;
        if (scrollY < 0) {
            scrollY = 0;
        }
        widgetFlags |= UIWIDGET_FLAG_DIRTY_SCROLL;
    }
}
