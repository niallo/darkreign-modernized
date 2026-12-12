// Clean-room recovery of GOG 2.1.0.46 DKREIGN.EXE RVA 0x1b0c40 (29 bytes).
// Queue symbol: provisional_sub_1b0c40 -> semantic name: TiWindow::DetachChildAndClearFlag.
// Invokes virtual slot +0x74 on this with control, then clears bit 0x2000 in control->flags (+0x24).

struct UiControl {
    unsigned char pad00[0x24];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_36_0[20];
#endif
    unsigned int flags; // +0x24
};

class TiWindow {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4C();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5C();
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void Slot6C();
    virtual void Slot70();
    virtual void RemoveChildControl(UiControl *control); // +0x74

    void DetachChildAndClearFlag(UiControl *control);
};

void TiWindow::DetachChildAndClearFlag(UiControl *control) {
    RemoveChildControl(control);
    control->flags &= ~0x2000u;
}
