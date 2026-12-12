// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x1a0c70, 0x1a0d33) (195 bytes)
// Provisional queue symbol: provisional_sub_1a0c70
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Caller evidence:
// - 0x1a17f0 (UIListBox::HandleEvent) calls 0x1a0c70 at 0x1a1918 with `this` in
//   ECX and stack arguments (deltaX, deltaY) computed from drag delta
//   `(event->x - event->prevX, event->y - event->prevY)`, callee cleanup `ret 0x8`.
//
// Virtual call evidence:
// - Calls virtual slot +0x20 (`g_uiListBoxVtable[8]` = 0x5a0f70 = UiListBase::Draw)
//   with argument `0` after setting the redraw flag `0x200` on `widgetFlags` (+0x24).

struct UiPoint {
    const void **vtable; // +0x00
    int x;               // +0x04
    int y;               // +0x08
};

struct PanelLink {
    virtual void VSlot00();          // +0x00
    virtual void VSlot04();          // +0x04
    virtual void VSlot08();          // +0x08
    virtual void VSlot0C();          // +0x0C
    virtual void VSlot10();          // +0x10
    virtual void VSlot14();          // +0x14
    virtual void VSlot18();          // +0x18
    virtual void VSlot1C();          // +0x1C
    virtual void Draw(int flags);    // +0x20

    PanelLink *nextSibling;          // +0x04
    PanelLink *firstChild;           // +0x08
    PanelLink *parent;               // +0x0c
};

struct PanelRect {
    const void **vtable;             // +0x00 (+0x10 in Panel)
    int left;                        // +0x04 (+0x14 in Panel)
    int top;                         // +0x08 (+0x18 in Panel)
    int width;                       // +0x0c (+0x1c in Panel)
    int height;                      // +0x10 (+0x20 in Panel)
};

enum PanelFlagBits {
    PANEL_FLAG_DIRTY_REDRAW = 0x200u
};

struct Panel : PanelLink, PanelRect {
    unsigned int flags;              // +0x24
    unsigned int state;              // +0x28
    char *nameText;                  // +0x2c
    unsigned int nameCapacity;       // +0x30
    unsigned int nameLength;         // +0x34
    unsigned int labelFields[3];     // +0x38..+0x43
    Panel *owner;                    // +0x44
};

class UIListBox : public Panel {
public:
    unsigned int canScrollVertical : 1;   // +0x48 bit 0 (0x001)
    unsigned int canScrollHorizontal : 1; // +0x48 bit 1 (0x002)
    unsigned int selectable : 1;          // +0x48 bit 2 (0x004)
    unsigned int multiSelect : 1;         // +0x48 bit 3 (0x008)
    unsigned int autoScrollMode : 2;      // +0x48 bits 4..5 (0x030)
    unsigned int dragMode : 2;            // +0x48 bits 6..7 (0x0c0)
    unsigned int clearCellBg : 1;         // +0x48 bit 8 (0x100)
    unsigned int scrollDirty : 1;         // +0x48 bit 9 (0x200)
    int anchorIndex;                      // +0x4c
    int selectedIndex;                    // +0x50
    int hoverIndex;                       // +0x54
    int listMode;                         // +0x58
    UiPoint scrollPos;                    // +0x5c..+0x67
    UiPoint scrollMax;                    // +0x68..+0x73
    UiPoint cellSize;                     // +0x74..+0x7f

    void ScrollBy(int deltaX, int deltaY);
};

void UIListBox::ScrollBy(int deltaX, int deltaY) {
    if (canScrollHorizontal) {
        deltaX += deltaX / 4;
    } else {
        deltaX = 0;
    }

    if (canScrollVertical) {
        deltaY += deltaY / 4;
    } else {
        deltaY = 0;
    }

    scrollPos.x += deltaX;
    scrollPos.y += deltaY;

    if (autoScrollMode == 2) {
        if (scrollPos.y > scrollMax.y - cellSize.y - height) {
            autoScrollMode = 0;
        }
    }

    if (scrollPos.y > scrollMax.y - height) {
        scrollPos.y = scrollMax.y - height;
    }

    if (scrollPos.x > scrollMax.x - width) {
        scrollPos.x = scrollMax.x - width;
    }

    if (scrollPos.x < 0) {
        scrollPos.x = 0;
    }

    if (scrollPos.y < 0) {
        scrollPos.y = 0;
    }

    flags |= PANEL_FLAG_DIRTY_REDRAW;
    Draw(0);
}
