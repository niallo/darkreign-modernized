#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1ad710, 0x1ad7d4) (196 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Queue provenance: provisional_sub_1ad710 (profile vc42-squad).
// Semantic identity: TiPanel::Draw(const UiRect *clipRect)
//
// Retail evidence:
// - Placed immediately after TiPanel::TiPanel(const char *, void *, const UiBounds &, const UiBitmap &)
//   (0x1ad4d0) and TiPanel::TiPanel(const char *, void *, const UiBounds &, int) (0x1ad610).
// - Referenced in primary vtable g_tiPanelVtable (RVA 0x1b38a8, slot +0x20) as the Draw override.
// - Checks TiControl visibility flag (controlFlags & 0x2000 at +0x24); if clear, returns immediately.
// - If backgroundBitmap (+0x4c) has a bitmap pointer (+0x6c) or remap flag (+0x70 bit 1), draws it
//   at (x, y) using UiImage::Draw(x, y) (0x1a6ff0) when clipRect == NULL or
//   UiBitmap::Draw(x, y, clipRect) (0x1a7250) when clipRect != NULL.
// - Otherwise, if drawFrame (+0x48 bit 0) is set, draws a button face via Ui_DrawButtonFace (0x1a8af0)
//   when drawButtonFace (+0x48 bit 1) is set, a layered frame via Ui_DrawLayeredFrame (0x1a8ba0) when
//   drawLayeredFrame (+0x48 bit 2) is set, or a beveled rectangle via Ui_DrawBeveledRect (0x1a89a0).
// - Finishes by delegating to TiControl::Draw((int)clipRect) (0x19ffb0).

#include "ui_frame.h"

extern "C" void __fastcall Ui_DrawButtonFace(
    int left, int top, int right, int bottom, int selected, int highlighted);

struct UiRect {
    const void *vtable; // +0x00
    int x;              // +0x04
    int y;              // +0x08
    int width;          // +0x0c
    int height;         // +0x10
};

struct UiImage {
    const void *vtable;              // +0x00
    int srcX;                        // +0x04
    int srcY;                        // +0x08
    int width;                       // +0x0c
    int height;                      // +0x10
    unsigned char nameFields[0x0c];  // +0x14..+0x1f
    void *bitmap;                    // +0x20
    unsigned int transparent : 1;    // +0x24 bit 0
    unsigned int useRemap : 1;       // +0x24 bit 1
    unsigned char *paletteRemap;     // +0x28
    int remapOffset;                 // +0x2c

    void Draw(int drawX, int drawY); // RVA 0x1a6ff0 (?Draw@UiImage@@QAEXHH@Z)
};

struct UiBitmap : public UiImage {
    void Draw(int drawX, int drawY, const UiRect *clipRect); // RVA 0x1a7250 (?Draw@UiBitmap@@QAEXHHPBUUiRect@@@Z)
};

struct TiControl {
    const void **primaryVtable;      // +0x00
    unsigned char baseFields[0x0c];  // +0x04..+0x0f

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_0[8];
#endif
    const void **boundsVtable;       // +0x10
    int x;                           // +0x14
    int y;                           // +0x18


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_28_1[4];
#endif
    int width;                       // +0x1c
    int height;                      // +0x20
    unsigned int controlFlags;       // +0x24
    unsigned char controlRest[0x20]; // +0x28..+0x47

    void Draw(int clipRect); // RVA 0x19ffb0 (?Draw@TiControl@@QAEXH@Z)
};

class TiPanel : public TiControl {
public:
    unsigned int drawFrame : 1;        // +0x48 bit 0
    unsigned int drawButtonFace : 1;   // +0x48 bit 1
    unsigned int drawLayeredFrame : 1; // +0x48 bit 2
    UiBitmap backgroundBitmap;         // +0x4c..+0x7b

    void Draw(const UiRect *clipRect);
};

void TiPanel::Draw(const UiRect *clipRect) {
    if ((controlFlags & 0x2000u) == 0) {
        return;
    }

    if (backgroundBitmap.bitmap != 0 || backgroundBitmap.useRemap) {
        if (clipRect == 0) {
            backgroundBitmap.UiImage::Draw(x, y);
        } else {
            backgroundBitmap.Draw(x, y, clipRect);
        }
    } else if (drawFrame) {
        if (drawButtonFace) {
            Ui_DrawButtonFace(x, y, x + width, y + height, 0, 0);
        } else if (drawLayeredFrame) {
            Ui_DrawLayeredFrame(x, y, x + width, y + height, 1, 0);
        } else {
            Ui_DrawBeveledRect(x, y, x + width - 1, y + height - 1, 0, 1);
        }
    }

    TiControl::Draw((dr_iptr)clipRect);
}
