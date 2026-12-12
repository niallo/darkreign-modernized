// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1a0a40, 0x1a0c38) (504 bytes primary body;
// full VC4.2 /GX section [0x1a0a40, 0x1a0c66) = 550 bytes including EH unwind funclets).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Queue symbol: ??0UIListBox@@QAE@PBDPAXABUUiBounds@@ABUUiPoint@@H11@Z.
//
// Identity and layout evidence:
// - Direct callers include TiBitmapListBox::TiBitmapListBox (0x1aec70, src/tiedit_1aec70.cpp)
//   and 17 additional UI initialization sites (0x4e1f2e..0x5af360).
// - Inherits Panel (PanelLink +0x00..+0x0f, PanelRect +0x10..+0x23, flags/state/strings/owner
//   +0x24..+0x47), matching src/ui_panel_19fb50.cpp and src/increment_panel_ctor.cpp.
// - Installs primary PanelLink vtable 0x5b33d8 (RVA 0x1b33d8) at +0x00 and secondary PanelRect
//   vtable 0x5b33d0 (RVA 0x1b33d0) at +0x10.
// - Constructs three UiPoint members (+0x5c scrollPos, +0x68 scrollMax, +0x74 cellSize) using
//   _editMemberTable (RVA 0x1b26a8) and two intrusive doubly-linked list members (+0x88
//   selectedItems with EH unwind dtor 0x163f70, +0x94 items with EH unwind dtor 0x163fd0).
// - Preserves retail's horizontal scrollbar guard (`if (horizontalScrollBar)` at 0x5a0bdd,
//   checking the member just zeroed at 0x5a0b91 rather than the `hScroll` parameter).

extern "C" {
extern const void *pointDispatch[];           // RVA 0x1b26a8 (UiPoint vtable, bound)
extern const void *g_uiListBoxRectVtable[];     // RVA 0x1b33d0 (unbound .rdata)
extern const void *g_uiListBoxVtable[];         // RVA 0x1b33d8 (unbound .rdata)
}

struct UiBounds {
    const char *vtable; // +0x00
    int x;              // +0x04
    int y;              // +0x08
    int width;          // +0x0c
    int height;         // +0x10
};

struct UiPoint {
    const void **vtable; // +0x00
    int x;               // +0x04
    int y;               // +0x08

    UiPoint() {
        vtable = pointDispatch;
    }
};

struct PanelLink {
    const void **vtable;     // +0x00
    PanelLink *nextSibling;  // +0x04
    PanelLink *firstChild;   // +0x08
    PanelLink *parent;       // +0x0c

    void attach(PanelLink *child); // RVA 0x1a0010 (bound: ?attach@PanelLink@@QAEXPAU1@@Z)
};

struct PanelRect {
    const void **vtable;     // +0x00 (+0x10 in Panel)
    int left;                // +0x04 (+0x14 in Panel)
    int top;                 // +0x08 (+0x18 in Panel)
    int width;               // +0x0c (+0x1c in Panel)
    int height;              // +0x10 (+0x20 in Panel)
};

enum PanelFlagBits {
    PANEL_FLAG_BIT2         = 0x004u,
    PANEL_FLAG_BIT4         = 0x010u,
    PANEL_FLAG_BIT5         = 0x020u,
    PANEL_FLAG_BIT8         = 0x100u,
    PANEL_FLAG_DIRTY_SCROLL = 0x200u
};

struct Panel : PanelLink, PanelRect {
    unsigned int flags;          // +0x24

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_40_0[4];
#endif
    unsigned int state;          // +0x28

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_44_1[4];
#endif
    char *nameText;              // +0x2c
    unsigned int nameCapacity;   // +0x30
    unsigned int nameLength;     // +0x34
    unsigned int labelFields[3]; // +0x38..+0x43
    Panel *owner;                // +0x44

    Panel(const char *name, void *callback); // RVA 0x19fa20 (bound: ??0Panel@@QAE@PBDPAX@Z)
    ~Panel();                                // RVA 0xe6100  (bound: ??1Panel@@QAE@XZ)
};

struct IncrementPanel : Panel {
    int *rangeStart; // +0x48
    int *rangeLimit; // +0x4c
    int savedValue;  // +0x50
    int *pageSpan;   // +0x54
};

struct UIListItem;

struct UIListSelectionList {
    UIListItem *head; // +0x00
    UIListItem *tail; // +0x04
    int count;        // +0x08

    UIListSelectionList() {
        count = 0;
        tail = 0;
        head = 0;
    }

    ~UIListSelectionList(); // RVA 0x163f70 (unbound, EH unwind target at 0x1a0c4f)
};

struct UIListItemList {
    UIListItem *head; // +0x00
    UIListItem *tail; // +0x04
    int count;        // +0x08

    UIListItemList() {
        count = 0;
        tail = 0;
        head = 0;
    }

    ~UIListItemList(); // RVA 0x163fd0 (unbound, EH unwind target at 0x1a0c41)
};

class UIListBox : public Panel {
public:
    unsigned int drawBorder : 1;       // +0x48 bit 0 (0x001)
    unsigned int autoSelect : 1;       // +0x48 bit 1 (0x002)
    unsigned int selectable : 1;       // +0x48 bit 2 (0x004)
    unsigned int multiSelect : 1;      // +0x48 bit 3 (0x008)
    unsigned int sortMode : 2;         // +0x48 bits 4..5 (0x030)
    unsigned int dragMode : 2;         // +0x48 bits 6..7 (0x0c0)
    unsigned int clearCellBg : 1;      // +0x48 bit 8 (0x100)
    unsigned int scrollDirty : 1;      // +0x48 bit 9 (0x200)
    int anchorIndex;                   // +0x4c
    int selectedIndex;                 // +0x50
    int hoverIndex;                    // +0x54
    int listMode;                      // +0x58
    UiPoint scrollPos;                 // +0x5c..+0x67
    UiPoint scrollMax;                 // +0x68..+0x73
    UiPoint cellSize;                  // +0x74..+0x7f
    IncrementPanel *verticalScrollBar;   // +0x80
    IncrementPanel *horizontalScrollBar; // +0x84
    UIListSelectionList selectedItems;   // +0x88..+0x93
    UIListItemList items;                // +0x94..+0x9f
    UIListItem *emptyItem;               // +0xa0

    UIListBox(
        const char *name,
        void *callback,
        const UiBounds &bounds,
        const UiPoint &itemCellSize,
        int mode,
        void *vScroll,
        void *hScroll);
};

UIListBox::UIListBox(
    const char *name,
    void *callback,
    const UiBounds &bounds,
    const UiPoint &itemCellSize,
    int mode,
    void *vScroll,
    void *hScroll)
    : Panel(name, callback),
      scrollPos(),
      scrollMax(),
      cellSize(),
      selectedItems(),
      items()
{
    PanelRect::vtable = g_uiListBoxRectVtable;
    PanelLink::vtable = g_uiListBoxVtable;

    left = bounds.x;
    top = bounds.y;
    width = bounds.width;
    height = bounds.height;

    emptyItem = 0;
    listMode = mode;
    scrollPos.x = 0;
    flags |= PANEL_FLAG_BIT8;
    scrollPos.y = 0;
    scrollMax.x = 0;
    scrollMax.y = 0;
    flags |= PANEL_FLAG_BIT5;

    cellSize.x = itemCellSize.x;
    cellSize.y = itemCellSize.y;

    drawBorder = 1;
    selectedIndex = -1;
    autoSelect = 1;
    hoverIndex = -1;
    anchorIndex = -1;
    dragMode = 0;
    sortMode = 0;
    multiSelect = 0;
    drawBorder = 1;
    autoSelect = 0;
    if (mode == 1) {
        autoSelect = 0;
    }

    flags |= PANEL_FLAG_DIRTY_SCROLL;
    clearCellBg = 0;
    verticalScrollBar = 0;
    flags &= ~PANEL_FLAG_BIT4;
    selectable = 0;
    flags &= ~PANEL_FLAG_BIT2;
    horizontalScrollBar = 0;
    scrollDirty = 0;

    if (vScroll) {
        IncrementPanel *vBar = static_cast<IncrementPanel *>(vScroll);
        attach(vBar);
        verticalScrollBar = vBar;
        vBar->owner = this;
        verticalScrollBar->rangeStart = &scrollPos.y;
        verticalScrollBar->rangeLimit = &scrollMax.y;
        verticalScrollBar->pageSpan = &height;
    }

    if (horizontalScrollBar) {
        IncrementPanel *hBar = static_cast<IncrementPanel *>(hScroll);
        attach(hBar);
        horizontalScrollBar = hBar;
        hBar->owner = this;
        horizontalScrollBar->rangeStart = &scrollPos.x;
        horizontalScrollBar->rangeLimit = &scrollMax.x;
        horizontalScrollBar->pageSpan = &width;
    }
}
