// GOG 2.1.0.46 DKREIGN.EXE RVA [0x1abda0, 0x1abdcb) (43 bytes).
// Former queue name: provisional_sub_1abda0.
// Semantic name: UiLabeledControl::DrawLabel (descriptive; original spelling unknown).
// Delegates to Ui_DrawLabeledText (RVA 0x1a8dc0) with the widget's font style (+0x194)
// and the position coordinates from point (+0x04, +0x08), returning outRect.

struct UiRect {
    const void *vtable; // +0x00
    int x;              // +0x04
    int y;              // +0x08
    int width;          // +0x0c
    int height;         // +0x10
};

struct UiPoint {
    int reserved; // +0x00
    int x;        // +0x04
    int y;        // +0x08
};

struct UiFontStyle;

extern "C" UiRect *__fastcall Ui_DrawLabeledText(UiRect *out, int x, int y,
                                                 const char *text,
                                                 const UiFontStyle *fontStyle); // RVA 0x1a8dc0

struct UiLabeledControl {
    unsigned char pad00[0x194];
    const UiFontStyle *fontStyle; // +0x194

    UiRect *DrawLabel(UiRect *outRect, const char *text, const UiPoint *position);
};

UiRect *UiLabeledControl::DrawLabel(UiRect *outRect, const char *text, const UiPoint *position) {
    Ui_DrawLabeledText(outRect, position->x, position->y, text, fontStyle);
    return outRect;
}
