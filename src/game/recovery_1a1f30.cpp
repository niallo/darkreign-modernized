// GOG 2.1.0.46 DKREIGN.EXE RVA [0x1a1f30, 0x1a1f4e) (30 bytes).
// Former queue name: provisional_sub_1a1f30.
// Semantic name: UiInteractiveWidget::HandleEvent (descriptive; original spelling unknown).
// On eventCode == 12, sets flag bit 0x200 at offset +0x24 and invokes vtable+0x5c.

struct UiInteractiveWidget {
    unsigned char pad04[0x20];
    unsigned int flags; // +0x24

    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1c();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2c();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3c();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4c();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void OnActivate(); // +0x5c

    void HandleEvent(void *sender, int eventCode, void *payload);
};

void UiInteractiveWidget::HandleEvent(void *sender, int eventCode, void *payload) {
    (void)sender;
    (void)payload;
    if (eventCode == 12) {
        flags |= 0x200;
        OnActivate();
    }
}
