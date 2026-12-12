// Retail RVA: 0x1a21f0 (63 bytes, [0x1a21f0, 0x1a222f))
// Provisional queue symbol: provisional_sub_1a21f0
// Semantic role: Finds a UIListItem in the linked list and selects it by 0-based index via vtable+0x44.

struct UIListItem {
    int reserved0;
    UIListItem* next;
};

class UIListBox {
public:
    virtual void vslot0(void) {}
    virtual void vslot1(void) {}
    virtual void vslot2(void) {}
    virtual void vslot3(void) {}
    virtual void vslot4(void) {}
    virtual void vslot5(void) {}
    virtual void vslot6(void) {}
    virtual void vslot7(void) {}
    virtual void vslot8(void) {}
    virtual void vslot9(void) {}
    virtual void vslot10(void) {}
    virtual void vslot11(void) {}
    virtual void vslot12(void) {}
    virtual void vslot13(void) {}
    virtual void vslot14(void) {}
    virtual void vslot15(void) {}
    virtual void vslot16(void) {}
    virtual void SelectByIndex(int index) {}

    unsigned char pad0[0x90];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_148_0[8];
#endif
    UIListItem* firstItem;  // 0x94

    void SelectItem(UIListItem* targetItem);
};

void UIListBox::SelectItem(UIListItem* targetItem) {
    int index = 0;
    if (targetItem != 0) {
        UIListItem* node = this->firstItem;
        index = 1;
        while (node != 0 && node != targetItem) {
            node = node->next;
            index++;
        }
        if (node != targetItem) {
            index = 0;
        }
    }
    if (index != 0) {
        this->SelectByIndex(index - 1);
    }
}
