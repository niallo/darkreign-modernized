// Clean-room reconstruction of RVA 0x1af690 (size 67 B)
// Queue symbol: provisional_sub_1af690
// Semantic symbol: UiSelectionList::ClearSubLists (?ClearSubLists@UiSelectionList@@QAEXXZ)

struct UiSubList {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Clear();
    unsigned char padding[0x2c];
};

struct UiSelectionList {
    unsigned char padding[0xa4];
    UiSubList subLists[4];

    void ClearSubLists();
};

void UiSelectionList::ClearSubLists() {
    subLists[0].Clear();
    subLists[1].Clear();
    subLists[2].Clear();
    subLists[3].Clear();
}
