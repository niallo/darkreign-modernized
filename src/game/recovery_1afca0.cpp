// Clean-room reconstruction of RVA 0x1afca0 (size 53 B)
// Queue symbol: provisional_sub_1afca0
// Semantic symbol: UiDropdown::SetSelectedIndex (?SetSelectedIndex@UiDropdown@@QAEXH@Z)

struct UIListItem {
    unsigned char padding[0x04];
    UIListItem* next;
};

struct UiDropdown {
    unsigned char padding0[0x24];
    unsigned int flags;
    unsigned char padding1[0x28];
    int selectedIndex;
    unsigned char padding2[0x40];
    UIListItem* headItem;
    unsigned char padding3[0xf8];
    UIListItem* selectedItem;

    void SetSelectedIndex(int index);
};

void UiDropdown::SetSelectedIndex(int index) {
    flags |= 0x200;
    selectedIndex = index;
    UIListItem* node = headItem;
    while (node != 0 && index != 0) {
        node = node->next;
        index--;
    }
    selectedItem = node;
}
