// Retail RVA: 0x1ad150 (55 bytes, [0x1ad150, 0x1ad187))
// Provisional queue symbol: provisional_sub_1ad150
// Semantic role: Releases four embedded UiBitmap subobjects on TiDial at offsets 0x48, 0x78, 0xa8, and 0xd8.

class UiBitmap {
public:
    virtual void vslot0(void) {}
    virtual void vslot1(void) {}
    virtual void Release(void) {}

    unsigned char data[0x2c];
};

class TiDial {
public:
    unsigned char pad0[0x48];
    UiBitmap bitmap0;  // 0x48
    UiBitmap bitmap1;  // 0x78
    UiBitmap bitmap2;  // 0xa8
    UiBitmap bitmap3;  // 0xd8

    void ReleaseBitmaps(void);
};

void TiDial::ReleaseBitmaps(void) {
    this->bitmap0.Release();
    this->bitmap1.Release();
    this->bitmap2.Release();
    this->bitmap3.Release();
}
