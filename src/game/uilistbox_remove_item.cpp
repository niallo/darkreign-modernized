// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x1a1ca0, 0x1a1d6a) (202 bytes)
// Provisional queue symbol: provisional_sub_1a1ca0
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Vtable / caller evidence:
// - Referenced by UIListBox vtable slot 21 (+0x54) at RVA 0x1b31cc (adjacent
//   to 0x1a1990 unsorted AddItem at 0x1b31c4 and 0x1a1ad0 AddItemSorted at
//   0x1b31c8; see src/uilistbox_add_item_sorted.cpp and
//   src/editor_item_helper.cpp).
// - Thiscall ABI (`this` in ECX, single stack parameter `UIListItem *item`,
//   callee cleanup `ret 0x4`).
//
// Behavior:
// - Walks `items.head` looking for `item` (if `item != 0`), then unlinks
//   `item` from the doubly linked list `items` (`this + 0x94`), decrements
//   `items.count`, invokes `delete item` (virtual scalar deleting destructor
//   at vtable slot 0 with flag 1), recalculates `contentWidth` and
//   `contentHeight`, and clamps `scrollY` if it now exceeds the bottom
//   scroll extent (setting `UIWIDGET_FLAG_DIRTY_SCROLL` when clamped).

class UIListBox;

struct UIListItem {
    virtual ~UIListItem();                                  // +0x00 (scalar deleting dtor)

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

    void Find(UIListItem *item) {
        if (item) {
            UIListItem *cur = head;
            while (cur && cur != item) {
                cur = cur->next;
            }
        }
    }

    void Unlink(UIListItem *item) {
        Find(item);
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
        item->prev = 0;
        item->next = 0;
        count--;
    }
};

enum UIWidgetFlags {
    UIWIDGET_FLAG_DIRTY_SCROLL = 0x200
};

class UIListBox {
public:
    virtual void RemoveItem(UIListItem *item);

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

void UIListBox::RemoveItem(UIListItem *item) {
    items.Unlink(item);
    delete item;

    contentWidth = maxItemWidth * columnCount;
    contentHeight = ((items.count + columnCount - 1) / columnCount) * maxItemHeight;

    int maxScrollY = (items.count / columnCount) * maxItemHeight - viewHeight;
    if (scrollY > maxScrollY) {
        scrollY = maxScrollY;
        if (scrollY < 0) {
            scrollY = 0;
        }
        widgetFlags |= UIWIDGET_FLAG_DIRTY_SCROLL;
    }
}
