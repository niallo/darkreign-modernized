#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1a9790, 0x1a9ba4)
// (890 B body [0x1a9790, 0x1a9b0a) + 154 B VC4.2 EH unwind funclets [0x1a9b0a, 0x1a9ba4)).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Queue symbol: ??0MenuButton@@QAE@PBDHABUMenuBounds@@0PAUFontChoice@@PAXH@Z
//
// Retail evidence:
// - Direct callers (e.g. RVA 0xf45fa, 0x1ab150) pass an allocated 0x138-byte receiver
//   in ECX and 7 stack arguments (ret 0x1c).
// - Base class MenuButtonBase (0x48 bytes, inherits Panel) sets intermediate vtables
//   0x5b3610 (primary, RVA 0x1b3610) and 0x5b3608 (bounds, RVA 0x1b3608) in its inlined
//   constructor and unwinds via RVA 0x14e1e0 (EH state 1).
// - Embedded members: 3 zero-initialized fields at +0x48..+0x50, four UiBitmap objects
//   at +0x54, +0x84, +0xb4, +0xe4 (EH states 2..9), EditorString label at +0x114 (EH
//   state 10), font/callback fields at +0x120..+0x128, and UiPoint textOffset at +0x12c.
// - Final vtables: primary 0x5b3658 (RVA 0x1b3658) at +0x00 and bounds 0x5b3650
//   (RVA 0x1b3650) at +0x10.

extern "C" {
extern const char rectMethods[];               // RVA 0x1b2780 (bound: _menuBoundsTable)
extern const char g_uiBitmapVtable[];              // RVA 0x1b2788 (bound: _g_uiBitmapVtable)
extern const void *pointDispatch[];              // RVA 0x1b26a8 (bound: _editMemberTable)
extern unsigned char g_paletteRemaps[];            // RVA 0x36a000 (bound: _g_paletteRemaps)
extern const char g_menuButtonBaseBoundsVtable[];  // RVA 0x1b3608 (unbound)
extern const void *g_menuButtonBaseVtable[];       // RVA 0x1b3610 (unbound)
extern const char g_menuButtonBoundsVtable[];      // RVA 0x1b3650 (unbound)
extern const void *g_menuButtonVtable[];           // RVA 0x1b3658 (unbound)
extern int g_menuButtonDefaultOffsetX;             // RVA 0x3177a4 (unbound)
extern int g_menuButtonDefaultOffsetY;             // RVA 0x3177a8 (unbound)
}

struct FontChoice;

struct EditorString {
    char *data;
    unsigned int capacity;
    unsigned int length;

    EditorString() {
        data = 0;
        length = 0;
        capacity = 0;
    }

    ~EditorString();                          // RVA 0x1a0820 (bound: ??1EditorString@@QAE@XZ)
    EditorString operator=(const char *text); // RVA 0x1a04f0 (bound: ??4EditorString@@QAE?AU0@PBD@Z)
};

struct MenuBounds {
    const char *vtable;
    int x;
    int y;
    int width;
    int height;

    MenuBounds() {
        vtable = rectMethods;
    }
};

struct UiPoint {
    const void **vtable;
    int x;
    int y;

    UiPoint() : vtable(pointDispatch) {}
};

struct UiPanelLink {
    unsigned char *paletteRemap;
    int remapState;

    UiPanelLink() {
        remapState = 0;
        paletteRemap = g_paletteRemaps;
    }
};

struct UiBitmap : public MenuBounds {
    EditorString name;      // +0x14..+0x1f
    void *bitmap;           // +0x20
    unsigned int flag0 : 1; // +0x24 bit 0
    unsigned int flag1 : 1; // +0x24 bit 1
    UiPanelLink remap;      // +0x28..+0x2f

    UiBitmap() : MenuBounds(), name(), remap() {
        vtable = g_uiBitmapVtable;
        bitmap = 0;
        height = 0;
        width = 0;
        y = 0;
        x = 0;
        flag1 = 0;
        flag0 = 0;
    }

    ~UiBitmap(); // RVA 0xdce00 (bound: ??1UiBitmap@@QAE@XZ)
};

struct Panel {
    const void **vtable;       // +0x00
    int listLinks[3];          // +0x04..+0x0f

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_0[8];
#endif
    MenuBounds bounds;         // +0x10..+0x23
    int controlReserved24;     // +0x24
    void *parent;              // +0x28
    EditorString controlName;  // +0x2c..+0x37
    EditorString controlLabel; // +0x38..+0x43
    int controlReserved44;     // +0x44

    Panel(const char *name, void *parentControl); // RVA 0x19fa20 (bound: ??0Panel@@QAE@PBDPAX@Z)
    ~Panel();                                     // RVA 0xe6100 (bound: ??1Panel@@QAE@XZ)
};

struct MenuButtonBase : public Panel {
    int buttonState0; // +0x48
    int buttonState1; // +0x4c
    int buttonState2; // +0x50

    MenuButtonBase(const char *name, void *parentControl)
        : Panel(name, parentControl) {
        bounds.vtable = g_menuButtonBaseBoundsVtable;
        vtable = g_menuButtonBaseVtable;
        buttonState2 = 0;
        buttonState0 = 0;
        buttonState1 = 0;
    }

    ~MenuButtonBase(); // RVA 0x14e1e0 (unbound)
};

class MenuButton : public MenuButtonBase {
public:
    UiBitmap normalBitmap;       // +0x54..+0x83
    UiBitmap hoverBitmap;        // +0x84..+0xb3
    UiBitmap pressedBitmap;      // +0xb4..+0xe3
    UiBitmap disabledBitmap;     // +0xe4..+0x113
    EditorString label;          // +0x114..+0x11f
    FontChoice *font;            // +0x120
    void *callback;              // +0x124
    void *altCallback;           // +0x128
    UiPoint textOffset;          // +0x12c..+0x137

    MenuButton(
        const char *name,
        int parentControl,
        const MenuBounds &rect,
        const char *labelText,
        FontChoice *fontChoice,
        void *clickCallback,
        int alternateCallback);
};

MenuButton::MenuButton(
    const char *name,
    int parentControl,
    const MenuBounds &rect,
    const char *labelText,
    FontChoice *fontChoice,
    void *clickCallback,
    int alternateCallback)
    : MenuButtonBase(name, (void *)(dr_iptr)parentControl),
      normalBitmap(),
      hoverBitmap(),
      pressedBitmap(),
      disabledBitmap(),
      label(),
      textOffset() {
    vtable = g_menuButtonVtable;
    bounds.vtable = g_menuButtonBoundsVtable;
    bounds.x = rect.x;
    bounds.y = rect.y;
    bounds.width = rect.width;
    bounds.height = rect.height;
    label = labelText;
    font = fontChoice;
    callback = clickCallback;
    if (alternateCallback == 0) {
        altCallback = clickCallback;
    } else {
        altCallback = (void *)(dr_iptr)alternateCallback;
    }
    textOffset.x = g_menuButtonDefaultOffsetX;
    textOffset.y = g_menuButtonDefaultOffsetY;
}
