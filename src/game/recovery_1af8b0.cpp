// Clean-room recovery of GOG 2.1.0.46 DKREIGN.EXE RVA 0x1af8b0 (47 bytes).
// Queue symbol: provisional_sub_1af8b0 -> semantic name: UiDropdown::AddItemSorted.
// Calls UIListBox::AddItemSorted (?AddItemSorted@UIListBox@@UAEXPAUUIListItem@@@Z, RVA 0x1a1ad0).

struct UIListItem;

class UIListBox {
public:
    unsigned char basePad04[0x6c];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_112_0[8];
#endif
    int listMetric; // +0x70

    virtual void AddItemSorted(UIListItem *item);
};

class UiDropdown : public UIListBox {
public: virtual void _dr_no_vtable_key();
public:
    unsigned char dropdownPad74[0x118]; // +0x74..+0x18b
    int savedListMetric;                // +0x18c
    UIListItem *selectedItem;           // +0x190

    virtual void AddItemSorted(UIListItem *item);
};

void UiDropdown::AddItemSorted(UIListItem *item) {
    if (selectedItem == 0) {
        selectedItem = item;
    }
    UIListBox::AddItemSorted(item);
    savedListMetric = listMetric;
}
