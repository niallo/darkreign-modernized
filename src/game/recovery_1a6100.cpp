// GOG 2.1.0.46 DKREIGN.EXE RVA [0x1a6100, 0x1a611c) (28 bytes).
// Former queue name: provisional_sub_1a6100.
// Semantic name: UiBoundIntWidget::HandleNotify (descriptive; original spelling unknown).
// On eventCode == 4, writes the stored int value (+0x48) to *targetPtr (+0x44) if non-null.

struct UiBoundIntWidget {
    unsigned char pad00[0x44];
    int *targetPtr; // +0x44
    int value;      // +0x48

    void HandleNotify(void *sender, int eventCode);
};

void UiBoundIntWidget::HandleNotify(void *sender, int eventCode) {
    (void)sender;
    if (eventCode == 4) {
        if (targetPtr != 0) {
            *targetPtr = value;
        }
    }
}
