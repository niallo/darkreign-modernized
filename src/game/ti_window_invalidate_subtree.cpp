// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x1b0c60, 0x1b0d36) (214 bytes)
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Queue provenance: provisional_sub_1b0c60
// Semantic name: TiWindow::InvalidateSubtree (?InvalidateSubtree@TiWindow@@QAEXPAUUiControl@@@Z)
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

    int IsDescendantOf(UiControl *ancestor) {
        UiControl *cursor = parent;
        while (cursor != 0) {
            if (cursor == ancestor) {
                return 1;
            }
            cursor = cursor->parent;
        }
        return 0;
    }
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
    unsigned char header00[0x04];   // +0x00..+0x03
    UiControl *rootControl;         // +0x04
    unsigned char reserved08[0x78]; // +0x08..+0x7f
    UiControl **hoverPathPtr;       // +0x80
    UiControl *hoverTopControl;     // +0x84
    UiControl *hoverControl;        // +0x88
    unsigned char reserved8c[0x04]; // +0x8c..+0x8f
    UiControl **focusPathPtr;       // +0x90
    UiControl *focusControl;        // +0x94
    UiControl *focusTopControl;     // +0x98
    unsigned char reserved9c[0x18]; // +0x9c..+0xb3
    UiEvent lastEvent;              // +0xb4..+0xdb
    unsigned char reserveddc[0x64]; // +0xdc..+0x13f
    unsigned int isActive : 1;      // +0x140 bit 0
    unsigned int isModalLocked : 1; // +0x140 bit 1
    unsigned int isDragging : 1;    // +0x140 bit 2
    unsigned int repeatEnabled : 1; // +0x140 bit 3
    unsigned int isDirty : 1;       // +0x140 bit 4
    unsigned int needsRefresh : 1;  // +0x140 bit 5

    void InvalidateSubtree(UiControl *control);
};

void TiWindow::InvalidateSubtree(UiControl *control) {
    if (control == 0) {
        control = rootControl;
    }

    if (hoverControl != 0 && hoverControl->IsDescendantOf(control)) {
        hoverTopControl->HandleEvent(hoverPathPtr, 0x02, &lastEvent);
        hoverControl = 0;
        hoverTopControl = 0;
        hoverPathPtr = 0;
    }

    if (focusControl != 0 && focusControl->IsDescendantOf(control)) {
        focusTopControl->HandleEvent(focusPathPtr, 0x10, &lastEvent);
        focusControl = 0;
        focusPathPtr = 0;
        focusTopControl = 0;
    }

    needsRefresh = 1;
}
