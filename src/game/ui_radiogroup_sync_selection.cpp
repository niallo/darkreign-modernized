// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Retail span: [0x1a24c0, 0x1a25bc) (252 bytes)
// Provisional queue symbol: provisional_sub_1a24c0
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Layout & sibling evidence:
// - Adjacent to UIRadioGroup::SelectItem at [0x1a2400, 0x1a24b1) (src/ui_1a2400.cpp)
//   and UIRadioGroup::SyncSelectedIndex at [0x1a2310, 0x1a235d).
// - Reads *selectedIndexOut (+0x4c):
//   - If -1: notifies previous selectedItem (+0x48) via vtable +0x18 with code 1
//     and a stack-constructed UIEvent (vtable _g_meBrushEventVtable at 0x1b28c0,
//     embedded UiPoint with vtable _editMemberTable at 0x1b26a8), then clears
//     selectedItem to 0.
//   - Otherwise: walks firstChild (+0x08) via nextSibling (+0x04) to find the
//     child at *selectedIndexOut. If found, notifies previous selectedItem with
//     code 1, updates selectedItem to that child, and notifies it with code 4.
//     If not found, clears selectedItem to 0.
// - Calls UIWidget::IsHidden() (RVA 0x19ffe0); if not hidden, invokes virtual
//   method at vtable +0x20 with argument 0.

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
        vtable = g_meBrushEventVtable;
        eventFlags = 0;
        y = 0;
        x = 0;
        eventData1 = 0;
        eventData2 = 0;
    }
};

class UIWidget {
public:
    virtual void VSlot00();
    virtual void VSlot04();
    virtual void VSlot08();
    virtual void VSlot0C();
    virtual void VSlot10();
    virtual void VSlot14();
    virtual void NotifySelection(int state, UIEvent *event, int flags); // +0x18
    virtual void VSlot1C();
    virtual void Redraw(int flags);                                     // +0x20

    UIWidget *nextSibling;        // +0x04
    UIWidget *firstChild;         // +0x08
    UIWidget *parent;             // +0x0c

    int IsHidden();               // RVA 0x19ffe0 (?IsHidden@UIWidget@@QAEHXZ)
};

struct PanelRect {
    const void **vtable;          // +0x10
    int left;                     // +0x14
    int top;                      // +0x18
    int width;                    // +0x1c
    int height;                   // +0x20
};

struct Panel : UIWidget, PanelRect {
    unsigned flags;               // +0x24
    unsigned state;               // +0x28
    char *nameText;               // +0x2c
    unsigned nameCapacity;        // +0x30
    unsigned nameLength;          // +0x34
    unsigned panelReserved[3];    // +0x38..+0x43
    Panel *owner;                 // +0x44
};

class UIRadioGroup : public Panel {
public:
    UIWidget *selectedItem;       // +0x48
    int *selectedIndexOut;        // +0x4c

    void SyncSelectionFromIndex();
};

void UIRadioGroup::SyncSelectionFromIndex() {
    int targetIndex = *selectedIndexOut;

    if (targetIndex == -1) {
        if (selectedItem) {
            UIEvent event;
            selectedItem->NotifySelection(1, &event, 0);
        }
        selectedItem = 0;
    } else {
        UIWidget *child = firstChild;
        int index = 0;
        int found = 0;

        while (child && !found) {
            if (index == targetIndex) {
                found = 1;
            } else {
                index++;
                child = child->nextSibling;
            }
        }

        if (found) {
            if (selectedItem) {
                UIEvent event;
                selectedItem->NotifySelection(1, &event, 0);
            }
            selectedItem = child;
            {
                UIEvent event;
                selectedItem->NotifySelection(4, &event, 0);
            }
        } else {
            selectedItem = 0;
        }
    }

    if (!IsHidden()) {
        Redraw(0);
    }
}
