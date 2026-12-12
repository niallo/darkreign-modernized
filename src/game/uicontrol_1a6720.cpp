// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA 0x1a6720..0x1a6738 (24 bytes).
// Queue symbol: sub_1a6720 (profile: vc42-cxx-eh).
// Semantic name: UiControl::SetAlternateColor (original class/method name unresolved).
// Callers: 0x4dc9fc..0x4dca6a and 0x51fdfc..0x51ff88 pass a control pointer in ECX,
// a color index on the stack (e.g. 0), and a palette byte from Text_LookUp.

extern "C" void __fastcall Font_SetAlternateColor(int index, unsigned char color);

class UiControl {
public:
    void SetAlternateColor(int colorIndex, unsigned char color);

    int unknown00;          // +0x00
    int unknown04;          // +0x04
    int alternateColorIndex; // +0x08
};

void UiControl::SetAlternateColor(int colorIndex, unsigned char color) {
    alternateColorIndex = colorIndex;
    Font_SetAlternateColor(colorIndex, color);
}
