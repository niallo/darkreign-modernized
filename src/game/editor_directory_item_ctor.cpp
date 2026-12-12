// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1a5a30, 0x1a5b61) (305 bytes body;
// 350 bytes full COFF .text including VC4.2 EH unwind funclets [0x1a5a30, 0x1a5b8e)).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Symbol: ??0EditorDirectoryItem@@QAE@PAXABUEditorString@@@Z
//
// Identity, layout and caller evidence:
// - Direct callers (30 sites across editor/menu code, e.g. 0xdb584 in
//   src/editor_directory.cpp, 0xf4d0e, 0xfe452, 0x1a5e3b) allocate 0x44 bytes
//   and invoke 0x1a5a30 via __thiscall (ECX = this, 2 stack args, ret 0x8),
//   passing a FontStyle* (typed void* in the existing binding) and const EditorString&.
// - Existing canonical data/code bindings reused:
//   * _g_uiListNodeVtable          (0x1b2794)
//   * _menuBoundsTable             (0x1b2780)
//   * _g_uiMenuWidgetBoundsVtable  (0x1b2a40)
//   * _g_uiMenuWidgetVtable        (0x1b2a48)
//   * _g_paletteRemaps             (0x36a000)
//   * _g_singleByteText            (0x32bfe0)
//   * _g_bitmapFontSlots           (0x32bff0, +0x18 = 0x32c008)
//   * _g_fontAlternateInfo         (0x327730, +0x20 = 0x327750)
//   * ??4EditorString@@QAE?AU0@ABU0@@Z (0x1a0380)
//   * ??1EditorString@@QAE@XZ      (0x1a0820)
//   * ??1UiListNode@@QAE@XZ        (0xe5f90, EH state 0 unwind target)
//   * ??1UiMenuWidget@@QAE@XZ      (0xec4a0, EH state 1 unwind target)
//   * ___CxxFrameHandler           (0x195e78)
//   * @Font_MeasureText@8          (0x5a6b0)
// - Unbound retail targets referenced by this constructor:
//   * _g_uiStatusDialogBoundsVtable (0x1b34e0, 2-slot bounds vtable)
//   * _g_uiStatusDialogVtable       (0x1b34e8, 9-slot primary vtable; not string "`eZ")
// - Associated VC4.2 EH .xdata$x FuncInfo at RVA 0x1c01c8 (magic 0x19930520,
//   4 unwind states at 0x1c01e8).
//
// Compiler-dependent behavior preserved:
// - Bitfield flag updates in UiMenuWidget (+0x20) and EditorDirectoryItem (+0x40)
//   read-modify-write unspecified high bits of newly constructed storage,
//   matching VC4.2's bitfield lowering.

struct FontStyle {
    const unsigned char *paletteBase; // +0x00
    int paletteOffset;                // +0x04
    int fontIndex;                    // +0x08
};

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

extern "C" {
extern const void *g_uiListNodeVtable[];                // RVA 0x1b2794
extern const void *g_uiMenuWidgetVtable[];              // RVA 0x1b2a48
extern const void *g_uiMenuWidgetBoundsVtable[];        // RVA 0x1b2a40
extern const void *rectMethods[];                   // RVA 0x1b2780
extern unsigned char g_paletteRemaps[];                 // RVA 0x36a000
extern int g_singleByteText;                            // RVA 0x32bfe0
extern BitmapFontSlot g_bitmapFontSlots[];              // RVA 0x32bff0
extern AlternateFontInfo g_fontAlternateInfo;           // RVA 0x327730
extern const void *g_uiStatusDialogBoundsVtable[]; // RVA 0x1b34e0 (unbound)
extern const void *g_uiStatusDialogVtable[];       // RVA 0x1b34e8 (unbound)

int __fastcall Font_MeasureText(const unsigned char *text, int fontIndex);
}

struct UiBounds {
    const char *vtable;  // +0x00 (_menuBoundsTable at 0x1b2780)
    int x;               // +0x04
    int y;               // +0x08
    int width;           // +0x0c
    int height;          // +0x10

    UiBounds() : vtable(reinterpret_cast<const char *>(rectMethods)) {}
};

struct EditorString {
    char *text;            // +0x00
    unsigned int capacity; // +0x04
    unsigned int length;   // +0x08

    EditorString() {
        text = 0;
        length = 0;
        capacity = 0;
    }
    const char *c_str() const {
        return text;
    }
    ~EditorString();                                  // RVA 0x1a0820
    EditorString operator=(const EditorString &other); // RVA 0x1a0380
};

struct UiPanelLink {
    unsigned char *paletteRemap; // +0x00 (_g_paletteRemaps at 0x36a000)
    int remapState;              // +0x04

    UiPanelLink() {
        remapState = 0;
        paletteRemap = g_paletteRemaps;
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

    ~UiListNode();       // RVA 0xe5f90
};

struct UiMenuWidget : public UiListNode, public UiBounds {
    unsigned int hovered : 1;  // +0x20 bit 0
    unsigned int selected : 1; // +0x20 bit 1
    unsigned int visible : 1;  // +0x20 bit 2
    int widgetReserved24;      // +0x24 (uninitialized; sizes UiMenuWidget to 0x28)

    UiMenuWidget() : UiListNode(), UiBounds() {
        UiListNode::vtable = g_uiMenuWidgetVtable;
        UiBounds::vtable = reinterpret_cast<const char *>(g_uiMenuWidgetBoundsVtable);
        hovered = 0;
        selected = 0;
        visible = 1;
    }

    ~UiMenuWidget();     // RVA 0xec4a0
};

struct EditorDirectoryItem : public UiMenuWidget {
    EditorString label;      // +0x28..+0x33
    FontStyle *fontStyle;    // +0x34
    UiPanelLink panelLink;   // +0x38..+0x3f
    unsigned int active : 1; // +0x40 bit 0

    EditorDirectoryItem(void *fontStyleParam, const EditorString &labelText);
};

EditorDirectoryItem::EditorDirectoryItem(
    void *fontStyleParam,
    const EditorString &labelText)
    : UiMenuWidget(),
      label(),
      panelLink() {
    UiListNode::vtable = g_uiStatusDialogVtable;
    UiBounds::vtable = reinterpret_cast<const char *>(g_uiStatusDialogBoundsVtable);
    label = labelText;
    fontStyle = static_cast<FontStyle *>(fontStyleParam);
    UiBounds::width = Font_MeasureText(
        reinterpret_cast<const unsigned char *>(label.c_str()),
        fontStyle->fontIndex);
    if (g_singleByteText) {
        UiBounds::height = g_bitmapFontSlots[fontStyle->fontIndex].height;
    } else {
        UiBounds::height = g_fontAlternateInfo.height;
    }
    active = 1;
}
