// Retail RVA: 0x1abe10 (79 bytes, [0x1abe10, 0x1abe5f))
// Provisional queue symbol: provisional_sub_1abe10
// Semantic role: Clears the draw bitmap with the UI bevel background color, presents, and applies desktop palette.

extern "C" {
    extern unsigned char* g_tacticsPalette;
    void* __fastcall Graph_GetDrawBitmap(void);
    void __fastcall Graph_FillBitmapRect(void* bitmap, int reserved, int x0, int y0, int flags, int width, int height, int color);
    void __fastcall BackBuffer_Present(void);
    void __fastcall Graph_SetPalette(void* palette, int startIndex, int count);
}

class TiDesktop {
public:
    unsigned char pad0[0x18c];
    void* palette;  // 0x18c

    void ApplyPalette(void);
};

void TiDesktop::ApplyPalette(void) {
    if (this->palette != 0) {
        Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, 0, 0, 0x281, 0x1e1, g_tacticsPalette[4]);
        BackBuffer_Present();
        Graph_SetPalette(this->palette, 0, 0x100);
    }
}
