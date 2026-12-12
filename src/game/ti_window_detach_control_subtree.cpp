// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x1b0d40, 0x1b0df6) (182 bytes)
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Queue provenance: provisional_sub_1b0d40
// Semantic name: TiWindow::DetachControlSubtree (?DetachControlSubtree@TiWindow@@UAEXPAUUiControl@@@Z)
// Compiler profile: vc42-squad

struct UiControl {
    virtual void Slot00();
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
public: virtual void _dr_no_vtable_key();
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void DetachControlSubtree(UiControl *control);

    unsigned char reserved04[0x7c]; // +0x04..+0x7f


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_128_0[8];
#endif
    UiControl **hoverPathPtr;       // +0x80
    UiControl *hoverTopControl;     // +0x84
    UiControl *hoverControl;        // +0x88
    unsigned char reserved8c[0x04]; // +0x8c..+0x8f
    UiControl **focusPathPtr;       // +0x90
    UiControl *focusControl;        // +0x94
    UiControl *focusTopControl;     // +0x98
    unsigned char reserved9c[0x18]; // +0x9c..+0xb3
    UiEvent lastEvent;              // +0xb4..+0xdb
};

void TiWindow::DetachControlSubtree(UiControl *control) {
    if (hoverControl == control) {
        hoverTopControl->HandleEvent(hoverPathPtr, 0x02, &lastEvent);
        hoverControl = 0;
        hoverTopControl = 0;
        hoverPathPtr = 0;
    }

    if (focusControl == control) {
        focusTopControl->HandleEvent(focusPathPtr, 0x10, &lastEvent);
        focusControl = 0;
        focusPathPtr = 0;
        focusTopControl = 0;
    }

    if (control->firstChild != 0) {
        DetachControlSubtree(control->firstChild);
    }

    if (control->nextSibling != 0) {
        DetachControlSubtree(control->nextSibling);
    }
}
