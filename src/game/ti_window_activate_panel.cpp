// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x1b04d0, 0x1b059d) (205 bytes)
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Queue provenance: provisional_sub_1b04d0
// Semantic name: TiWindow::ActivatePanel (?ActivatePanel@TiWindow@@UAEXPAUUiControl@@@Z)
// Compiler profile: vc42-squad

struct UiControl {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void HandleEvent(UiControl **pathPtr, int eventCode, void *eventData) {}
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
    virtual void VSlot00() {}
    virtual void VSlot04() {}
    virtual void VSlot08() {}
    virtual void VSlot0C() {}
    virtual void VSlot10() {}
    virtual void VSlot14() {}
    virtual void SetPanelVisible(UiControl *panel, int visible) {}      // +0x18
    virtual void RemovePanel(UiControl *panel) {}                       // +0x1c
    virtual void VSlot20() {}
    virtual void VSlot24() {}
    virtual void VSlot28() {}
    virtual void VSlot2C() {}
    virtual void VSlot30() {}
    virtual void VSlot34() {}
    virtual void VSlot38() {}
    virtual void VSlot3C() {}
    virtual void VSlot40() {}
    virtual void VSlot44() {}
    virtual void VSlot48() {}
    virtual void RefreshCursor() {}                                     // +0x4c
    virtual void VSlot50() {}
    virtual void VSlot54() {}
    virtual void RefreshLayout() {}                                     // +0x58
    virtual void VSlot5C() {}
    virtual void VSlot60() {}
    virtual void NotifyPanelState(UiControl *panel, int active) {}      // +0x64
    virtual void VSlot68() {}
    virtual void VSlot6C() {}
    virtual void VSlot70() {}
    virtual void VSlot74() {}
    virtual void VSlot78() {}
    virtual void VSlot7C() {}
    virtual void VSlot80() {}
    virtual void RedrawPanel(UiControl *panel) {}                       // +0x84

    unsigned char reserved04[0x7c];     // +0x04..+0x7f


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_128_0[8];
#endif
    UiControl **hoverPathPtr;           // +0x80
    UiControl *hoverTopControl;         // +0x84
    UiControl *hoverControl;            // +0x88
    UiControl *activePanel;             // +0x8c
    UiControl **focusPathPtr;           // +0x90
    UiControl *focusControl;            // +0x94
    UiControl *focusTopControl;         // +0x98
    unsigned char reserved9c[0x18];     // +0x9c..+0xb3
    UiEvent lastEvent;                  // +0xb4..+0xdb
    unsigned char reservedDc[0x64];     // +0xdc..+0x13f

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_320_1[4];
#endif
    unsigned int isActive : 1;          // +0x140 bit 0
    unsigned int isModalLocked : 1;     // +0x140 bit 1
    unsigned int isDragging : 1;        // +0x140 bit 2
    unsigned int repeatEnabled : 1;     // +0x140 bit 3
    unsigned int isDirty : 1;           // +0x140 bit 4

    virtual void ActivatePanel(UiControl *panel);
};

void TiWindow::ActivatePanel(UiControl *panel) {
    if (hoverControl != 0) {
        hoverTopControl->HandleEvent(hoverPathPtr, 0x02, &lastEvent);
        hoverControl = 0;
        hoverTopControl = 0;
        hoverPathPtr = 0;
    }

    if (focusControl != 0) {
        focusTopControl->HandleEvent(focusPathPtr, 0x10, &lastEvent);
        focusControl = 0;
        focusPathPtr = 0;
        focusTopControl = 0;
    }

    NotifyPanelState(panel, 1);
    RemovePanel(panel);
    if (isDirty) {
        RedrawPanel(panel);
    }
    SetPanelVisible(panel, 0);
    RefreshCursor();
    RefreshLayout();
}
