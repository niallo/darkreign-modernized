// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1a5b90, 0x1a5cd1) (321 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Queue / existing bound symbol:
//   ??0UiStatusDialog@@QAE@PAXPAUUiPaletteSpec@@PAUEditorString@@@Z
//
// Identity, layout and caller evidence:
// - Called at 45 sites (e.g., 0x52593f, 0x56372a in MmAnet_QuerySessionPlayers) via __thiscall
//   with 3 stack arguments (ret 0xc): (void *fontStyle, UiPaletteSpec *paletteSpec,
//   EditorString *text). The first parameter is stored at +0x34 and dereferenced at +0x08
//   for the font index passed to Font_MeasureText (0x5a6b0) and g_bitmapFontSlots[fontIndex].height.
// - Inherits UiMenuWidget (+0x00..+0x27, composing UiListNode at +0x00..+0x0b and UiBounds at
//   +0x0c..+0x1f), then embeds EditorString text (+0x28..+0x33), FontStyle *font (+0x34),
//   UiPaletteSpec palette (+0x38..+0x3f), and highlightEnabled bitfield at +0x40 bit 0
//   (tested by vtable slot 2 Draw at 0x1a5d00 to select hover/selected highlight background colors).
// - Existing canonical bindings reused:
//   * _g_uiListNodeVtable          (0x1b2794)
//   * _menuBoundsTable             (0x1b2780)
//   * _g_uiMenuWidgetVtable        (0x1b2a48)
//   * _g_uiMenuWidgetBoundsVtable  (0x1b2a40)
//   * _g_paletteRemaps             (0x36a000)
//   * _g_singleByteText            (0x32bfe0)
//   * _g_bitmapFontSlots           (0x32bff0, +0x18 = 0x32c008 for .height)
//   * _g_fontAlternateInfo         (0x327730, +0x20 = 0x327750 for .height)
//   * @Font_MeasureText@8          (0x5a6b0)
//   * ??4EditorString@@QAE?AU0@ABU0@@Z (0x1a0380)
//   * ??1EditorString@@QAE@XZ      (0x1a0820)
//   * ??1UiListNode@@QAE@XZ        (0xe5f90)
//   * ??1UiMenuWidget@@QAE@XZ      (0xec4a0)
// - Unbound retail vtable targets installed by this constructor:
//   * _g_uiStatusDialogBoundsVtable (0x1b34e0, 2-slot bounds vtable: 0x59f940, 0x59f9b0)
//   * _g_uiStatusDialogVtable       (0x1b34e8, 9-slot primary vtable: 0x5a6560..0x54e3b0)
//
// Compiler-dependent behavior preserved:
// - Bitfield updates at +0x20 (UiMenuWidget) and +0x40 (UiStatusDialog) read-modify-write
//   unspecified high bits of newly constructed storage under VC4.2 (/GX, vc42-cxx-eh).

struct BitmapFontSlot {
    unsigned char header[24]; // +0x00..+0x17

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_24_0[4];
#endif
    int height;               // +0x18 (0x32bff0 + 0x18 = 0x32c008)
    #ifdef DR_PORT_LP64
    unsigned char rest[808 - 32];
#else
    unsigned char rest[800 - 28];
#endif
};

struct AlternateFontInfo {
    unsigned char header[32]; // +0x00..+0x1f

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_32_0[8];
#endif
    int height;               // +0x20 (0x327730 + 0x20 = 0x327750)
};

struct FontStyle {
    const unsigned char *paletteBase; // +0x00
    int paletteOffset;                // +0x04
    int fontIndex;                    // +0x08
};

extern "C" {
extern const void *g_uiListNodeVtable[];            // RVA 0x1b2794
extern const void *g_uiMenuWidgetVtable[];          // RVA 0x1b2a48
extern const void *g_uiMenuWidgetBoundsVtable[];    // RVA 0x1b2a40
extern const void *rectMethods[];               // RVA 0x1b2780
extern const void *g_uiStatusDialogBoundsVtable[];  // RVA 0x1b34e0 (unbound)
extern const void *g_uiStatusDialogVtable[];        // RVA 0x1b34e8 (unbound)
extern unsigned char g_paletteRemaps[];             // RVA 0x36a000
extern int g_singleByteText;                        // RVA 0x32bfe0
extern BitmapFontSlot g_bitmapFontSlots[];          // RVA 0x32bff0
extern AlternateFontInfo g_fontAlternateInfo;       // RVA 0x327730

int __fastcall Font_MeasureText(const char *text, int fontIndex); // RVA 0x5a6b0
}

struct EditorString {
    char *data;          // +0x00
    int length;          // +0x04
    int capacity;        // +0x08

    EditorString() {
        data = 0;
        capacity = 0;
        length = 0;
    }

    ~EditorString();                             // RVA 0x1a0820 (??1EditorString@@QAE@XZ)
    EditorString operator=(const EditorString &rhs); // RVA 0x1a0380 (??4EditorString@@QAE?AU0@ABU0@@Z)
    const char *c_str() const { return data; }
};

struct UiPaletteSpec {
    unsigned char *palette; // +0x00
    int size;               // +0x04

    UiPaletteSpec() {
        size = 0;
        palette = g_paletteRemaps;
    }
};

struct UiListNode {
    const void **vtable; // +0x00
    UiListNode *next;    // +0x04
    UiListNode *prev;    // +0x08

    UiListNode() {
        vtable = g_uiListNodeVtable;
        prev = 0;
        next = 0;
    }

    ~UiListNode();       // RVA 0xe5f90 (??1UiListNode@@QAE@XZ)
};

struct UiBounds {
    const void **vtable; // +0x00
    int x;               // +0x04
    int y;               // +0x08
    int width;           // +0x0c
    int height;          // +0x10

    UiBounds() {
        vtable = rectMethods;
    }
};

struct UiMenuWidget : public UiListNode, public UiBounds {
    unsigned int hovered : 1;  // +0x20 bit 0
    unsigned int selected : 1; // +0x20 bit 1
    unsigned int visible : 1;  // +0x20 bit 2
    int widgetReserved24;      // +0x24 (uninitialized; sizes UiMenuWidget to 0x28)

    UiMenuWidget() : UiListNode(), UiBounds() {
        UiListNode::vtable = g_uiMenuWidgetVtable;
        UiBounds::vtable = g_uiMenuWidgetBoundsVtable;
        hovered = 0;
        selected = 0;
        visible = 1;
    }

    ~UiMenuWidget();     // RVA 0xec4a0 (??1UiMenuWidget@@QAE@XZ)
};

struct UiStatusDialog : public UiMenuWidget {
    EditorString text;               // +0x28..+0x33
    FontStyle *font;                 // +0x34
    UiPaletteSpec palette;           // +0x38..+0x3f
    unsigned int highlightEnabled : 1; // +0x40 bit 0

    UiStatusDialog(void *fontStyle, UiPaletteSpec *paletteSpec, EditorString *label);
};

UiStatusDialog::UiStatusDialog(
    void *fontStyle,
    UiPaletteSpec *paletteSpec,
    EditorString *label)
    : UiMenuWidget(),
      text(),
      palette() {
    UiListNode::vtable = g_uiStatusDialogVtable;
    UiBounds::vtable = g_uiStatusDialogBoundsVtable;
    text = *label;
    font = reinterpret_cast<FontStyle *>(fontStyle);
    palette.palette = paletteSpec->palette;
    palette.size = paletteSpec->size;
    width = Font_MeasureText(text.c_str(), font->fontIndex);
    height = g_singleByteText
        ? g_bitmapFontSlots[font->fontIndex].height
        : g_fontAlternateInfo.height;
    highlightEnabled = 1;
}
