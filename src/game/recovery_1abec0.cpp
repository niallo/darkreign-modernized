// Retail RVA: 0x1abec0 (121 bytes, [0x1abec0, 0x1abf39))
// Provisional queue symbol: provisional_sub_1abec0
// Semantic role: Hides cursor, clears palette and screen to black, frees desktop palette, and tears down TiWindow.

#include <string.h>

extern "C" {
    __declspec(dllimport) void __cdecl free(void* ptr);
    void __fastcall Mouse_HideCursor(void);
    void* __fastcall Graph_GetDrawBitmap(void);
    void __fastcall Graph_FillBitmapRect(void* bitmap, int reserved, int x0, int y0, int flags, int width, int height, int color);
    void __fastcall BackBuffer_Present(void);
    void __fastcall Graph_SetPalette(void* palette, int startIndex, int count);
}

class TiWindow {
public:
    void CloseWindow(void);
};

class TiDesktop : public TiWindow {
public:
    unsigned char pad0[0x18c];
    void* palette;  // 0x18c

    void Shutdown(void);
};

void TiDesktop::Shutdown(void) {
    unsigned char blackPalette[0x300];
    Mouse_HideCursor();
    memset(blackPalette, 0, sizeof(blackPalette));
    Graph_SetPalette(blackPalette, 0, 0x100);
    Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, 0, 0, 0x281, 0x1e1, 0);
    BackBuffer_Present();
    if (this->palette != 0) {
        free(this->palette);
    }
    this->CloseWindow();
}
