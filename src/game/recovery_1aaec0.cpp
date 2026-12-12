// Retail RVA: 0x1aaec0 (63 bytes, [0x1aaec0, 0x1aaeff))
// Provisional queue symbol: provisional_sub_1aaec0
// Semantic role: Updates bound boolean/value pointer on check/uncheck events (0x11/0x12) and notifies callback (0x0c).

class UiCheckBox;

typedef void (__fastcall* UiCheckBoxCallback)(UiCheckBox* box, int eventCode, void* eventData);

class UiCheckBox {
public:
    unsigned char pad0[0x28];
    UiCheckBoxCallback callback;  // 0x28
    unsigned char pad1[0x10c];
    int* valuePtr;                // 0x138
    int checkedValue;             // 0x13c
    int uncheckedValue;           // 0x140

    void HandleToggleEvent(int eventCode, void* eventData);
};

void UiCheckBox::HandleToggleEvent(int eventCode, void* eventData) {
    if (eventCode == 0x11) {
        *this->valuePtr = this->checkedValue;
    } else if (eventCode == 0x12) {
        *this->valuePtr = this->uncheckedValue;
    }
    if (this->callback != 0) {
        this->callback(this, 0xc, eventData);
    }
}
