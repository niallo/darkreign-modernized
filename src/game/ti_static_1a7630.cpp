// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1a7630, 0x1a7755) (293 bytes;
// full VC4.2 /GX section with EH funclets [0x1a7630, 0x1a7790), 352 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Provisional symbol: provisional_sub_1a7630
// Semantic identity: TiStatic::TiStatic(const char *, void *, const UiBounds &, const char *, FontStyle *, int)
// (primary vtable 0x1b3098 contains TiStatic::Draw at entry 8, RVA 0x1a7ae0).

extern "C" {
extern unsigned char g_paletteRemaps[];          // RVA 0x36a000 (bound: _g_paletteRemaps)
extern const char rectMethods[];             // RVA 0x1b2780 (bound: _menuBoundsTable)
extern const char g_uiBitmapVtable[];            // RVA 0x1b2788 (bound: _g_uiBitmapVtable)
extern const void *g_tiStaticBoundsVtable[];     // RVA 0x1b3090 (bound: _g_tiStaticBoundsVtable)
extern const void *g_tiStaticVtable[];           // RVA 0x1b3098 (bound: _g_tiStaticVtable)
}

struct FontStyle {
    const unsigned char *paletteBase; // +0x00
    int paletteOffset;                // +0x04
    int fontIndex;                    // +0x08
};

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
    EditorString operator=(const char *text);  // RVA 0x1a04f0 (claimed: ??4EditorString@@QAE?AU0@PBD@Z)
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
        bitmap = 0;
        height = 0;
        width = 0;
        y = 0;
        x = 0;
        vtable = g_uiBitmapVtable;
        flag1 = 0;
        flag0 = 0;
    }

    ~UiBitmap(); // RVA 0xdce00 (bound: ??1UiBitmap@@QAE@XZ)
};

struct Panel {
    const void **primaryVtable;       // +0x00
    unsigned char baseFields[0x0c];   // +0x04..+0x0f

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_0[8];
#endif
    const void **boundsVtable;        // +0x10
    int x;                            // +0x14
    int y;                            // +0x18
    int width;                        // +0x1c
    int height;                       // +0x20
    unsigned int controlFlagLow : 14; // +0x24 bits 0..13
    unsigned int controlFlag14 : 1;   // +0x24 bit 14 (0x4000)
    unsigned int controlFlag15 : 1;   // +0x24 bit 15 (0x8000)
    unsigned int controlFlag16 : 1;   // +0x24 bit 16 (0x10000)

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_40_1[5];
#endif
    unsigned char controlRest[0x20];  // +0x28..+0x47

    Panel(const char *name, void *parent); // RVA 0x19fa20 (bound: ??0Panel@@QAE@PBDPAX@Z)
    ~Panel();                              // RVA 0xe6100 (bound: ??1Panel@@QAE@XZ)
};

class TiStatic : public Panel {
public:
    EditorString text;               // +0x48..+0x53
    FontStyle *fontStyle;            // +0x54
    UiBitmap image;                  // +0x58..+0x87
    unsigned int fillBackground : 1; // +0x88 bit 0
    int alignment;                   // +0x8c

    TiStatic(
        const char *name,
        void *parent,
        const UiBounds &bounds,
        const char *label,
        FontStyle *style,
        int textAlign);
};

TiStatic::TiStatic(
    const char *name,
    void *parent,
    const UiBounds &bounds,
    const char *label,
    FontStyle *style,
    int textAlign)
    : Panel(name, parent), text(), image() {
    primaryVtable = g_tiStaticVtable;
    boundsVtable = g_tiStaticBoundsVtable;
    x = bounds.x;
    y = bounds.y;
    width = bounds.width;
    height = bounds.height;
    text = label;
    fontStyle = style;
    alignment = textAlign;
    controlFlag14 = 0;
    controlFlag16 = 0;
    fillBackground = 0;
}
