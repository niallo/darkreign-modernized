// Retail RVA: 0x1b0e80 (49 bytes, [0x1b0e80, 0x1b0eb1))
// Provisional queue symbol: provisional_sub_1b0e80
// Semantic role: Marks all child UiControls dirty recursively and invokes vtable slot 6 (0x18).

class UiControl {
public:
    void* vtable;
    UiControl* nextSibling;

    void MarkDirtyRecursive(void);
};

class UiWindow {
public:
    virtual void Slot0(void) = 0;
    virtual void Slot1(void) = 0;
    virtual void Slot2(void) = 0;
    virtual void Slot3(void) = 0;
    virtual void Slot4(void) = 0;
    virtual void Slot5(void) = 0;
    virtual void Redraw(int flags, int param) = 0;

    UiControl* firstChild;

    void InvalidateChildrenAndRedraw(int param);
};

void UiWindow::InvalidateChildrenAndRedraw(int param) {
    for (UiControl* child = this->firstChild; child != 0; child = child->nextSibling) {
        child->MarkDirtyRecursive();
    }
    this->Redraw(0, param);
}
