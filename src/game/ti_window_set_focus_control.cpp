// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x1b02f0, 0x1b03ed) (253 bytes)
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Queue provenance: provisional_sub_1b02f0
// Semantic name: TiWindow::SetFocusControl (?SetFocusControl@TiWindow@@QAEXPAUUiControl@@H@Z)
// Compiler profile: vc42-squad

struct UiControl {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void HandleEvent(UiControl **pathPtr, int eventCode, void *eventData) {}

    UiControl *nextSibling;     // +0x04
    UiControl *firstChild;      // +0x08
    UiControl *parent;          // +0x0c
};

struct UiEvent {
    const void **vtable;        // +0x00
    int x;                      // +0x04
    int y;                      // +0x08
    int eventFlags;             // +0x0c
    int eventData1;             // +0x10
    int eventData2;             // +0x14
    int reserved18;             // +0x18
    int originVtable;           // +0x1c
    int originX;                // +0x20
    int originY;                // +0x24
};

struct TiWindow {
    unsigned char header[0x40];     // +0x00..+0x3f
    UiControl *focusPath[10];       // +0x40..+0x67
    int focusPathCount;             // +0x68
    unsigned char reserved6c[0x24]; // +0x6c..+0x8f
    UiControl **focusPathPtr;       // +0x90
    UiControl *focusControl;        // +0x94
    UiControl *focusTopControl;     // +0x98
    unsigned char reserved9c[0x18]; // +0x9c..+0xb3
    UiEvent lastEvent;              // +0xb4..+0xdb

    void SetFocusControl(UiControl *control, int enable);
};

void TiWindow::SetFocusControl(UiControl *control, int enable) {
    if (enable) {
        if (focusControl != 0) {
            focusTopControl->HandleEvent(focusPathPtr, 0x10, &lastEvent);
        }
        focusControl = control;
        if (control != 0) {
            focusPathCount = 0;
            focusPath[focusPathCount++] = 0;
            while (control != 0) {
                focusPath[focusPathCount++] = control;
                control = control->parent;
            }
            focusTopControl = focusPath[focusPathCount - 1];
            focusPathPtr = &focusPath[focusPathCount - 2];
            focusTopControl->HandleEvent(focusPathPtr, 0x0f, &lastEvent);
        } else {
            focusTopControl = 0;
            focusPathPtr = 0;
        }
    } else if (focusControl != 0) {
        if (focusControl == control) {
            focusTopControl->HandleEvent(focusPathPtr, 0x10, &lastEvent);
            focusTopControl = 0;
            focusPathPtr = 0;
            focusControl = 0;
        }
    }
}
