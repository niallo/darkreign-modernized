// GOG 2.1.0.46 DKREIGN.EXE RVA [0x19ff90, 0x19ffb0) (32 bytes).
// Former queue name: provisional_sub_19ff90.
// Semantic name: UiWidgetLink::DispatchOwnerEvent (descriptive; original spelling unknown).
// Forwards an event to the owner widget referenced by the embedded link slot,
// passing the base object pointer (slot - 4) and the event argument via vtable+0x30.

struct UiWidgetTarget {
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
    virtual void OnChildEvent(void *childObject, int eventArg); // +0x30
};

struct UiWidgetLink {
    static void __stdcall DispatchOwnerEvent(UiWidgetTarget **ownerSlot, int eventArg);
};

void __stdcall UiWidgetLink::DispatchOwnerEvent(UiWidgetTarget **ownerSlot, int eventArg) {
    UiWidgetTarget *owner = *ownerSlot;
    if (owner != 0) {
        owner->OnChildEvent(reinterpret_cast<char *>(ownerSlot) - 4, eventArg);
    }
}
