// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x1b04b0, 0x1b04c5) (21 bytes)
// Provisional queue symbol: provisional_sub_1b04b0
// Semantic symbol: TiDesktop::RefreshIfActive (?RefreshIfActive@TiDesktop@@QAEXXZ)
// Compiler profile: vc42-squad (Visual C++ 4.2)
//
// Called from RVA 0x1abf61 (after Mouse_SetDoubleClickEnabled(0) and
// Mouse_ShowCursor()). Checks bit 0x10 in TiDesktop::flags (+0x140) and, when
// set, invokes virtual slot 33 (+0x84) with argument 0.

enum TiDesktopActivityFlags {
    TID_FLAG_ACTIVE = 0x10
};

class TiDesktop {
public:
    virtual void Slot00() {}          // +0x00
    virtual void Slot01() {}          // +0x04
    virtual void Slot02() {}          // +0x08
    virtual void Slot03() {}          // +0x0c
    virtual void Slot04() {}          // +0x10
    virtual void Slot05() {}          // +0x14
    virtual void Slot06() {}          // +0x18
    virtual void Slot07() {}          // +0x1c
    virtual void Slot08() {}          // +0x20
    virtual void Slot09() {}          // +0x24
    virtual void Slot10() {}          // +0x28
    virtual void Slot11() {}          // +0x2c
    virtual void Slot12() {}          // +0x30
    virtual void Slot13() {}          // +0x34
    virtual void Slot14() {}          // +0x38
    virtual void Slot15() {}          // +0x3c
    virtual void Slot16() {}          // +0x40
    virtual void Slot17() {}          // +0x44
    virtual void Slot18() {}          // +0x48
    virtual void Slot19() {}          // +0x4c
    virtual void Slot20() {}          // +0x50
    virtual void Slot21() {}          // +0x54
    virtual void Slot22() {}          // +0x58
    virtual void Slot23() {}          // +0x5c
    virtual void Slot24() {}          // +0x60
    virtual void Slot25() {}          // +0x64
    virtual void Slot26() {}          // +0x68
    virtual void Slot27() {}          // +0x6c
    virtual void Slot28() {}          // +0x70
    virtual void Slot29() {}          // +0x74
    virtual void Slot30() {}          // +0x78
    virtual void Slot31() {}          // +0x7c
    virtual void Slot32() {}          // +0x80
    virtual void Refresh(int param) {} // +0x84

    void RefreshIfActive();

    unsigned char reserved04[0x13c];  // +0x04..+0x13f
    unsigned int flags;               // +0x140
};

void TiDesktop::RefreshIfActive() {
    if (flags & TID_FLAG_ACTIVE) {
        Refresh(0);
    }
}
