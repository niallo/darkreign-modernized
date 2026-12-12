// GOG 2.1.0.46 DKREIGN.EXE [0x1a20a0, 0x1a212f) (143 bytes)
// Queue symbol: provisional_sub_1a20a0
// Semantic symbol: UIListBox::ClearItems()
// Mangled symbol: ?ClearItems@UIListBox@@QAEXXZ
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Removes and deletes every UIListItem in this->items (+0x94), resets
// scrollX (+0x60), scrollY (+0x64), contentWidth (+0x6c), and contentHeight
// (+0x70) to 0, and sets UIWIDGET_FLAG_DIRTY_SCROLL (0x200) on widgetFlags
// (+0x24).

class UIListBox;

struct UIListItem {
    virtual ~UIListItem(); // +0x00 (scalar deleting dtor)

    UIListItem *next;      // +0x04
    UIListItem *prev;      // +0x08
    unsigned char pad0C[0x14];
    unsigned int flags;    // +0x20
    UIListBox *owner;      // +0x24
};

struct UIListItemList {
    UIListItem *head;      // +0x00 (UIListBox +0x94)
    UIListItem *tail;      // +0x04 (UIListBox +0x98)
    int count;             // +0x08 (UIListBox +0x9C)

    void Unlink(UIListItem *item) {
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
};

enum UIWidgetFlags {
    UIWIDGET_FLAG_DIRTY_SCROLL = 0x200
};

class UIListBox {
public:
    void ClearItems();

    unsigned char pad00[0x24];
    unsigned int widgetFlags; // +0x24
    unsigned char pad28[0x38];
    int scrollX;              // +0x60
    int scrollY;              // +0x64
    unsigned char pad68[0x04];
    int contentWidth;         // +0x6C
    int contentHeight;        // +0x70
    unsigned char pad74[0x20];
    UIListItemList items;     // +0x94
};

void UIListBox::ClearItems() {
    while (items.head) {
        UIListItem *item = items.head;
        items.Unlink(item);
        delete item;
    }
    scrollY = 0;
    scrollX = 0;
    contentHeight = 0;
    contentWidth = 0;
    widgetFlags |= UIWIDGET_FLAG_DIRTY_SCROLL;
}
