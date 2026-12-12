// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Retail span: [0x1a2310, 0x1a235d) (77 bytes)
// Compiler profile: vc42-cxx-eh (Visual C++ 4.2 10.20.6166)
//
// Caller & layout evidence:
// - Called at RVA 0x1332c4 with `this` in ECX loaded from global RVA 0x30f4d8
//   (constructed at RVA 0x128ebd via RVA 0xe61c0 with name "ChatMessageBar" and
//   output pointer RVA 0x30f4dc stored at `[this+0x4c]`, `selectedItem` initialized
//   to 0 at `[this+0x48]`).
// - Adjacent method at RVA 0x1a2360 handles mutually exclusive child selection
//   (deselects previous `[this+0x48]`, assigns new `[this+0x48]`, and executes
//   an inlined copy of this index-sync loop at RVA 0x1a23a5..0x1a23e3).
// - Inherits `PanelLink` (`+0x04` nextSibling, `+0x08` firstChild) and `PanelRect`
//   via `Panel`, consistent with `src/increment_panel_ctor.cpp`.
// - No external symbol references or relocations; pure register/memory leaf.

struct PanelLink {
    const void **vtable;          // +0x00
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
    unsigned state;               // +0x28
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

    void SyncSelectedIndex();
};

void UIRadioGroup::SyncSelectedIndex() {
    if (!selectedIndexOut) {
        return;
    }

    if (!selectedItem) {
        *selectedIndexOut = -1;
        return;
    }

    *selectedIndexOut = FindChildIndex(selectedItem);
}
