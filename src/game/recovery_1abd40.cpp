// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA 0x1abd40 (92 bytes).
// Queue symbol: provisional_sub_1abd40.
// Ends drag, unfreezes mouse cursor, restores saved mouse position and 5-dword state.

extern "C" void __fastcall Mouse_UnfreezeCursor();
extern "C" void __fastcall Mouse_SetPosition(int x, int y);

struct TiMouseSnapshot {
    int x;
    int y;
    int field08;
    int field0c;
    int field10;
};

struct TiWindow {
    unsigned char pad00[0xb8];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_184_0[48];
#endif
    TiMouseSnapshot savedMouse;   // +0xb8 .. +0xcb
    unsigned char padcc[0x14];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_224_1[8];
#endif
    TiMouseSnapshot currentMouse; // +0xe0 .. +0xf3

    void EndDrag();
    void RestoreCursorAndState();
};

void TiWindow::RestoreCursorAndState() {
    EndDrag();
    Mouse_UnfreezeCursor();
    Mouse_SetPosition(savedMouse.x, savedMouse.y);
    currentMouse = savedMouse;
}
