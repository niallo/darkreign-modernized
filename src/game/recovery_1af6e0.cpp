// Clean-room reconstruction of RVA 0x1af6e0 (size 61 B)
// Queue symbol: provisional_sub_1af6e0
// Semantic symbol: UiSelectionList::SelectByItemId (?SelectByItemId@UiSelectionList@@QAEXH@Z)

struct UiListItem {
    unsigned char padding0[0x04];
    UiListItem* next;
    unsigned char padding1[0x40];
    int itemId;

    UiListItem* GetNext() {
        return this ? next : 0;
    }
};

struct UiSelectionList {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void SelectByIndex(int index);

    unsigned char padding[0x90];
    UiListItem* headItem;

    void SelectByItemId(int targetId);
};

void UiSelectionList::SelectByItemId(int targetId) {
    UiListItem* node = headItem;
    int index = 0;
    while (node != 0) {
        if (node->itemId == targetId) {
            SelectByIndex(index);
            return;
        }
        node = node->GetNext();
        index++;
    }
}
