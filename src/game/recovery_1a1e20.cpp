// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x1a1e20, 0x1a1e8f) (111 bytes).
// Queue symbol: provisional_sub_1a1e20 -> semantic name: UIListBox::ScrollToItem.
// Compiler profile: vc42-squad.
//
// Computes scrollX (+0x60) and scrollY (+0x64) for the given item index, clamps
// scrollY against the bottom scroll extent, sets UIWIDGET_FLAG_DIRTY_SCROLL
// (0x200) on widgetFlags (+0x24), and invokes vtable slot 23 (+0x5c).

enum UIWidgetFlags {
    UIWIDGET_FLAG_DIRTY_SCROLL = 0x200
};

struct UIListItemList {
    void *head;               // +0x00 (UIListBox +0x94)
    void *tail;               // +0x04 (UIListBox +0x98)
    int count;                // +0x08 (UIListBox +0x9c)
};

class UIListBox {
public:
    unsigned char pad04[0x1C];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_32_0[8];
#endif
    int viewHeight;           // +0x20
    unsigned int widgetFlags; // +0x24
    unsigned char pad28[0x30];
    int columnCount;          // +0x58
    unsigned char pad5C[0x04];
    int scrollX;              // +0x60
    int scrollY;              // +0x64
    unsigned char pad68[0x10];
    int maxItemWidth;         // +0x78
    int maxItemHeight;        // +0x7c
    unsigned char pad80[0x14];
    UIListItemList items;     // +0x94

    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void UpdateScrollBars(); // +0x5c (slot 23)

    void ScrollToItem(int itemIndex);
};

void UIListBox::ScrollToItem(int itemIndex) {
    scrollX = maxItemWidth * itemIndex;
    scrollY = maxItemHeight * itemIndex;

    scrollY = scrollY / columnCount;
    scrollX = scrollX % (columnCount * maxItemHeight);

    int maxScrollY = (items.count / columnCount) * maxItemHeight - viewHeight;
    if (scrollY > maxScrollY) {
        scrollY = maxScrollY;
        if (scrollY < 0) {
            scrollY = 0;
        }
        widgetFlags |= UIWIDGET_FLAG_DIRTY_SCROLL;
    }
    widgetFlags |= UIWIDGET_FLAG_DIRTY_SCROLL;
    UpdateScrollBars();
}
