// GOG 2.1.0.46 DKREIGN.EXE RVA [0x1aebd0, 0x1aebf9) (41 bytes).
// Former queue name: provisional_sub_1aebd0.
// Semantic name: EditRefreshControl::HandleEvent (descriptive; original spelling unknown).
// On eventCode == 14, triggers virtual Paint(0) (vtable+0x20); otherwise delegates
// to EditBase::HandleEvent (RVA 0x1a39c0).

struct EditBase {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1c();
    virtual void Paint(int flags); // +0x20

    void HandleEvent(void *sender, int eventCode, void *payload); // RVA 0x1a39c0 (?HandleEvent@EditBase@@QAEXPAXH0@Z)
};

struct EditRefreshControl : public EditBase {
    void HandleEvent(void *sender, int eventCode, void *payload);
};

void EditRefreshControl::HandleEvent(void *sender, int eventCode, void *payload) {
    if (eventCode != 14) {
        EditBase::HandleEvent(sender, eventCode, payload);
        return;
    }
    Paint(0);
}
