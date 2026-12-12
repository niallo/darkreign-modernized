#include "retail_strings.h"

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x1a2be0, formerly provisional_sub_1a2be0.
// Local layout views follow src/editor_big_map.cpp. Promotion to shared headers
// belongs to the parent; this lane may only change its handoff directory.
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
extern char g_panelIncrementNameFormat[]; // RVA 0x2127c0: "%sInc".
// RVA 0x1a0620 is variadic cdecl; the older four-argument declaration in
// map_editor_init.cpp is a call-site view, not the complete formatting ABI.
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
    unsigned unknown7c;
    int orientation;
    void Panel_AttachIncrement(Panel *child);
};

void IncrementPanel::Panel_AttachIncrement(Panel *child) {
    if (child) {
        if (!child->left && !child->top && !child->width && !child->height) {
            switch (orientation) {
            case 0:
                child->left = left - height + width;
                child->top = top;
                child->width = height;
                child->height = height;
                width -= height;
                break;
            case 1:
                child->top = top - width + height;
                child->left = left;
                child->width = width;
                child->height = width;
                height -= width;
                break;
            }
        }
        attach(child);
        EditorString nameBuffer;
        increment = child;
        MapEditor_ConfigureBuffer(&nameBuffer, 100,
            DR_STR(g_panelIncrementNameFormat, "%sInc"), name.text);
        increment->name = nameBuffer.text;
        increment->owner = this;
        increment->flags &= ~0x10000u;
        increment->flags |= 2;
        increment->flags |= 0x10;
    }
}
