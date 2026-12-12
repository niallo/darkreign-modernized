// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1ad610, 0x1ad6e5) (213 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Queue provenance: provisional_sub_1ad610.
// Semantic identity: TiPanel::TiPanel(const char *, void *, const UiBounds &, int)
//
// Retail evidence:
// - Direct callers construct named framed panels (e.g. 0xde3a9, 0xe53fc, 0x1005e3, 0x100bbc,
//   0x101711) passing (name, parent, bounds, 0); the 4th stack parameter is unused in the body
//   but popped by ret 0x10.
// - Base constructor at RVA 0x1a0940 (TiContainer::TiContainer) initializes the 0x48-byte
//   container control subobject (EH unwind state 0 destroys it via RVA 0x102480).
// - Embedded UiBitmap member at +0x4c..+0x7b is default-constructed inline (EH states 1..2
//   unwind EditorString at +0x60 via 0x1a0820 and UiBitmap at +0x4c via 0xdce00).
// - Primary vtable at +0x00 is set to RVA 0x1b38a8 (_g_tiPanelVtable); secondary UiBounds
//   vtable at +0x10 is set to RVA 0x1b38a0 (_g_tiPanelBoundsVtable).
// - Copies bounds (x, y, width, height) into +0x14..+0x20 and sets panelFlags at +0x48 to
//   drawFrame=1, drawLayeredFrame=0, drawButtonFace=0.

extern "C" {
extern unsigned char g_paletteRemaps[];          // RVA 0x36a000 (bound: _g_paletteRemaps)
extern const char rectMethods[];             // RVA 0x1b2780 (bound: _menuBoundsTable)
extern const char g_uiBitmapVtable[];            // RVA 0x1b2788 (bound: _g_uiBitmapVtable)
extern const void *g_tiPanelBoundsVtable[];      // RVA 0x1b38a0 (bound: _g_tiPanelBoundsVtable)
extern const void *g_tiPanelVtable[];            // RVA 0x1b38a8 (bound: _g_tiPanelVtable)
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

    ~EditorString();                           // RVA 0x1a0820 (bound: ??1EditorString@@QAE@XZ)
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

    ~UiBitmap();                              // RVA 0xdce00 (bound: ??1UiBitmap@@QAE@XZ)
};

struct TiContainer {
    const void **primaryVtable;      // +0x00
    unsigned char baseFields[0x0c];  // +0x04..+0x0f
    const void **boundsVtable;       // +0x10
    int x;                           // +0x14
    int y;                           // +0x18
    int width;                       // +0x1c
    int height;                      // +0x20
    unsigned int controlFlags;       // +0x24
    unsigned char controlRest[0x20]; // +0x28..+0x47

    TiContainer(const char *name, void *parent); // RVA 0x1a0940 (bound: ??0TiContainer@@QAE@PBDPAX@Z)
    ~TiContainer();                              // RVA 0x102480 (bound: ??1TiContainer@@QAE@XZ)
};

class TiPanel : public TiContainer {
public:
    unsigned int drawFrame : 1;        // +0x48 bit 0
    unsigned int drawButtonFace : 1;   // +0x48 bit 1
    unsigned int drawLayeredFrame : 1; // +0x48 bit 2
    UiBitmap backgroundBitmap;         // +0x4c..+0x7b

    TiPanel(const char *name, void *parent, const UiBounds &bounds, int style);
};

TiPanel::TiPanel(const char *name, void *parent, const UiBounds &bounds, int)
    : TiContainer(name, parent), backgroundBitmap() {
    primaryVtable = g_tiPanelVtable;
    boundsVtable = g_tiPanelBoundsVtable;
    x = bounds.x;
    y = bounds.y;
    width = bounds.width;
    height = bounds.height;
    drawFrame = 1;
    drawLayeredFrame = 0;
    drawButtonFace = 0;
}
