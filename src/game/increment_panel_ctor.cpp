// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1a26e0, 0x1a277e) (158 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Provisional queue symbol: ?CreateEntry@UIListBox@@QAEXXZ (reclassified to
// IncrementPanel::IncrementPanel() based on shared layout with IncrementPanel::Panel_AttachIncrement
// at 0x1a2be0, primary vtable 0x1b3458, secondary PanelRect vtable 0x1b3450, and base Panel
// constructor 0x19fb50 / destructor 0xe6100).

extern "C" {
extern const void *pointDispatch[];             // RVA 0x1b26a8 (UiPoint vtable, bound)
extern const void *g_incrementPanelVtable[];      // RVA 0x1b3458 (unbound)
extern const void *g_incrementPanelRectVtable[];  // RVA 0x1b3450 (unbound)
}

struct PanelPoint {
    const void **vtable;
    int x;
    int y;

    PanelPoint() {
        vtable = pointDispatch;
    }
};

struct PanelLink {
    const void **vtable;
    unsigned linkFields[3];
};

struct PanelRect {
    const void **vtable;
    int left;
    int top;
    int width;
    int height;
};

struct Panel : PanelLink, PanelRect {

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_36_0[8];
#endif
    unsigned flags;           // +0x24

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_40_1[4];
#endif
    unsigned state;           // +0x28

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_44_2[4];
#endif
    char *nameText;           // +0x2c (EditorString)
    unsigned nameCapacity;    // +0x30
    unsigned nameLength;      // +0x34
    unsigned panelReserved[3];// +0x38..+0x43
    Panel *owner;             // +0x44

    Panel();                  // RVA 0x19fb50 (unbound)
    ~Panel();                 // RVA 0xe6100 (unbound, EH unwind target at 0x1a278b)
};

struct IncrementPanel : Panel {
    int *rangeStart;          // +0x48
    int *rangeLimit;          // +0x4c
    int savedValue;           // +0x50
    int *pageSpan;            // +0x54
    int thumbStart;           // +0x58
    int thumbEnd;             // +0x5c
    int trackPosition;        // +0x60
    unsigned char dragging;   // +0x64
    PanelPoint dragOrigin;    // +0x68..+0x73
    int stepDelta;            // +0x74
    Panel *increment;         // +0x78
    Panel *decrement;         // +0x7c
    int orientation;          // +0x80

    IncrementPanel();
};

IncrementPanel::IncrementPanel()
    : Panel()
{
    PanelLink::vtable = g_incrementPanelVtable;
    increment = 0;
    decrement = 0;
    rangeStart = 0;
    rangeLimit = 0;
    pageSpan = 0;
    thumbStart = 0;
    thumbEnd = 0;
    trackPosition = 0;
    stepDelta = 0;
    PanelRect::vtable = g_incrementPanelRectVtable;
    orientation = 1;
    dragging = 0;
    flags &= ~0x10000u;
    flags |= 0x20u;
    flags |= 0x100u;
    flags |= 0x2u;
}
