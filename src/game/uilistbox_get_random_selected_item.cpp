// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x1a16d0, 0x1a175a) (138 bytes)
// Bound symbol: ?GetRandomSelectedItem@UIListBox@@QAEPAUUIListItem@@XZ
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Caller evidence:
// - 0xe6c77 and 0xe6db4 call 0x1a16d0 with `this` in ECX, 0 stack args,
//   returning UIListItem* in EAX.

extern "C" {
__declspec(dllimport) int __cdecl rand(void);
}

struct UIListItem {
    void *vtable;               // +0x00
    UIListItem *next;           // +0x04
    unsigned char pad08[0x18];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_32_0[4];
#endif
    unsigned int flags;         // +0x20 (bit 0 = selected)
};

class UIListBox {
public:
    unsigned char pad00[0x50];
    int selectedIndex;          // +0x50
    unsigned char pad54[0x40];
    UIListItem *itemHead;       // +0x94
    int reserved98;             // +0x98
    int itemCount;              // +0x9C

    static UIListItem *NextItem(UIListItem *node) {
        return node != 0 ? node->next : 0;
    }

    UIListItem *GetRandomSelectedItem();
};

UIListItem *UIListBox::GetRandomSelectedItem() {
    int selectedCount = 0;
    int index = 0;

    if (itemCount == 0) {
        return 0;
    }

    UIListItem **selectedItems = new UIListItem *[itemCount];
    UIListItem **writePtr = selectedItems;
    UIListItem *node = itemHead;
    for (;;) {
        if (node == 0) {
            break;
        }
        if ((node->flags & 1) != 0 || selectedIndex == index) {
            *writePtr++ = node;
            selectedCount++;
        }
        index++;
        node = NextItem(node);
    }

    UIListItem *chosen;
    if (selectedCount != 0) {
        chosen = selectedItems[rand() % selectedCount];
    } else {
        chosen = 0;
    }

    delete [] selectedItems;
    return chosen;
}
