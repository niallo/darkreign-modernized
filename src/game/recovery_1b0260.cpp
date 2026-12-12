// Clean-room recovery of GOG 2.1.0.46 DKREIGN.EXE RVA 0x1b0260 (26 bytes).
// Queue symbol: provisional_sub_1b0260 -> semantic name: UiManager::DeactivateControls.
// Iterates the linked list at [this+0x04] (next pointer at [node+0x04]) and
// invokes virtual slot +0x20 with argument 0 on each control.

class UiControl {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void SetActive(int active); // +0x20

    UiControl *nextSibling; // +0x04
};

class UiManager {
public:
    int reserved00;
    UiControl *firstControl; // +0x04

    void DeactivateControls();
};

void UiManager::DeactivateControls() {
    for (UiControl *node = firstControl; node != 0; node = node->nextSibling) {
        node->SetActive(0);
    }
}
