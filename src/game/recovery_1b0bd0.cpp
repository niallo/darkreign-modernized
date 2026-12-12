// Clean-room reconstruction of RVA 0x1b0bd0 (size 50 B)
// Queue symbol: provisional_sub_1b0bd0
// Semantic symbol: TiWindow::DisableControl (?DisableControl@TiWindow@@QAEXPAUUiControl@@@Z)

struct UIWidget {
    int IsHidden();
};

struct UiControl {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Redraw(int flag);

    unsigned char padding[0x20];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_36_0[16];
#endif
    unsigned int flags;

    void MarkDirtyRecursive();
};

struct TiWindow {
    void DisableControl(UiControl* control);
};

void TiWindow::DisableControl(UiControl* control) {
    control->flags |= 0x2000;
    control->MarkDirtyRecursive();
    if (!((UIWidget*)control)->IsHidden()) {
        control->Redraw(0);
    }
}
