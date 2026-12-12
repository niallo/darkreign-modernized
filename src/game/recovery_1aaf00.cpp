// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA 0x1aaf00 (91 bytes).
// Queue symbol: provisional_sub_1aaf00.
// Calls vtable slot 2 (offset +0x8) on six embedded 0x30-byte sub-controls.

struct UiSubControl {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
    unsigned char payload[0x2c];
};

struct UiDialogPanel {
    unsigned char headerPad[0x54];
    UiSubControl subControl0;   // +0x54
    UiSubControl subControl1;   // +0x84
    UiSubControl subControl2;   // +0xb4
    UiSubControl subControl3;   // +0xe4
    unsigned char midPad[0x3c]; // +0x114 .. +0x14f
    UiSubControl subControl4;   // +0x150
    UiSubControl subControl5;   // +0x180

    void ReleaseSubControls();
};

void UiDialogPanel::ReleaseSubControls() {
    subControl4.Release();
    subControl5.Release();
    subControl0.Release();
    subControl1.Release();
    subControl2.Release();
    subControl3.Release();
}
