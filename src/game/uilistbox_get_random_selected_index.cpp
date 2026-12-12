// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x1a1760, 0x1a17ea) (138 bytes)
// Provisional queue symbol: provisional_sub_1a1760
// Proposed semantic symbol: ?GetRandomSelectedIndex@UIListBox@@QAEHXZ
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Caller evidence:
// - 0xed882 calls 0x1a1760 with `this` in ECX, 0 stack args, storing EAX
//   as the selected index.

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

    int GetRandomSelectedIndex();
};

int UIListBox::GetRandomSelectedIndex() {
    int selectedCount = 0;
    int index = 0;

    if (itemCount == 0) {
        return 0;
    }

    int *selectedIndices = new int[itemCount];
    int *writePtr = selectedIndices;
    UIListItem *node = itemHead;
    for (;;) {
        if (node == 0) {
            break;
        }
        if ((node->flags & 1) != 0 || selectedIndex == index) {
            *writePtr++ = index;
            selectedCount++;
        }
        index++;
        node = NextItem(node);
    }

    int chosen;
    if (selectedCount != 0) {
        chosen = selectedIndices[rand() % selectedCount];
    } else {
        chosen = 0;
    }

    delete [] selectedIndices;
    return chosen;
}
