// Retail RVA: 0x299b0 (size 53 B)
// Queue symbol: @IgiDisp_DrawListTextItem@32

extern "C" unsigned char g_paletteRemaps[];
extern "C" void __fastcall provisional_sub_5a900(
    int drawX,
    int drawY,
    const char* text,
    int alignment,
    int isDefaultColor,
    unsigned char* paletteRemaps,
    void* surface,
    int flags);

extern "C" void __fastcall IgiDisp_DrawListTextItem(
    void* unusedContext,
    int itemX,
    int itemY,
    const char* text,
    int unusedArg1,
    int unusedArg2,
    int isSelected,
    void* surface) {
    (void)unusedContext;
    (void)unusedArg1;
    (void)unusedArg2;
    if (text != 0) {
        provisional_sub_5a900(itemX + 2, itemY, text, 0, isSelected == 0, g_paletteRemaps, surface, 0);
    }
}
