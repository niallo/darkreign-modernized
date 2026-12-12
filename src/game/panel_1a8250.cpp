// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE span [0x1a8250, 0x1a8389)
// (262 B body [0x1a8250, 0x1a8356) + 51 B VC4.2 EH unwind funclets [0x1a8356, 0x1a8389)).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Queue provisional symbol: provisional_sub_1a8250.
// Semantic identity: TiDynamicText::TiDynamicText(const char *, void *, const UiBounds &,
//   DynamicTextUpdateFn, FontStyle *, int)
//
// Retail evidence:
// - Overloaded solid-background constructor of TiDynamicText (adjacent to the 7-arg
//   UiBitmap-backed constructor at RVA 0x1a8390 in src/ui_control_1a8390.cpp).
// - Primary vtable at +0x00 is set to _g_tiDynamicTextVtable (RVA 0x1b35c8; slot +0x20
//   is TiDynamicText::Draw at RVA 0x1a8500 in src/tidynamictext_draw.cpp).
// - Secondary UiBounds vtable at +0x10 is set to _g_tiDynamicTextBoundsVtable (RVA 0x1b35c0).
// - Base constructor Panel::Panel(const char *, void *) at RVA 0x19fa20 initializes the
//   0x48-byte Panel subobject (EH unwind state 0 destroys it via Panel::~Panel at RVA 0xe6100).
// - Embedded EditorString at +0x4c (EH state 1 -> ??1EditorString@@QAE@XZ at RVA 0x1a0820)
//   and embedded UiBitmap at +0x5c (EH states 2..3 -> EditorString dtor at +0x70 and
//   UiBitmap dtor at RVA 0xdce00).
// - Sets fillBackground = 1 (bit 0 of +0x8c) because no background UiBitmap is supplied.
// - Direct callers (e.g. RVA 0x10dfcd..0x10e687) construct TiDynamicText with 6 stack
//   arguments (ret 0x18).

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
    EditorString name;      // +0x14..+0x1f
    void *bitmap;           // +0x20
    unsigned int flag0 : 1; // +0x24 bit 0
    unsigned int flag1 : 1; // +0x24 bit 1
    UiPanelLink remap;      // +0x28..+0x2f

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
};

typedef void (__fastcall *DynamicTextUpdateFn)(EditorString *buffer);

struct Panel {
    const void **vtable;       // +0x00
    int listLinks[3];          // +0x04..+0x0f

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_0[8];
#endif
    UiBounds bounds;           // +0x10..+0x23
    int controlReserved24;     // +0x24
    void *parent;              // +0x28
    EditorString controlName;  // +0x2c..+0x37
    EditorString controlLabel; // +0x38..+0x43
    int controlReserved44;     // +0x44

    Panel(const char *name, void *parentControl);
    ~Panel();
};

class TiDynamicText : public Panel {
public:
    FontStyle *fontStyle;            // +0x48
    EditorString textBuffer;         // +0x4c..+0x57
    DynamicTextUpdateFn updateText;  // +0x58
    UiBitmap image;                  // +0x5c..+0x8b
    unsigned int fillBackground : 1; // +0x8c bit 0
    int alignment;                   // +0x90

    TiDynamicText(
        const char *name,
        void *parentControl,
        const UiBounds &rect,
        DynamicTextUpdateFn updateCallback,
        FontStyle *style,
        int textAlignment);
};

TiDynamicText::TiDynamicText(
    const char *name,
    void *parentControl,
    const UiBounds &rect,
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
    fillBackground = 1;
}
