#include "dr_types.h"
// Target: GOG 2.1.0.46 DKREIGN.EXE [0x1abdd0, 0x1abe04) (52 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Source unit provenance: D:\Dev\Projects\DarkReign\IfTactics\TiDesktop.cpp
// (TiDesktop vtable at RVA 0x1b37b8, slot 7 (+0x1c) = RVA 0x1b37d4 -> 0x005abdd0).
//
// Semantic role: TiDesktop::SetModalControl(TiWindow *modalControl).
// When clearing the modal control (modalControl == 0), reloads the desktop
// palette from backgroundBitmap.name.text under resourceDir via the existing
// palette loader at RVA 0x1a87b0 (@provisional_sub_1a87b0@12), then delegates
// to TiWindow::SetModalControl(modalControl) at RVA 0x1affc0.

#include "editor_string.h"

extern "C" {
// Existing claimed symbol at RVA 0x1a87b0 (src/tiutils_load_palette.cpp).
int __fastcall provisional_sub_1a87b0(
    unsigned char **outputPalette,
    const char *bitmapName,
    const char *resourceDir
);
}

struct UiControl;

struct TiStatusControl {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void SetText(const char *text); // vtable +0x40
};

struct TiDesktopControl {
    unsigned char header[0x38];             // +0x00..+0x37
    const char *helpText;                   // +0x38
    unsigned int helpTextCapacity;          // +0x3c
    unsigned int helpTextLength;            // +0x40
};

struct TiWindow {
    unsigned char baseStorage[0x148];       // +0x04..+0x14b (after 4-byte vptr at +0x00)

    void SetModalControl(TiWindow *modalControl); // RVA 0x1affc0 (?SetModalControl@TiWindow@@UAEXPAU1@@Z)
    void SetCaptureControl(UiControl *control);           // RVA 0x1b0280 (?SetCaptureControl@TiWindow@@QAEXPAUUiControl@@@Z)
};

struct TiDesktopBitmapLayout {
    unsigned char boundsHeader[0x14];       // +0x00..+0x13 (UiBounds: vptr, x, y, width, height)
    EditorString name;                      // +0x14..+0x1f (name.text at TiDesktop+0x170)
    unsigned char surfaceTail[0x10];        // +0x20..+0x2f (surface, flags, paletteLink)
};

struct TiDesktop : public TiWindow {
public: virtual void _dr_no_vtable_key();
    unsigned char bitmapCache[0x10];        // +0x14c..+0x15b (UiBitmapCache)
    TiDesktopBitmapLayout backgroundBitmap; // +0x15c..+0x18b (UiBitmap)
    unsigned char *palette;                 // +0x18c
    const char *resourceDir;                // +0x190
    void *tooltipState;                     // +0x194
    TiStatusControl *statusControl;         // +0x198
    void *focusControl;                     // +0x19c

    virtual void SetModalControl(TiWindow *modalControl);
    virtual void SetHoveredControl(TiDesktopControl *control);
};

DR_I386_SIZE_CHECK(DrTiWindowLayoutCheck, sizeof(TiWindow) == 0x14c);
DR_I386_SIZE_CHECK(DrTiDesktopBitmapLayoutCheck, sizeof(TiDesktopBitmapLayout) == 0x30);
DR_I386_SIZE_CHECK(DrTiDesktopLayoutCheck, sizeof(TiDesktop) == 0x1a0);

void TiDesktop::SetModalControl(TiWindow *modalControl) {
    if (modalControl == 0) {
        provisional_sub_1a87b0(&this->palette, this->backgroundBitmap.name.text, this->resourceDir);
    }
    TiWindow::SetModalControl(modalControl);
}

void TiDesktop::SetHoveredControl(TiDesktopControl *control) {
    TiWindow::SetCaptureControl((UiControl *)control);
    if (this->statusControl != 0) {
        if (control != 0 && control->helpTextLength != 0) {
            this->statusControl->SetText(control->helpText);
        } else {
            this->statusControl->SetText(0);
        }
    }
}
