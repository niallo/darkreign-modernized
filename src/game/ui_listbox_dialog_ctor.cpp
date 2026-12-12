// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1aee30, 0x1af273) (1091 bytes primary body;
// full VC4.2 /GX compiler section [0x1aee30, 0x1af31b) = 1259 bytes including EH unwind funclets).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Queue provenance: provisional_sub_1aee30 (lane DRAIN-1d25d63f-1aee30).
// Semantic identity: UiDropdown::UiDropdown(
//   const char *name, void *callback,
//   const UiBitmap &normalBitmap, const UiBitmap &hoverBitmap,
//   const UiBitmap &pressedBitmap, const UiBitmap &disabledBitmap,
//   const UiBounds &collapsedRect, const UiBounds &expandedRect,
//   const UiPoint &cellSize, int listMode)
// (UIListBox subclass implementing dropdown controls such as ScenarioType and ChatStartingUnits;
// installs primary vtable 0x1b3a00 and secondary bounds vtable 0x1b39f8; see
// src/uidropdown_handle_event.cpp for UiDropdown::handleEvent at slot +0x14).

extern "C" {
extern unsigned char g_paletteRemaps[];                 // RVA 0x36a000 (bound: _g_paletteRemaps)
extern const void *pointDispatch[];                   // RVA 0x1b26a8 (bound: _editMemberTable)
extern const void *rectMethods[];                   // RVA 0x1b2780 (bound: _menuBoundsTable)
extern const void *g_uiBitmapVtable[];                  // RVA 0x1b2788 (bound: _g_uiBitmapVtable)
extern const void *g_uiDropdownBoundsVtable[];          // RVA 0x1b39f8 (unbound .rdata)
extern const void *g_uiDropdownVtable[];                // RVA 0x1b3a00 (unbound .rdata)
}

struct EditorString {
    const unsigned char *data; // +0x00
    int capacity;              // +0x04
    int length;                // +0x08

    EditorString() {
        data = 0;
        length = 0;
        capacity = 0;
    }

    ~EditorString(); // RVA 0x1a0820 (bound: ??1EditorString@@QAE@XZ)
};

struct UiPoint {
    const void **vtable; // +0x00
    int x;               // +0x04
    int y;               // +0x08

    UiPoint() {
        vtable = pointDispatch;
    }
};

struct UiBounds : public UiPoint {
    int width;           // +0x0c
    int height;          // +0x10

    UiBounds() : UiPoint() {
        vtable = rectMethods;
    }

    UiBounds(const UiBounds &other);

    UiBounds operator=(const UiBounds &other) {
        x = other.x;
        y = other.y;
        width = other.width;
        height = other.height;
        return *this;
    }
};

struct UiPanelLink {
    unsigned char *paletteRemap; // +0x00
    int remapState;              // +0x04

    UiPanelLink() {
        remapState = 0;
        paletteRemap = g_paletteRemaps;
    }
};

struct UiBitmap : public UiBounds {
    EditorString name;       // +0x14..+0x1f
    void *bitmap;            // +0x20
    unsigned int flag0 : 1;  // +0x24 bit 0
    unsigned int flag1 : 1;  // +0x24 bit 1
    UiPanelLink paletteLink; // +0x28..+0x2f

    UiBitmap() : UiBounds(), name(), paletteLink() {
        vtable = g_uiBitmapVtable;
        bitmap = 0;
        height = 0;
        width = 0;
        y = 0;
        x = 0;
        flag1 = 0;
        flag0 = 0;
    }

    ~UiBitmap();                             // RVA 0xdce00 (bound: ??1UiBitmap@@QAE@XZ)
    UiBitmap operator=(const UiBitmap &rhs); // RVA 0xe5d40 (bound: ??4UiBitmap@@QAE?AU0@ABU0@@Z)
};

struct UIListBox {
    const void **primaryVtable;     // +0x00
    unsigned char linkFields[0x0c]; // +0x04..+0x0f
    const void **boundsVtable;      // +0x10
    int left;                       // +0x14
    int top;                        // +0x18
    int width;                      // +0x1c
    int height;                     // +0x20
    unsigned int flags;             // +0x24
    unsigned char listFields[0x7c]; // +0x28..+0xa3

    UIListBox(
        const char *name,
        void *callback,
        const UiBounds &bounds,
        const UiPoint &cellSize,
        int listMode,
        void *vScroll,
        void *hScroll); // RVA 0x1a0a40 (claimed: ??0UIListBox@@QAE@PBDPAXABUUiBounds@@ABUUiPoint@@H11@Z)
    ~UIListBox();       // RVA 0x163ee0 (bound: ??1UIListBox@@QAE@XZ)
};

class UiDropdown : public UIListBox {
public:
    UiBitmap normalBitmap;        // +0xa4..+0xd3
    UiBitmap hoverBitmap;         // +0xd4..+0x103
    UiBitmap pressedBitmap;       // +0x104..+0x133
    UiBitmap disabledBitmap;      // +0x134..+0x163
    unsigned int expanded : 1;    // +0x164 bit 0
    UiBounds collapsedBounds;     // +0x168..+0x17b
    UiBounds expandedBounds;      // +0x17c..+0x18f
    void *selectedItem;           // +0x190

    UiDropdown(
        const char *name,
        void *callback,
        const UiBitmap &normal,
        const UiBitmap &hover,
        const UiBitmap &pressed,
        const UiBitmap &disabled,
        const UiBounds &collapsedRect,
        const UiBounds &expandedRect,
        const UiPoint &cellSize,
        int listMode);
};

UiDropdown::UiDropdown(
    const char *name,
    void *callback,
    const UiBitmap &normal,
    const UiBitmap &hover,
    const UiBitmap &pressed,
    const UiBitmap &disabled,
    const UiBounds &collapsedRect,
    const UiBounds &expandedRect,
    const UiPoint &cellSize,
    int listMode)
    : UIListBox(name, callback, collapsedBounds, cellSize, listMode, 0, 0),
      normalBitmap(),
      hoverBitmap(),
      pressedBitmap(),
      disabledBitmap(),
      collapsedBounds(),
      expandedBounds() {
    primaryVtable = g_uiDropdownVtable;
    boundsVtable = g_uiDropdownBoundsVtable;
    normalBitmap = normal;
    hoverBitmap = hover;
    pressedBitmap = pressed;
    disabledBitmap = disabled;
    collapsedBounds.x = collapsedRect.x;
    collapsedBounds.y = collapsedRect.y;
    collapsedBounds.width = collapsedRect.width;
    collapsedBounds.height = collapsedRect.height;
    expandedBounds = expandedRect;
    expandedBounds.height = 5;
    expanded = 0;
    left = collapsedBounds.x;
    top = collapsedBounds.y;
    width = collapsedBounds.width;
    height = collapsedBounds.height;
    flags |= 0x100;
    selectedItem = 0;
}
