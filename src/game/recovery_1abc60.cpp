// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA 0x1abc60 (90 bytes).
// Queue symbol: provisional_sub_1abc60.
// Draws background image/bitmap if loaded or flagged, then draws child controls.

struct UiRect;
struct UiControl;

struct UiImage {
    void Draw(int x, int y);
};

struct UiBitmap {
    void Draw(int x, int y, const UiRect* clipRect);
};

struct UiManager {
    unsigned char pad00[0x15c];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_348_0[64];
#endif
    unsigned char backgroundImage[0x20]; // +0x15c
    void* backgroundData;                // +0x17c
    unsigned int backgroundFlags;        // +0x180

    void DrawControls(UiControl* control, void* clipRect);
    void DrawBackgroundAndControls(UiControl* control, const UiRect* clipRect);
};

void UiManager::DrawBackgroundAndControls(UiControl* control, const UiRect* clipRect) {
    if (backgroundData != 0 || (backgroundFlags & 2) != 0) {
        if (clipRect != 0) {
            ((UiBitmap*)backgroundImage)->Draw(0, 0, clipRect);
        } else {
            ((UiImage*)backgroundImage)->Draw(0, 0);
        }
    }
    DrawControls(control, (void*)clipRect);
}
