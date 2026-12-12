// RVA 0x1aedb0, size 27 B (queue symbol: provisional_sub_1aedb0).
// Calls virtual method at vtable+0x8 on embedded member at offset 0xa4,
// then calls UIListBox::UpdateItems().

struct UIListBoxItemCollection {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Clear();
};

class UIListBox {
public:
    unsigned char pad00[0xa4];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_164_0[8];
#endif
    UIListBoxItemCollection items;

    void UpdateItems();
};

class TiBitmapListBox : public UIListBox {
public:
    void ClearItems();
};

void TiBitmapListBox::ClearItems() {
    items.Clear();
    UpdateItems();
}
