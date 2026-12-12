// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1a25c0, 0x1a26c1) (257 bytes primary body;
// full VC4.2 /GX compiler section [0x1a25c0, 0x1a26d3) = 275 bytes including 18-byte EH
// handler and unwind thunk, plus 40-byte .xdata$x FuncInfo at 0x1bfd48).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Semantic identity: IncrementPanel::IncrementPanel(
//   const char *, void *, const UiBounds &, int, int *, int *, int *, int, void *, void *)
// (base constructor for TiScrollBar at 0x1ae270; shares layout with
// IncrementPanel::IncrementPanel() at 0x1a26e0 and IncrementPanel::Panel_AttachIncrement
// at 0x1a2be0).

extern "C" {
extern const void *pointDispatch[];             // RVA 0x1b26a8 (UiPoint vtable, bound)
extern const void *g_incrementPanelVtable[];      // RVA 0x1b3458 (bound)
extern const void *g_incrementPanelRectVtable[];  // RVA 0x1b3450 (bound)
}

struct UiBounds {
    const void **vtable;  // +0x00
    int left;             // +0x04
    int top;              // +0x08
    int width;            // +0x0c
    int height;           // +0x10
};

struct PanelPoint {
    const void **vtable;  // +0x00
    int x;                // +0x04
    int y;                // +0x08

    PanelPoint() {
        vtable = pointDispatch;
    }
};

struct PanelLink {
    const void **vtable;      // +0x00
    unsigned linkFields[3];   // +0x04..+0x0f

    void attach(PanelLink *); // RVA 0x1a0010 (bound)
};

struct PanelRect {
    const void **vtable;  // +0x00
    int left;             // +0x04
    int top;              // +0x08
    int width;            // +0x0c
    int height;           // +0x10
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

    Panel(const char *name, void *callback); // RVA 0x19fa20 (claimed in src/panel_ctor.cpp)
    ~Panel();                                // RVA 0xe6100 (bound, EH unwind target at 0x1a26ce)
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

    IncrementPanel(
        const char *name,
        void *callback,
        const UiBounds &bounds,
        int orientation,
        int *rangeStart,
        int *rangeLimit,
        int *pageSpan,
        int savedValue,
        void *incrementButton,
        void *decrementButton);
};

IncrementPanel::IncrementPanel(
    const char *name,
    void *callback,
    const UiBounds &bounds,
    int orientation,
    int *rangeStart,
    int *rangeLimit,
    int *pageSpan,
    int savedValue,
    void *incrementButton,
    void *decrementButton)
    : Panel(name, callback)
{
    PanelLink::vtable = g_incrementPanelVtable;
    PanelRect::vtable = g_incrementPanelRectVtable;
    increment = 0;
    decrement = 0;
    if (incrementButton) {
        attach(static_cast<PanelLink *>(incrementButton));
        increment = static_cast<Panel *>(incrementButton);
        increment->owner = this;
    }
    if (decrementButton) {
        attach(static_cast<PanelLink *>(decrementButton));
        decrement = static_cast<Panel *>(decrementButton);
        decrement->owner = this;
    }
    left = bounds.left;
    top = bounds.top;
    width = bounds.width;
    height = bounds.height;
    this->rangeStart = rangeStart;
    this->rangeLimit = rangeLimit;
    this->pageSpan = pageSpan;
    this->savedValue = savedValue;
    this->orientation = orientation;
    dragging = 0;
    flags &= ~0x10000u;
    flags |= 0x20u;
    flags |= 0x100u;
    flags |= 0x2u;
}
