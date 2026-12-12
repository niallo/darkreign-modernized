// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x1b0210, 0x1b0259) (73 bytes)
// Provisional queue symbol: provisional_sub_1b0210
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Caller evidence:
// - 0x1abcaf calls 0x1b0210(startControl, surface) with `this` (UiManager*) in ECX
//   (`__thiscall`, callee cleanup `ret 0x8`).
// - Matches UiManager / UiControl layout from src/ui_1b0150.cpp (`rootControl` at
//   `[this+0x04]`, `nextSibling` at `[control+0x04]`), invoking vtable slot 8 (`+0x20`).

struct UiControl {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Draw(void *surface); // +0x20

    UiControl *nextSibling;           // +0x04
};

struct UiManager {
    void *vtable;                     // +0x00
    UiControl *rootControl;           // +0x04

    void DrawControls(UiControl *control, void *surface);
};

void UiManager::DrawControls(UiControl *control, void *surface) {
    if (control == 0) {
        control = rootControl;
    }

    if (surface != 0) {
        while (control != 0) {
            control->Draw(surface);
            control = control->nextSibling;
        }
    } else {
        while (control != 0) {
            control->Draw(0);
            control = control->nextSibling;
        }
    }
}
