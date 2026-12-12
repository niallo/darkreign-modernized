// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE .text RVA 0x1aadc0 (254 bytes, [0x1aadc0, 0x1aaebe)).
// Queue provenance: provisional_sub_1aadc0.
// Semantic symbol: ?Draw@UiLabelButton@@QAEXH@Z (UiLabelButton::Draw).
//
// Draws a labelled UI button derived from UiButtonBase:
// 1. Delegates base button rendering to UiButtonBase::Draw(drawParam).
// 2. Selects the normal (+0x150) or active/highlighted (+0x180) overlay UiImage
//    based on flags bit 0x400, and calls UiImage::Draw(imagePos) when
//    image->bitmap == 0 && (image->flags & 2) == 0.
// 3. If hasLabel (+0x14c) is non-zero, selects normalFont (+0x120) or activeFont
//    (+0x124) based on flags bit 0x400, measures labelText (+0x144) via
//    Font_MeasureText, computes vertically centered drawY using either
//    g_bitmapFontSlots[font->fontIndex].height (when g_singleByteText != 0) or
//    g_fontAlternateInfo.height, and draws labelText at (imagePos.x, drawY)
//    via Font_DrawText onto Graph_GetDrawBitmap().

struct GraphBitmap;
struct GraphClipRect;

struct UiPoint {
    const void *vtable; // +0x00
    int x;              // +0x04
    int y;              // +0x08
};

struct UiImage {
    const void *vtable;             // +0x00
    int srcX;                       // +0x04
    int srcY;                       // +0x08
    int width;                      // +0x0c
    int height;                     // +0x10
    unsigned char reserved[0x0c];   // +0x14..+0x1f
    const GraphBitmap *bitmap;      // +0x20
    unsigned int flags;             // +0x24
    const unsigned char *remapBase; // +0x28
    int remapOffset;                // +0x2c

    void Draw(const UiPoint &pos);  // RVA 0x1a7080 (?Draw@UiImage@@QAEXABUUiPoint@@@Z)
};

struct UiFont {
    const unsigned char *remapBase; // +0x00
    int remapOffset;                // +0x04
    int fontIndex;                  // +0x08
};

struct BitmapFontSlot {
    unsigned char header[24];       // +0x00..+0x17

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_24_0[4];
#endif
    int height;                     // +0x18 (0x32bff0 + 0x18 = 0x32c008)
    #ifdef DR_PORT_LP64
    unsigned char rest[808 - 32];
#else
    unsigned char rest[800 - 28];
#endif   // +0x1c..+0x31f
};

struct AlternateFontInfo {
    unsigned char header[32];       // +0x00..+0x1f

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_32_0[8];
#endif
    int height;                     // +0x20 (0x327730 + 0x20 = 0x327750)
};

extern "C" {
int __fastcall Font_MeasureText(const unsigned char *text, int fontIndex); // RVA 0x5a6b0
void __fastcall provisional_sub_5a900(
    int x,
    int y,
    const unsigned char *text,
    int limit,
    int fontIndex,
    const unsigned char *remap,
    const GraphClipRect *clip,
    GraphBitmap *dest); // RVA 0x5a900
GraphBitmap *__fastcall Graph_GetDrawBitmap(void); // RVA 0x9cba0

extern int g_singleByteText;                  // RVA 0x32bfe0
extern BitmapFontSlot g_bitmapFontSlots[];    // RVA 0x32bff0
extern AlternateFontInfo g_fontAlternateInfo; // RVA 0x327730
}

struct UiButtonBase {
    unsigned char baseFields[0x20]; // +0x00..+0x1f

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_32_0[12];
#endif
    int height;                     // +0x20
    unsigned int flags;             // +0x24
    unsigned char rest[0x120 - 0x28];

    void Draw(int drawParam);       // RVA 0x1a9bb0 (?Draw@UiButtonBase@@QAEXH@Z)
};

struct UiLabelButton : public UiButtonBase {
    UiFont *normalFont;             // +0x120
    UiFont *activeFont;             // +0x124
    unsigned char pad128[0x1c];     // +0x128..+0x143
    const unsigned char *labelText; // +0x144
    int pad148;                     // +0x148
    int hasLabel;                   // +0x14c
    UiImage normalImage;            // +0x150 (size 0x30)
    UiImage activeImage;            // +0x180 (size 0x30)
    UiPoint imagePos;               // +0x1b0 (x at +0x1b4, y at +0x1b8)

    void Draw(int drawParam);
};

void UiLabelButton::Draw(int drawParam) {
    UiButtonBase::Draw(drawParam);

    UiImage *image = ((flags & 0x400) == 0) ? &normalImage : &activeImage;
    if (image->bitmap == 0 && (image->flags & 2) == 0) {
        image->Draw(imagePos);
    }

    if (hasLabel != 0) {
        int drawY;
        UiFont *font = ((flags & 0x400) != 0) ? activeFont : normalFont;
        Font_MeasureText(labelText, font->fontIndex);

        if (g_singleByteText != 0) {
            drawY = (height / 2) - (g_bitmapFontSlots[font->fontIndex].height / 2) + imagePos.y;
        } else {
            drawY = (height / 2) - (g_fontAlternateInfo.height / 2) + imagePos.y;
        }

        int drawX = imagePos.x;
        const unsigned char *text = labelText;
        GraphBitmap *dest = Graph_GetDrawBitmap();
        provisional_sub_5a900(
            drawX,
            drawY,
            text,
            0,
            font->fontIndex,
            font->remapBase + font->remapOffset,
            0,
            dest);
    }
}
