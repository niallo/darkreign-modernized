#include "retail_strings.h"

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x1a2d50 ([0x1a2d50, 0x1a2eac), 348 bytes;
// trailing VC4.2 EH funclets at [0x1a2eac, 0x1a2ec6)).
// Sibling of IncrementPanel::Panel_AttachIncrement (RVA 0x1a2be0,
// src/increment_panel_attach.cpp); attaches the decrement button child panel
// to the leading edge of an IncrementPanel and formats its name with "%sDec".
struct PanelLink {
    unsigned unknown[4];
    void attach(PanelLink *);
};
struct PanelRect {
    const void **methods;
    int left, top, width, height;
};
struct EditorString {
    char *text;
    unsigned capacity, length;
    EditorString() { text = 0; length = 0; capacity = 0; }
    ~EditorString(); // Existing binding: RVA 0x1a0820.
    EditorString operator=(const char *); // RVA 0x1a04f0, hidden result pointer.
};
extern "C" {
extern char g_panelDecrementNameFormat[]; // RVA 0x2127c8: "%sDec" (unbound).
void __cdecl MapEditor_ConfigureBuffer(EditorString *, int, const char *, ...);
}
struct IncrementPanel;
struct Panel : PanelLink, PanelRect {
    unsigned flags;
    unsigned unknown28;
    EditorString name;
    unsigned unknown38[3];
    IncrementPanel *owner;
};
struct IncrementPanel : Panel {
    unsigned unknown48[12];
    Panel *increment;
    Panel *decrement;
    int orientation;
    void Panel_AttachIncrement(Panel *child);
    void Panel_AttachDecrement(Panel *child);
};

void IncrementPanel::Panel_AttachDecrement(Panel *child) {
    if (child) {
        if (!child->left && !child->top && !child->width && !child->height) {
            switch (orientation) {
            case 0:
                child->left = left;
                child->top = top;
                child->width = height;
                child->height = height;
                left += height;
                width -= height;
                break;
            case 1:
                child->left = left;
                child->top = top;
                child->width = width;
                child->height = width;
                top += width;
                height -= width;
                break;
            }
        }
        attach(child);
        EditorString nameBuffer;
        decrement = child;
        MapEditor_ConfigureBuffer(&nameBuffer, 100,
            DR_STR(g_panelDecrementNameFormat, "%sDec"), name.text);
        decrement->name = nameBuffer.text;
        decrement->owner = this;
        decrement->flags &= ~0x10000u;
        decrement->flags |= 2;
        decrement->flags |= 0x10;
    }
}
