// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Source unit: D:\Dev\Projects\DarkReign\IfTactics\TiDesktop.cpp
// Retail span: [0x1abf50, 0x1abf68) (24 bytes)
// Provisional queue symbol: provisional_sub_1abf50
// Semantic symbol: TiDesktop::Activate (?Activate@TiDesktop@@QAEXXZ)
// Compiler profile: vc42-squad (Visual C++ 4.2)

extern "C" void __fastcall Mouse_SetDoubleClickEnabled(int enabled);
extern "C" void __fastcall Mouse_ShowCursor();

class TiDesktop {
public:
    void RefreshIfActive();
    void Activate();
};

void TiDesktop::Activate() {
    Mouse_SetDoubleClickEnabled(0);
    Mouse_ShowCursor();
    RefreshIfActive();
}
