// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1a7950, 0x1a7a95) (325 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Semantic identity: TiStatic::TiStatic(...) — constructor for IfTactics static text/image control.
//
// Evidence:
// - Installs primary vtable 0x5b3098 (RVA 0x1b3098, slot 8 = 0x5a7ae0 = TiStatic::Draw)
//   at +0x00 and secondary UiBounds vtable 0x5b3090 (RVA 0x1b3090) at +0x10.
// - Direct callers at RVAs 0xdc22f ("BaseLineToolTip", "Default") and 0x10ecd4 ("InfoBox", "Info")
//   pass 7 arguments (__thiscall, ret 0x1c):
//   (const char *name, TiControl *parent, const UiBounds *bounds, const UiBitmap *image,
//    const char *label, FontStyle *fontStyle, int alignment).
// - Base TiControl (+0x00..+0x47) constructed via 0x19fa20 and unwound via 0xe6100.
// - Member EditorString text (+0x48..+0x53) default-constructed, assigned via 0x1a04f0
//   (??4EditorString@@QAE?AU0@PBD@Z), and unwound via 0x1a0820 (??1EditorString@@QAE@XZ).
// - Member UiBitmap image (+0x58..+0x87) default-constructed inline (UiBounds vtable 0x1b2780,
//   EditorString at +0x14, UiBitmap vtable 0x1b2788, UiPanelLink with g_paletteRemaps 0x36a000),
//   assigned via 0xe5d40 (UiBitmap::operator=), and unwound via 0xdce00 (UiBitmap::~UiBitmap).

extern "C" {
extern const char rectMethods[];         // RVA 0x1b2780 (_menuBoundsTable)
extern const void *g_uiBitmapVtable[];        // RVA 0x1b2788 (unbound .rdata vtable)
extern const void *g_tiStaticBoundsVtable[]; // RVA 0x1b3090 (unbound .rdata vtable)
extern const void *g_tiStaticVtable[];       // RVA 0x1b3098 (unbound .rdata vtable)
extern unsigned char g_paletteRemaps[];      // RVA 0x36a000 (_g_paletteRemaps, SLIB_DAT)
}

struct FontStyle {
    const unsigned char *paletteBase;
    int paletteOffset;
    int fontIndex;
};

struct EditorString {
    char *data;
    unsigned int capacity;
    unsigned int length;

    EditorString() {
        data = 0;
        length = 0;
        capacity = 0;
    }

    ~EditorString();                         // RVA 0x1a0820 (??1EditorString@@QAE@XZ)
    EditorString operator=(const char *str); // RVA 0x1a04f0 (??4EditorString@@QAE?AU0@PBD@Z)
};

struct UiBounds {
    const char *vtable;
    int x;
    int y;
    int width;
    int height;

    UiBounds() {
        vtable = rectMethods;
    }
};

struct UiPanelLink {
    unsigned char *paletteRemap;
    int remapState;

    UiPanelLink()
        : paletteRemap(g_paletteRemaps),
          remapState(0) {}
};

struct UiBitmap : public UiBounds {
    EditorString filename; // +0x14..+0x1f
    void *bitmap;          // +0x20
    unsigned int flag0 : 1;// +0x24 bit 0
    unsigned int flag1 : 1;// +0x24 bit 1
    UiPanelLink panelLink; // +0x28..+0x2f

    UiBitmap()
        : UiBounds(),
          filename(),
          panelLink() {
        vtable = reinterpret_cast<const char *>(g_uiBitmapVtable);
        bitmap = 0;
        height = 0;
        width = 0;
        y = 0;
        x = 0;
        flag1 = 0;
        flag0 = 0;
    }

    ~UiBitmap();                                // RVA 0xdce00 (unbound)
    UiBitmap operator=(const UiBitmap &other);   // RVA 0xe5d40 (unbound)
};

class TiControl;

class Panel {
public:
    const void **vtable;              // +0x00
    void *next;                       // +0x04
    void *children;                   // +0x08
    unsigned int node0c;              // +0x0c
    UiBounds bounds;                  // +0x10..+0x23
    unsigned int controlFlagLow : 14; // +0x24 bits 0..13
    unsigned int controlFlag14 : 1;   // +0x24 bit 14 (0x4000)
    unsigned int controlFlag15 : 1;   // +0x24 bit 15 (0x8000)
    unsigned int controlFlag16 : 1;   // +0x24 bit 16 (0x10000)

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_40_0[5];
#endif
    unsigned char controlRest[0x20];  // +0x28..+0x47

    Panel(const char *name, void *parent); // RVA 0x19fa20 (unbound)
    ~Panel();                                   // RVA 0xe6100 (unbound)
};

class TiStatic : public Panel {
public:
    EditorString text;               // +0x48..+0x53
    FontStyle *fontStyle;            // +0x54
    UiBitmap image;                   // +0x58..+0x87
    unsigned int fillBackground : 1; // +0x88 bit 0
    int alignment;                   // +0x8c

    TiStatic(
        const char *name,
        TiControl *parent,
        const UiBounds *rect,
        const UiBitmap *srcImage,
        const char *label,
        FontStyle *style,
        int textAlign);
};

TiStatic::TiStatic(
    const char *name,
    TiControl *parent,
    const UiBounds *rect,
    const UiBitmap *srcImage,
    const char *label,
    FontStyle *style,
    int textAlign)
    : Panel(name, parent),
      text(),
      image() {
    vtable = g_tiStaticVtable;
    bounds.vtable = reinterpret_cast<const char *>(g_tiStaticBoundsVtable);
    bounds.x = rect->x;
    bounds.y = rect->y;
    bounds.width = rect->width;
    bounds.height = rect->height;
    image = *srcImage;
    text = label;
    fontStyle = style;
    alignment = textAlign;
    controlFlag14 = 0;
    controlFlag16 = 0;
    fillBackground = 0;
}
