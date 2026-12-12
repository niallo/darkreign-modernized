// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1aec70, 0x1aed70) (256 bytes primary body;
// full VC4.2 /GX compiler section [0x1aec70, 0x1aeda6) = 310 bytes including EH unwind funclets).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Queue provenance: sub_1aec70 (lane DRAIN-fdfbeffc-1aec70).
// Semantic identity: TiBitmapListBox::TiBitmapListBox(
//   const char *, void *, const UiBitmap &, const UiBounds &, const UiPoint &, int)
// (UIListBox subclass adding a background UiBitmap at +0xa4..+0xd3; primary vtable 0x1b3980,
// secondary bounds vtable 0x1b3978; used for ChatRuleList, ChatSelectMapList, etc.).

extern "C" {
extern unsigned char g_paletteRemaps[];                 // RVA 0x36a000 (bound: _g_paletteRemaps)
extern const char rectMethods[];                    // RVA 0x1b2780 (bound: _menuBoundsTable)
extern const char g_uiBitmapVtable[];                   // RVA 0x1b2788 (bound: _g_uiBitmapVtable)
extern const void *g_tiBitmapListBoxBoundsVtable[];     // RVA 0x1b3978 (unbound .rdata)
extern const void *g_tiBitmapListBoxVtable[];           // RVA 0x1b3980 (unbound .rdata)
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

struct UiBounds {
    const char *vtable; // +0x00
    int x;              // +0x04
    int y;              // +0x08
    int width;          // +0x0c
    int height;         // +0x10

    UiBounds() {
        vtable = rectMethods;
    }
};

struct UiPoint {
    const char *vtable; // +0x00
    int x;              // +0x04
    int y;              // +0x08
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

    ~UiBitmap();                            // RVA 0xdce00 (bound: ??1UiBitmap@@QAE@XZ)
    UiBitmap operator=(const UiBitmap &rhs); // RVA 0xe5d40 (bound: ??4UiBitmap@@QAE?AU0@ABU0@@Z)
};

struct UIListBox {
    const void **primaryVtable;     // +0x00
    unsigned char baseFields[0x0c]; // +0x04..+0x0f
    const void **boundsVtable;      // +0x10
    unsigned char listFields[0x90]; // +0x14..+0xa3

    UIListBox(
        const char *name,
        void *callback,
        const UiBounds &bounds,
        const UiPoint &cellSize,
        int listMode,
        void *vScroll,
        void *hScroll); // RVA 0x1a0a40 (unbound)
    ~UIListBox();       // RVA 0x163ee0 (unbound)
};

class TiBitmapListBox : public UIListBox {
public:
    UiBitmap backgroundBitmap; // +0xa4..+0xd3

    TiBitmapListBox(
        const char *name,
        void *callback,
        const UiBitmap &background,
        const UiBounds &bounds,
        const UiPoint &cellSize,
        int listMode);
};

TiBitmapListBox::TiBitmapListBox(
    const char *name,
    void *callback,
    const UiBitmap &background,
    const UiBounds &bounds,
    const UiPoint &cellSize,
    int listMode)
    : UIListBox(name, callback, bounds, cellSize, listMode, 0, 0), backgroundBitmap() {
    primaryVtable = g_tiBitmapListBoxVtable;
    boundsVtable = g_tiBitmapListBoxBoundsVtable;
    backgroundBitmap = background;
}
