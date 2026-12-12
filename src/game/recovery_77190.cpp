struct OverlayDisplayRecord {
    int reserved0;
    void* sortDisplay;
    unsigned char pad08[0x48];
    void* palette;
};

extern "C" {
void __fastcall SortDisplay_SetPalette(void* sortDisplay, void* palette);
void __fastcall SortDisplay_SetState(void* sortDisplay, int state);
}

/* Retail RVA 0x77190 (30 B); legacy queue symbol provisional_sub_77190 */
extern "C" void __fastcall Overlay_SetDisplayState(OverlayDisplayRecord* overlay, int state) {
    SortDisplay_SetPalette(overlay->sortDisplay, overlay->palette);
    SortDisplay_SetState(overlay->sortDisplay, state);
}
