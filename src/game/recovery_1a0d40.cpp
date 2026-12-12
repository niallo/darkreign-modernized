// GOG 2.1.0.46 DKREIGN.EXE RVA [0x1a0d40, 0x1a0d57) (23 bytes).
// Former queue name: provisional_sub_1a0d40.
// Semantic name: UIWidget::RedrawIfVisible (descriptive; original spelling unknown).
// Calls virtual Paint(0) (vtable+0x20) when IsHidden() (RVA 0x19ffe0) returns 0.

struct UIWidget {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1c();
    virtual void Paint(int flags); // +0x20

    int IsHidden(); // RVA 0x19ffe0 (?IsHidden@UIWidget@@QAEHXZ)
    void RedrawIfVisible();
};

void UIWidget::RedrawIfVisible() {
    if (!IsHidden()) {
        Paint(0);
    }
}
