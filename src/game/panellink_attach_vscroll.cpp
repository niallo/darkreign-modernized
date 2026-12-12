#include "retail_strings.h"

// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1a1f50, 0x1a207a) (298 bytes;
// trailing VC4.2 /GX EH funclets and handler thunk at [0x1a207a, 0x1a2094), 26 bytes).
// Queue placeholder: provisional_sub_1a1f50 (?AttachVScroll@PanelLink@@QAEXPAX@Z).
//
// Identity and layout evidence:
// - Belongs to UIListBox (matching src/ui_listbox_ctor.cpp, RVA 0x1a0a40):
//   inherits Panel (PanelLink +0x00..+0x0f, PanelRect +0x10..+0x23, flags/state/name/owner
//   +0x24..+0x47), bitfield flags at +0x48 (bit 9 / 0x200 selects padded border placement),
//   UiPoint scrollPos (+0x5c, .y at +0x64), scrollMax (+0x68, .y at +0x70),
//   cellSize (+0x74, .y at +0x7c), and IncrementPanel *verticalScrollBar (+0x80).
// - Formats the scrollbar name via MapEditor_ConfigureBuffer (0x1a0620) with "%sVS"
//   (RVA 0x2127b8), assigns scrollBar->name via EditorString::operator=(const char *) (0x1a04f0),
//   auto-positions the scrollbar when its rect is zeroed, wires its owner and scroll-range
//   pointers, attaches it via PanelLink::attach (0x1a0010), and records verticalScrollBar.

struct PanelLink {
    const void **vtable;     // +0x00
    PanelLink *nextSibling;  // +0x04
    PanelLink *firstChild;   // +0x08
    PanelLink *parent;       // +0x0c

    void attach(PanelLink *child); // RVA 0x1a0010 (bound: ?attach@PanelLink@@QAEXPAU1@@Z)
};

struct PanelRect {
    const void **vtable; // +0x00 (+0x10 in Panel)
    int left;            // +0x04 (+0x14 in Panel)
    int top;             // +0x08 (+0x18 in Panel)
    int width;           // +0x0c (+0x1c in Panel)
    int height;          // +0x10 (+0x20 in Panel)

    void SetBounds(int x, int y, int w, int h) {
        left = x;
        top = y;
        width = w;
        height = h;
    }
};

struct UiPoint {
    const void **vtable; // +0x00
    int x;               // +0x04
    int y;               // +0x08
};

struct EditorString {
    char *text;
    unsigned int capacity;
    unsigned int length;

    EditorString() {
        text = 0;
        length = 0;
        capacity = 0;
    }

    ~EditorString(); // RVA 0x1a0820 (bound: ??1EditorString@@QAE@XZ)
    EditorString operator=(const char *source); // RVA 0x1a04f0 (bound: ??4EditorString@@QAE?AU0@PBD@Z)
};

extern "C" {
extern char g_panelVScrollNameFormat[]; // RVA 0x2127b8: "%sVS" (unbound .data)
void __cdecl MapEditor_ConfigureBuffer(EditorString *target, int maxLen, const char *format, ...);
}

struct Panel : PanelLink, PanelRect {
    unsigned int flags;          // +0x24
    unsigned int state;          // +0x28
    EditorString name;           // +0x2c..+0x37
    unsigned int labelFields[3]; // +0x38..+0x43
    Panel *owner;                // +0x44
};

struct IncrementPanel : Panel {
    int *rangeStart; // +0x48
    int *rangeLimit; // +0x4c
    int *stepSize;   // +0x50
    int *pageSpan;   // +0x54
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
    unsigned int scrollBorderPad : 1;  // +0x48 bit 9 (0x200)
    int anchorIndex;                   // +0x4c
    int selectedIndex;                 // +0x50
    int hoverIndex;                    // +0x54
    int listMode;                      // +0x58
    UiPoint scrollPos;                 // +0x5c..+0x67
    UiPoint scrollMax;                 // +0x68..+0x73
    UiPoint cellSize;                  // +0x74..+0x7f
    IncrementPanel *verticalScrollBar; // +0x80

    void AttachVScroll(IncrementPanel *scrollBar);
};

void UIListBox::AttachVScroll(IncrementPanel *scrollBar) {
    EditorString nameBuffer;

    MapEditor_ConfigureBuffer(
        &nameBuffer,
        100,
        DR_STR(g_panelVScrollNameFormat, "%sVS"),
        name.text);
    scrollBar->name = nameBuffer.text;

    if (!scrollBar->left && !scrollBar->top && !scrollBar->height && !scrollBar->width) {
        if (scrollBorderPad) {
            scrollBar->SetBounds(left + width + 6, top - 6, 12, height + 12);
        } else {
            scrollBar->SetBounds(left + width, top, 12, height - 1);
        }
    }

    scrollBar->owner = this;
    scrollBar->rangeStart = &scrollPos.y;
    scrollBar->rangeLimit = &scrollMax.y;
    scrollBar->pageSpan = &height;
    scrollBar->stepSize = &cellSize.y;
    attach(scrollBar);
    verticalScrollBar = scrollBar;
}
