// Retail RVA: 0x1a64a0 (55 bytes, [0x1a64a0, 0x1a64d7))
// Provisional queue symbol: provisional_sub_1a64a0
// Semantic role: Releases four embedded UiBitmap subobjects at offsets 0x28, 0x58, 0x88, and 0xb8.

class UiBitmap {
public:
    virtual void vslot0(void) {}
    virtual void vslot1(void) {}
    virtual void Release(void) {}

    unsigned char data[0x2c];
};

class UiFourStateIcon {
public:
    unsigned char pad0[0x28];
    UiBitmap normalBitmap;    // 0x28
    UiBitmap hoverBitmap;     // 0x58
    UiBitmap pressedBitmap;   // 0x88
    UiBitmap disabledBitmap;  // 0xb8

    void ReleaseBitmaps(void);
};

void UiFourStateIcon::ReleaseBitmaps(void) {
    this->normalBitmap.Release();
    this->hoverBitmap.Release();
    this->pressedBitmap.Release();
    this->disabledBitmap.Release();
}
