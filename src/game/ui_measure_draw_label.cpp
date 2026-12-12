// Recovered from GOG 2.1.0.46 DKREIGN.EXE span [0x1a9bb0, 0x1a9d84) (468 bytes).
// Queue/provisional symbol: provisional_sub_1a9bb0
// Semantic identity: UiButtonBase::Draw(int) — draws a UI button's state-selected
// image or beveled fallback face, centers and draws its label with pressed-state
// text offset, and delegates to TiControl::Draw(int).
//
// Retail evidence:
// - Referenced in primary vtable slot +0x20 of UiButtonBase (RVA 0x1b3658 -> 0x1b3678),
//   UiStepButton (RVA 0x1b36a0 -> 0x1b36c0), and a sibling UiButtonBase subclass
//   (RVA 0x1b36e8 -> 0x1b3708).
// - __thiscall with 1 stack argument (ret 0x4); delegates to TiControl::Draw(int)
//   at RVA 0x19ffb0 even when the visibility flag (controlFlags & 0x2000) is clear.
// - Matches UiButtonBase layout established in src/ui_button_base_ctor.cpp (RVA 0x1a92b0).

#include "graph_draw.h"

struct FontStyle {
    const unsigned char *paletteBase; // +0x00
    int paletteOffset;                // +0x04
    int fontIndex;                    // +0x08

    void drawText(int drawX, int drawY, const unsigned char *str) const;
};

struct BitmapFontSlot {
    unsigned char header[24]; // +0x00..+0x17

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_24_0[4];
#endif
    int height;               // +0x18 (0x32bff0 + 0x18 = 0x32c008)
    #ifdef DR_PORT_LP64
    unsigned char rest[808 - 32];
#else
    unsigned char rest[800 - 28];
#endif
};

struct AlternateFontInfo {
    unsigned char header[32]; // +0x00..+0x1f
    int height;               // +0x20 (0x327730 + 0x20 = 0x327750)
};

extern "C" {
extern int g_singleByteText;                  // RVA 0x32bfe0
extern BitmapFontSlot g_bitmapFontSlots[];    // RVA 0x32bff0
extern AlternateFontInfo g_fontAlternateInfo; // RVA 0x327730

int __fastcall Font_MeasureText(const unsigned char *text, int fontIndex);
void __fastcall provisional_sub_5a900(
    int x, int y, const unsigned char *text, int limit,
    int fontIndex, const unsigned char *remap,
    const GraphClipRect *clip, GraphBitmap *bitmap);
void __fastcall Ui_DrawButtonFace(
    int left, int top, int right, int bottom, int selected, int highlighted);
}

inline void FontStyle::drawText(int drawX, int drawY, const unsigned char *str) const {
    provisional_sub_5a900(
        drawX,
        drawY,
        str,
        0,
        fontIndex,
        paletteBase + paletteOffset,
        0,
        Graph_GetDrawBitmap());
}

static inline int getFontHeight(int fontIndex) {
    return g_singleByteText ? g_bitmapFontSlots[fontIndex].height : g_fontAlternateInfo.height;
}

struct UiImage {
    unsigned char header[0x20]; // +0x00..+0x1f

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_32_0[8];
#endif
    void *bitmap;               // +0x20
    unsigned int flags;         // +0x24 (bit 0x2 = valid remap image)

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_40_1[4];
#endif
    unsigned char tail[0x08];   // +0x28..+0x2f (total size 0x30)

    int isValid() const {
        return bitmap != 0 || (flags & 2) != 0;
    }

    void Draw(int drawX, int drawY); // RVA 0x1a6ff0 (?Draw@UiImage@@QAEXHH@Z)
};

class TiControl {
public:
    const void **vtable;            // +0x00
    unsigned char baseFields[0x10]; // +0x04..+0x13


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_20_0[12];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_20_2[4];
#endif
    int x;                          // +0x14
    int y;                          // +0x18

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_28_1[4];
#endif
    int width;                      // +0x1c
    int height;                     // +0x20
    unsigned int controlFlags;      // +0x24 (0x400=highlighted, 0x1000=activeStyle, 0x2000=visible)
    unsigned char controlRest[0x20];// +0x28..+0x47

    void Draw(int redrawFlag); // RVA 0x19ffb0 (?Draw@TiControl@@QAEXH@Z)
};

class UiButtonBase : public TiControl {
public:
    int pressedState;               // +0x48 (1 = pressed)
    int activeState;                // +0x4c (1 = active/selected)
    int reservedState;              // +0x50
    UiImage normalImage;            // +0x54..+0x83
    UiImage hoverImage;             // +0x84..+0xb3
    UiImage activeImage;            // +0xb4..+0xe3
    UiImage activeHoverImage;       // +0xe4..+0x113
    const unsigned char *labelText; // +0x114
    unsigned int labelCapacity;     // +0x118
    unsigned int labelLength;       // +0x11c
    FontStyle *normalFontStyle;     // +0x120
    FontStyle *hoverFontStyle;      // +0x124
    FontStyle *activeFontStyle;     // +0x128
    const void **textOffsetVtable;  // +0x12c
    int textOffsetX;                // +0x130
    int textOffsetY;                // +0x134

    void Draw(int redrawFlag);
};

void UiButtonBase::Draw(int redrawFlag) {
    if ((controlFlags & 0x2000) != 0) {
        int highlighted = controlFlags & 0x400;
        UiImage *image;
        if (highlighted == 0) {
            image = &normalImage;
            if (activeState == 1) {
                image = &activeImage;
            }
        } else {
            image = hoverImage.isValid() ? &hoverImage : &normalImage;
            if (activeState == 1) {
                image = activeHoverImage.isValid() ? &activeHoverImage : &activeImage;
            }
        }

        if (!image->isValid()) {
            image = 0;
        }

        if (width != 0 && height != 0) {
            if (image != 0) {
                image->Draw(x, y);
            } else {
                Ui_DrawButtonFace(
                    x,
                    y,
                    x + width,
                    y + height,
                    (pressedState == 1) != 0 ? 1 : 0,
                    highlighted ? 1 : 0);
            }
        }

        if (labelLength != 0) {
            FontStyle *fontStyle;
            if ((controlFlags & 0x1000) != 0 || activeState == 1) {
                fontStyle = activeFontStyle;
            } else if ((controlFlags & 0x400) != 0) {
                fontStyle = hoverFontStyle;
            } else {
                fontStyle = normalFontStyle;
            }

            int textWidth = Font_MeasureText(labelText, fontStyle->fontIndex);
            int offsetX = (width + 1) / 2 - textWidth / 2;
            int drawY = (height / 2 - getFontHeight(fontStyle->fontIndex) / 2) + y;
            int drawX = x + offsetX;

            if (pressedState == 1) {
                drawY += textOffsetY;
                drawX += textOffsetX;
            }

            fontStyle->drawText(drawX, drawY, labelText);
        }
    }

    TiControl::Draw(redrawFlag);
}
