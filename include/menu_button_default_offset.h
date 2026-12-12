#ifndef DR_MENU_BUTTON_DEFAULT_OFFSET_H
#define DR_MENU_BUTTON_DEFAULT_OFFSET_H

// GOG 2.1.0.46 DKREIGN.EXE: default text-offset point storage at RVA
// 0x3177a0, initialized by [0x1a8f80, 0x1a8f97). The constructor at
// RVA 0x1a9790 copies x/y to its point member at +0x12c (+4/+8).
// Semantic layout name; original class name and complete dispatch table
// are not established. See docs/drive/sharedui-review-de75e5ce.json.
struct MenuButtonDefaultOffset {
    void *vtable; // +0x00: existing _editMemberTable, RVA 0x1b26a8
    int x;        // +0x04
    int y;        // +0x08
};

// Existing linker identities name the individual storage slots. Do not
// introduce an overlapping aggregate binding for this layout.
extern "C" {
extern void *g_menuButtonDefaultOffsetVtable; // RVA 0x3177a0
extern int g_menuButtonDefaultOffsetX;       // RVA 0x3177a4
extern int g_menuButtonDefaultOffsetY;       // RVA 0x3177a8
}

#endif
