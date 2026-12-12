// Clean-room reconstruction of RVA 0x1aff80 (size 49 B)
// Queue symbol: provisional_sub_1aff80
// Semantic symbol: TiWindow::UpdateControlTree (?UpdateControlTree@TiWindow@@UAEXPAUUiControl@@@Z)

struct UiControl {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Update();

    UiControl* nextSibling;
    UiControl* firstChild;
};

struct TiWindow {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void UpdateControlTree(UiControl* control);
};

void TiWindow::UpdateControlTree(UiControl* control) {
    while (control != 0) {
        control->Update();
        if (control->firstChild != 0) {
            UpdateControlTree(control->firstChild);
        }
        control = control->nextSibling;
    }
}
