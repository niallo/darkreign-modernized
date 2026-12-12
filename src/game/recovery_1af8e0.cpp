// Clean-room reconstruction of RVA 0x1af8e0 (size 64 B)
// Queue symbol: provisional_sub_1af8e0
// Semantic symbol: UiDropdown::RemoveItem (?RemoveItem@UiDropdown@@UAEXPAUUIListItem@@@Z)

struct UIListItem {
    unsigned char padding[0x04];
    UIListItem* next;
};

struct UIListBox {
    virtual void RemoveItem(UIListItem* item);

    unsigned char padding0[0x6c];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_112_0[8];
#endif
    int itemCount;
    unsigned char padding1[0x20];
    UIListItem* headItem;
};

struct UiDropdown : public UIListBox {
public: virtual void _dr_no_vtable_key();
    unsigned char padding2[0xf4];
    int cachedCount;
    UIListItem* selectedItem;

    virtual void RemoveItem(UIListItem* item);
};

void UiDropdown::RemoveItem(UIListItem* item) {
    unsigned char wasSelected = 0;
    if (selectedItem == item) {
        wasSelected = 1;
    }
    UIListBox::RemoveItem(item);
    cachedCount = itemCount;
    if (wasSelected) {
        selectedItem = headItem;
    }
}
