// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Source unit: D:\Dev\Projects\DarkReign\IfTactics\TiDesktop.cpp
// Retail span: [0x1ac580, 0x1ac59c) (28 bytes)
// Provisional queue symbol: provisional_sub_1ac580
// Semantic symbol: TiDesktop::SetStatusText (?SetStatusText@TiDesktop@@QAEXPBD@Z)
// Compiler profile: vc42-squad (Visual C++ 4.2)

class TiDesktopStatusControl {
public:
    virtual void Slot00() {}              // +0x00
    virtual void Slot01() {}              // +0x04
    virtual void Slot02() {}              // +0x08
    virtual void Slot03() {}              // +0x0c
    virtual void Slot04() {}              // +0x10
    virtual void Slot05() {}              // +0x14
    virtual void Slot06() {}              // +0x18
    virtual void Slot07() {}              // +0x1c
    virtual void Slot08() {}              // +0x20
    virtual void Slot09() {}              // +0x24
    virtual void Slot10() {}              // +0x28
    virtual void Slot11() {}              // +0x2c
    virtual void Slot12() {}              // +0x30
    virtual void Slot13() {}              // +0x34
    virtual void Slot14() {}              // +0x38
    virtual void Slot15() {}              // +0x3c
    virtual void SetText(const char *text) {} // +0x40
};

class TiDesktop {
public:
    void SetStatusText(const char *text);

    unsigned char reserved00[0x198];      // +0x00..+0x197
    TiDesktopStatusControl *statusControl; // +0x198
};

void TiDesktop::SetStatusText(const char *text) {
    if (statusControl != 0) {
        statusControl->SetText(text);
    }
}
