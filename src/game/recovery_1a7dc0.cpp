// Retail RVA: 0x1a7dc0 (39 bytes, [0x1a7dc0, 0x1a7de7))
// Provisional queue symbol: provisional_sub_1a7dc0
// Semantic role: Copies four 32-bit rectangle fields from source+0x04..0x10 into this+0x14..0x20.

struct UiRectSource {
    int reserved0;
    int left;
    int top;
    int right;
    int bottom;
};

class UiControlRect {
public:
    unsigned char pad0[0x14];
    int left;    // 0x14
    int top;     // 0x18
    int right;   // 0x1c
    int bottom;  // 0x20

    void CopyBounds(const UiRectSource* src);
};

void UiControlRect::CopyBounds(const UiRectSource* src) {
    this->left = src->left;
    this->top = src->top;
    this->right = src->right;
    this->bottom = src->bottom;
}
