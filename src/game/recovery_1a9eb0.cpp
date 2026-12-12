// Retail RVA: 0x1a9eb0 (61 bytes, [0x1a9eb0, 0x1a9eed))
// Provisional queue symbol: provisional_sub_1a9eb0
// Semantic role: Releases four embedded UiBitmap subobjects at offsets 0x54, 0x84, 0xb4, and 0xe4.

class UiBitmap {
public:
    virtual void vslot0(void) {}
    virtual void vslot1(void) {}
    virtual void Release(void) {}

    unsigned char data[0x2c];
};

class UiBitmapButton {
public:
    unsigned char pad0[0x54];
    UiBitmap normalBitmap;    // 0x54
    UiBitmap hoverBitmap;     // 0x84
    UiBitmap pressedBitmap;   // 0xb4
    UiBitmap disabledBitmap;  // 0xe4

    void ReleaseBitmaps(void);
};

void UiBitmapButton::ReleaseBitmaps(void) {
    this->normalBitmap.Release();
    this->hoverBitmap.Release();
    this->pressedBitmap.Release();
    this->disabledBitmap.Release();
}
