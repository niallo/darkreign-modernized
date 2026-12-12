// RVA 0x1ac940, size 17 B (queue symbol: provisional_sub_1ac940).
// Simple __thiscall setter storing a 32-bit field at offset 0x19c.

class TiControlFieldSetter {
public:
    unsigned char pad00[0x19c];
    int value;

    void SetFieldValue(int newValue);
};

void TiControlFieldSetter::SetFieldValue(int newValue) {
    value = newValue;
}
