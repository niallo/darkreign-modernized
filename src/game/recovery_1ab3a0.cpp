// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA 0x1ab3a0 (90 bytes).
// Queue symbol: provisional_sub_1ab3a0.
// Toggle control message handler: on message 0x12, toggles *valuePtr between
// onValue and offValue, invokes virtual Redraw(0) at vtable +0x20, and calls
// optional __fastcall notifyCallback(this, 0xc, param).

struct UiToggleControl;

typedef void (__fastcall *UiToggleNotifyFn)(UiToggleControl* control, int eventId, void* param);

struct UiToggleControl {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Redraw(int flags);

    unsigned char pad04[0x24];
    UiToggleNotifyFn notifyCallback; // +0x28
    unsigned char pad2c[0x10c];
    int* valuePtr;                   // +0x138
    int offValue;                    // +0x13c
    int onValue;                     // +0x140

    void HandleMessage(int message, void* param);
};

void UiToggleControl::HandleMessage(int message, void* param) {
    if (message == 0x12) {
        if (*valuePtr == onValue) {
            *valuePtr = offValue;
            Redraw(0);
        } else {
            *valuePtr = onValue;
            Redraw(0);
        }
        if (notifyCallback != 0) {
            notifyCallback(this, 0xc, param);
        }
    }
}
