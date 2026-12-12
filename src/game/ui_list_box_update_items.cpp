// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x1a1df0, 0x1a1e17) (39 bytes)
// Provisional queue symbol: provisional_sub_1a1df0
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Behavior:
// - Walks `items.head` (`this + 0x94`) and invokes virtual slot 1 (+0x04)
//   on each `UIListItem` in the list.

struct UIListItem {
    virtual ~UIListItem();          // +0x00
    virtual void Update();          // +0x04

    UIListItem *next;               // +0x04
};

struct UIListItemList {
    UIListItem *head;               // +0x00 (UIListBox +0x94)
};

class UIListBox {
public:
    void UpdateItems();

    unsigned char pad00[0x94];
    UIListItemList items;           // +0x94
};

void UIListBox::UpdateItems()
{
    UIListItem *item = items.head;
    while (item) {
        item->Update();
        item = item ? item->next : 0;
    }
}
