// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Retail span: [0x1a2400, 0x1a24b1) (177 bytes)
// Provisional queue symbol: provisional_sub_1a2400
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Caller & layout evidence:
// - Called at 19 sites (e.g. RVA 0xdf6bd, 0x10d27e, 0x10d28b, 0x10d298) with
//   UIRadioGroup `this` in ECX and a PanelLink* item (or 0 to clear selection)
//   pushed on the stack; callee cleans 4 bytes (`ret 0x4`).
// - Adjacent to UIRadioGroup::SyncSelectedIndex at [0x1a2310, 0x1a235d)
//   (src/ui_listbox_1a2310.cpp) and the click/selection handler at [0x1a2360, 0x1a23f7).
// - Constructs a 0x28-byte UIEvent on the stack (vtable _g_meBrushEventVtable at
//   0x1b28c0, embedded UiPoint at +0x1c with vtable _editMemberTable at 0x1b26a8),
//   notifies the previously selected child via vtable +0x18 with code 1, updates
//   selectedItem (+0x48), notifies the newly selected child via vtable +0x18 with
//   code 2, and syncs *selectedIndexOut (+0x4c) to the child's sibling index (or -1).

extern "C" {
extern const void *pointDispatch[];      // RVA 0x1b26a8 (UiPoint vtable)
extern const void *g_meBrushEventVtable[]; // RVA 0x1b28c0 (UIEvent vtable)
}

struct UiPoint {
    const void **vtable;          // +0x00 (_editMemberTable at 0x1b26a8)
    int x;                        // +0x04
    int y;                        // +0x08

    UiPoint() : vtable(pointDispatch) {}
};

struct UIEvent {
    const void **vtable;          // +0x00 (_g_meBrushEventVtable at 0x1b28c0)
    int x;                        // +0x04
    int y;                        // +0x08
    int eventFlags;               // +0x0c
    int eventData1;               // +0x10
    int eventData2;               // +0x14
    int reserved18;               // +0x18
    UiPoint origin;               // +0x1c

    UIEvent() {
        eventFlags = 0;
        y = 0;
        x = 0;
        eventData1 = 0;
        eventData2 = 0;
        vtable = g_meBrushEventVtable;
    }
};

struct PanelLink {
    virtual void VSlot00();
    virtual void VSlot04();
    virtual void VSlot08();
    virtual void VSlot0C();
    virtual void VSlot10();
    virtual void VSlot14();
    virtual void NotifySelection(int state, UIEvent *event, int flags); // +0x18

    PanelLink *nextSibling;       // +0x04
    PanelLink *firstChild;        // +0x08
    PanelLink *parent;            // +0x0c

    int FindChildIndex(PanelLink *target) {
        PanelLink *child = firstChild;
        int index = 0;
        int found = 0;

        while (child && !found) {
            if (child == target) {
                found = 1;
            } else {
                index++;
                child = child->nextSibling;
            }
        }

        return found ? index : -1;
    }
};

struct PanelRect {
    const void **vtable;          // +0x10
    int left;                     // +0x14
    int top;                      // +0x18
    int width;                    // +0x1c
    int height;                   // +0x20
};

struct Panel : PanelLink, PanelRect {
    unsigned flags;               // +0x24

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_40_0[4];
#endif
    unsigned state;               // +0x28

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_44_1[4];
#endif
    char *nameText;               // +0x2c
    unsigned nameCapacity;        // +0x30
    unsigned nameLength;          // +0x34
    unsigned panelReserved[3];    // +0x38..+0x43
    Panel *owner;                 // +0x44
};

class UIRadioGroup : public Panel {
public:
    PanelLink *selectedItem;      // +0x48
    int *selectedIndexOut;        // +0x4c

    void SyncSelectedIndex() {
        if (!selectedIndexOut) {
            return;
        }

        if (!selectedItem) {
            *selectedIndexOut = -1;
            return;
        }

        *selectedIndexOut = FindChildIndex(selectedItem);
    }

    void SelectItem(PanelLink *item);
};

void UIRadioGroup::SelectItem(PanelLink *item) {
    UIEvent event;

    if (selectedItem) {
        selectedItem->NotifySelection(1, &event, 0);
    }

    selectedItem = item;
    if (selectedItem) {
        selectedItem->NotifySelection(2, &event, 0);
    }

    SyncSelectedIndex();
}
