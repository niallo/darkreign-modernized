// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x1b0150, 0x1b01e7) (151 bytes)
// Provisional queue symbol: provisional_sub_1b0150
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Caller evidence:
// - 0x1b01f0 (1-arg wrapper) loads `this->rootControl` from `[ecx+0x04]` and
//   calls 0x1b0150(point, rootControl) with `this` in ECX (`__thiscall`,
//   callee cleanup `ret 0x8`).
// - 0x1b07b5 passes `&this->mousePos` (`[esi+0xb4]`) and `this->rootControl`
//   (`[esi+0x04]`), storing the returned control pointer in `[esi+0x8c]`.
// - Self-recursive calls at 0x1b0167 (`control->nextSibling`) and 0x1b0196
//   (`control->firstChild`).

enum UiControlFlag {
    UI_CONTROL_FLAG_VISIBLE     = 0x00002000u,
    UI_CONTROL_FLAG_INTERACTIVE = 0x00004000u,
    UI_CONTROL_FLAG_MODAL       = 0x00040000u
};

struct UiPoint {
    void *vtable;               // +0x00
    int x;                      // +0x04
    int y;                      // +0x08
};

struct UiControl {
    void *vtable;               // +0x00
    UiControl *nextSibling;     // +0x04
    UiControl *firstChild;      // +0x08
    UiControl *parent;          // +0x0c
    void *boundsVtable;         // +0x10
    int x;                      // +0x14
    int y;                      // +0x18
    int width;                  // +0x1c
    int height;                 // +0x20
    unsigned int controlFlags;  // +0x24
};

struct UiManager {
    void *vtable;               // +0x00
    UiControl *rootControl;     // +0x04

    UiControl *FindControlAtPoint(UiPoint *point, UiControl *control);
};

UiControl *UiManager::FindControlAtPoint(UiPoint *point, UiControl *control) {
    if (control->nextSibling != 0) {
        UiControl *hit = FindControlAtPoint(point, control->nextSibling);
        if (hit != 0) {
            return hit;
        }
    }

    if (!(control->controlFlags & UI_CONTROL_FLAG_VISIBLE)) {
        return 0;
    }

    if (control->firstChild != 0) {
        UiControl *hit = FindControlAtPoint(point, control->firstChild);
        if (hit != 0) {
            return hit;
        }
    }

    if (control->controlFlags & UI_CONTROL_FLAG_INTERACTIVE) {
        if ((point->x >= control->x && point->x < control->x + control->width &&
             point->y >= control->y && point->y < control->y + control->height) ||
            (control->controlFlags & UI_CONTROL_FLAG_MODAL)) {
            return control;
        }
    }

    return 0;
}
