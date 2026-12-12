// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE span [0x1a8390, 0x1a84ad) (285 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Semantic identity: TiDynamicText::TiDynamicText(const char *, void *, const UiBounds &,
//   const UiBitmap &, DynamicTextUpdateFn, FontStyle *, int)
//
// Retail evidence:
// - Primary vtable at +0x00 is set to RVA 0x1b35c8 (slot +0x20 is TiDynamicText::Draw
//   at RVA 0x1a8500, recovered in src/tidynamictext_draw.cpp).
// - Secondary UiBounds vtable at +0x10 is set to RVA 0x1b35c0.
// - Base constructor at RVA 0x19fa20 initializes the 0x48-byte TiControl subobject
//   (EH unwind state 0 destroys it via RVA 0xe6100).
// - Direct callers (e.g. RVA 0xdede0 "TerrainName", RVA 0xf01fa "ScenarioName") construct
//   TiDynamicText with 7 stack arguments (ret 0x1c).
// - Embedded EditorString at +0x4c (EH state 1 -> ??1EditorString@@QAE@XZ at RVA 0x1a0820)
//   and embedded UiBitmap at +0x5c (EH states 2..3 -> EditorString dtor at +0x70 and
//   UiBitmap dtor at RVA 0xdce00; assigned via UiBitmap::operator= at RVA 0xe5d40 which
//   returns UiBitmap by value, destroyed via EH state 4 unwind funclet at RVA 0x1a84ad).

extern "C" {
extern const char rectMethods[];
extern const char g_uiBitmapVtable[];
extern const void *g_tiDynamicTextVtable[];
extern const char g_tiDynamicTextBoundsVtable[];
extern unsigned char g_paletteRemaps[];
}

struct FontStyle;

struct EditorString {
    char *data;
    unsigned int capacity;
    unsigned int length;

    EditorString() {
        data = 0;
        length = 0;
        capacity = 0;
    }

    ~EditorString();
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

    UiPanelLink() {
        remapState = 0;
        paletteRemap = g_paletteRemaps;
    }
};

struct UiBitmap : public UiBounds {
    EditorString name;    // +0x14..+0x1f
    void *bitmap;         // +0x20
    unsigned int flag0 : 1; // +0x24 bit 0
    unsigned int flag1 : 1; // +0x24 bit 1
    UiPanelLink remap;    // +0x28..+0x2f

    UiBitmap() : UiBounds(), name(), remap() {
        vtable = g_uiBitmapVtable;
        bitmap = 0;
        height = 0;
        width = 0;
        y = 0;
        x = 0;
        flag1 = 0;
        flag0 = 0;
    }

    ~UiBitmap();
    UiBitmap operator=(const UiBitmap &other);
};

typedef void (__fastcall *DynamicTextUpdateFn)(EditorString *buffer);

struct Panel {
    const void **vtable;        // +0x00
    int listLinks[3];           // +0x04..+0x0f

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_0[8];
#endif
    UiBounds bounds;            // +0x10..+0x23
    int controlReserved24;      // +0x24
    void *parent;               // +0x28
    EditorString controlName;   // +0x2c..+0x37
    EditorString controlLabel;  // +0x38..+0x43
    int controlReserved44;      // +0x44

    Panel(const char *name, void *parentControl);
    ~Panel();
};

class TiDynamicText : public Panel {
public:
    FontStyle *fontStyle;           // +0x48
    EditorString textBuffer;        // +0x4c..+0x57
    DynamicTextUpdateFn updateText; // +0x58
    UiBitmap image;                  // +0x5c..+0x8b
    unsigned int fillBackground : 1; // +0x8c bit 0
    int alignment;                  // +0x90

    TiDynamicText(
        const char *name,
        void *parentControl,
        const UiBounds &rect,
        const UiBitmap &srcImage,
        DynamicTextUpdateFn updateCallback,
        FontStyle *style,
        int textAlignment);
};

TiDynamicText::TiDynamicText(
    const char *name,
    void *parentControl,
    const UiBounds &rect,
    const UiBitmap &srcImage,
    DynamicTextUpdateFn updateCallback,
    FontStyle *style,
    int textAlignment)
    : Panel(name, parentControl),
      textBuffer(),
      image() {
    vtable = g_tiDynamicTextVtable;
    bounds.vtable = g_tiDynamicTextBoundsVtable;
    bounds.x = rect.x;
    bounds.y = rect.y;
    bounds.width = rect.width;
    bounds.height = rect.height;
    updateText = updateCallback;
    fontStyle = style;
    alignment = textAlignment;
    fillBackground = 0;
    image = srcImage;
}
