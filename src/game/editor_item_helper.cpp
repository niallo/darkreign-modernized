// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x1a1990, 0x1a1ac9) (313 bytes)
// Provisional queue symbol: provisional_sub_1a1990
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Vtable / caller evidence:
// - Referenced by UIListBox primary vtable (RVA 0x1b33d8) at slot 19 (+0x4c,
//   RVA 0x1b3424) and derived vtable (RVA 0x1b3178) at slot 19 (+0x4c, RVA
//   0x1b31c4), immediately preceding UIListBox::AddItemSorted (0x1a1ad0, slot
//   20 / +0x50) and RemoveItem (0x1a1ca0, slot 21 / +0x54).
// - Direct caller at RVA 0x1af89c passes `this` in ECX and one `UIListItem *`
//   stack argument (`ret 0x4`).
// - Calls virtual slot 23 (+0x5c, 0x1a0d40 RefreshDisplay) on `this` after
//   updating content dimensions and scroll state.
// - No direct external calls or data references (pure virtual dispatch +
//   inlined doubly-linked list manipulation).

class UIListBox;

struct UIListItem {
    virtual ~UIListItem();                                  // +0x00 (scalar deleting dtor)
    virtual void OnAttach();                                // +0x04
    virtual void VSlot08();                                 // +0x08
    virtual int GetHeight();                                // +0x0C
    virtual int GetWidth();                                 // +0x10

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

    void Append(UIListItem *item) {
        if (item) {
            if (tail) {
                item->prev = tail;
                tail->next = item;
            } else {
                head = item;
            }
            tail = item;
            count++;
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
    virtual ~UIListBox();                                   // +0x00 (slot 0)
    virtual void VSlot04();                                 // +0x04 (slot 1)
    virtual void VSlot08();                                 // +0x08 (slot 2)
    virtual void VSlot0C();                                 // +0x0C (slot 3)
    virtual void VSlot10();                                 // +0x10 (slot 4)
    virtual void VSlot14();                                 // +0x14 (slot 5)
    virtual void VSlot18();                                 // +0x18 (slot 6)
    virtual void VSlot1C();                                 // +0x1C (slot 7)
    virtual void Draw(int mode);                            // +0x20 (slot 8)
    virtual void VSlot24();                                 // +0x24 (slot 9)
    virtual void VSlot28();                                 // +0x28 (slot 10)
    virtual void VSlot2C();                                 // +0x2C (slot 11)
    virtual void VSlot30();                                 // +0x30 (slot 12)
    virtual void VSlot34();                                 // +0x34 (slot 13)
    virtual void VSlot38();                                 // +0x38 (slot 14)
    virtual void DrawItem(void *item, int mode);            // +0x3C (slot 15)
    virtual void VSlot40();                                 // +0x40 (slot 16)
    virtual void VSlot44();                                 // +0x44 (slot 17)
    virtual void VSlot48();                                 // +0x48 (slot 18)
    virtual void AddItem(UIListItem *item);                 // +0x4C (slot 19)
    virtual void AddItemSorted(UIListItem *item);           // +0x50 (slot 20)
    virtual void RemoveItem(UIListItem *item);              // +0x54 (slot 21)
    virtual void VSlot58();                                 // +0x58 (slot 22)
    virtual void RefreshDisplay();                          // +0x5C (slot 23)

    unsigned char pad04[0x1C];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_32_0[8];
#endif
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

void UIListBox::AddItem(UIListItem *item) {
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

    items.Append(item);

    contentWidth = maxItemWidth * columnCount;
    contentHeight = ((items.count + columnCount - 1) / columnCount) * maxItemHeight;

    if ((listFlags & UILIST_SCROLL_MODE_MASK) == UILIST_SCROLL_MODE_BOTTOM) {
        scrollY = (items.count / columnCount) * maxItemHeight - viewHeight;
        if (scrollY < 0) {
            scrollY = 0;
        }
        widgetFlags |= UIWIDGET_FLAG_DIRTY_SCROLL;
    }

    RefreshDisplay();
}
