// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1a6120, 0x1a63f2) (722 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Provisional queue symbol: sub_1a6120.
// Semantic symbol: UiBitmapListItem::UiBitmapListItem(...) (provisional semantic class name;
// no RTTI or original source symbol is present in the retail span).
//
// Identity, layout and caller evidence:
// - Direct callers at RVAs 0xe1ddb, 0x104c00, 0x1051d3, 0x105a03, 0x106293, 0x106d73, 0x10fa90
//   invoke 0x1a6120 via __thiscall (ECX = this, 5 stack arguments, ret 0x14), passing four
//   UiBitmap references and one EditorPoint size reference.
// - Virtual draw method at 0x1a64e0 (vtable 0x1b3548 slot 2) selects among the four 0x30-byte
//   UiBitmap members at +0x28, +0x58, +0x88, and +0xb8 based on widget flags (+0x20) and draw
//   state flags, while vtable slot 1 (0x1a64a0) invokes vtable+0x08 on all four UiBitmap members.
// - Existing canonical data bindings reused:
//   * _g_uiListNodeVtable          (0x1b2794)
//   * _menuBoundsTable             (0x1b2780)
//   * _g_uiMenuWidgetBoundsVtable  (0x1b2a40)
//   * _g_uiMenuWidgetVtable        (0x1b2a48)
//   * _editMemberTable             (0x1b26a8)
//   * _g_paletteRemaps             (0x36a000)
//   * ??1EditorString@@QAE@XZ      (0x1a0820)
// - Unbound retail targets referenced by this constructor and its VC4.2 EH unwind map (0x1c0298):
//   * _g_uiBitmapVtable                (0x1b2788, 3-slot vtable; not the string "0nZ")
//   * _g_uiBitmapListItemBoundsVtable  (0x1b3540, 2-slot bounds vtable)
//   * _g_uiBitmapListItemVtable        (0x1b3548, 11-slot primary vtable; not the string "PfZ")
//   * UiBitmap::operator=              (0xe5d40, value-returning assignment with hidden sret)
//   * UiBitmap::~UiBitmap              (0xdce00, destroys EditorString at +0x14)
//   * UiListNode::~UiListNode          (0xe5f90, restores _g_uiListNodeVtable)
//   * UiMenuWidget::~UiMenuWidget      (0xec4a0, base destructor unwind target)
//
// Compiler-dependent behavior preserved:
// - Bitfield flag updates in UiMenuWidget (+0x20) and UiBitmap (+0x24) read-modify-write
//   unspecified high bits of newly constructed storage, matching VC4.2's bitfield lowering.

extern "C" {
extern const void *g_uiListNodeVtable[];          // RVA 0x1b2794
extern const void *g_uiMenuWidgetVtable[];        // RVA 0x1b2a48
extern const void *g_uiMenuWidgetBoundsVtable[];  // RVA 0x1b2a40
extern const void *rectMethods[];             // RVA 0x1b2780
extern const void *pointDispatch[];             // RVA 0x1b26a8
extern unsigned char g_paletteRemaps[];           // RVA 0x36a000
extern const void *g_uiBitmapVtable[];            // RVA 0x1b2788 (unbound)
extern const void *g_uiBitmapListItemBoundsVtable[]; // RVA 0x1b3540 (unbound)
extern const void *g_uiBitmapListItemVtable[];    // RVA 0x1b3548 (unbound)
}

struct EditorPoint {
    const void **vtable; // +0x00 (_editMemberTable at 0x1b26a8)
    int x;               // +0x04
    int y;               // +0x08

    EditorPoint() : vtable(pointDispatch) {}
};

struct UiBounds : public EditorPoint {
    int width;           // +0x0c
    int height;          // +0x10

    UiBounds() : EditorPoint() {
        vtable = rectMethods;
    }
};

struct EditorString {
    char *data;          // +0x00
    int length;          // +0x04
    int capacity;        // +0x08

    EditorString() {
        data = 0;
        capacity = 0;
        length = 0;
    }
    ~EditorString();     // Existing binding: ??1EditorString@@QAE@XZ (RVA 0x1a0820)
};

struct UiPanelLink {
    unsigned char *paletteRemap; // +0x00 (_g_paletteRemaps at 0x36a000)
    int remapState;              // +0x04

    UiPanelLink() {
        remapState = 0;
        paletteRemap = g_paletteRemaps;
    }
};

struct UiBitmap : public UiBounds {
    EditorString filename;       // +0x14..+0x1f
    int surfaceHandle;           // +0x20

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_36_0[4];
#endif
    unsigned int flag0 : 1;      // +0x24 bit 0
    unsigned int flag1 : 1;      // +0x24 bit 1

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_40_1[4];
#endif
    UiPanelLink panelLink;       // +0x28..+0x2f

    UiBitmap() : UiBounds(), filename(), panelLink() {
        vtable = g_uiBitmapVtable;
        surfaceHandle = 0;
        height = 0;
        width = 0;
        y = 0;
        x = 0;
        flag1 = 0;
        flag0 = 0;
    }

    ~UiBitmap();                                // RVA 0xdce00 (unbound)
    UiBitmap operator=(const UiBitmap &rhs);    // RVA 0xe5d40 (unbound)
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

    ~UiListNode();       // RVA 0xe5f90 (unbound)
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

    ~UiMenuWidget();     // RVA 0xec4a0 (unbound)
};

struct UiBitmapListItem : public UiMenuWidget {
    UiBitmap normalBitmap;   // +0x28..+0x57
    UiBitmap hoverBitmap;    // +0x58..+0x87
    UiBitmap selectedBitmap; // +0x88..+0xb7
    UiBitmap disabledBitmap; // +0xb8..+0xe7

    UiBitmapListItem(
        const UiBitmap &normalState,
        const UiBitmap &hoverState,
        const UiBitmap &selectedState,
        const UiBitmap &disabledState,
        const EditorPoint &size);
};

UiBitmapListItem::UiBitmapListItem(
    const UiBitmap &normalState,
    const UiBitmap &hoverState,
    const UiBitmap &selectedState,
    const UiBitmap &disabledState,
    const EditorPoint &size)
    : UiMenuWidget(),
      normalBitmap(),
      hoverBitmap(),
      selectedBitmap(),
      disabledBitmap() {
    UiListNode::vtable = g_uiBitmapListItemVtable;
    UiBounds::vtable = g_uiBitmapListItemBoundsVtable;
    UiBounds::x = 0;
    UiBounds::y = 0;
    UiBounds::width = size.x;
    UiBounds::height = size.y;
    normalBitmap = normalState;
    hoverBitmap = hoverState;
    selectedBitmap = selectedState;
    disabledBitmap = disabledState;
}
