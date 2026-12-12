// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1ad7f0, 0x1ada0d) (541 bytes body)
// and VC4.2 /GX EH unwind tail [0x1ada0d, 0x1ada53) (70 bytes; 611 bytes total).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Queue provenance: provisional_sub_1ad7f0.
// Semantic identity: UiPopupWindow::UiPopupWindow(const char *, void *, const UiPoint &, int, const char *)
//
// Retail evidence:
// - Direct callers (e.g. 0xe5215, 0xf3e3d, 0xf424b, 0xf4eb1, 0xf5e4e, 0xf6d17, 0x10417a,
//   0x1202eb) construct titled popup windows passing (name, parentControl, size, popupState,
//   titleText) with 5 stack arguments (ret 0x14).
// - Inlines TiPanel::TiPanel(const char *, void *, const UiBounds &, int) (standalone copy at
//   RVA 0x1ad610): calls TiContainer::TiContainer (RVA 0x1a0940, EH state 0 unwinds via
//   ??1TiContainer@@QAE@XZ at RVA 0x102480), default-constructs embedded UiBitmap at +0x4c..+0x7b
//   (EH states 1..2 unwind EditorString at +0x60 via 0x1a0820 and UiBitmap at +0x4c via 0xdce00),
//   installs TiPanel vtables (_g_tiPanelVtable at 0x1b38a8, _g_tiPanelBoundsVtable at 0x1b38a0),
//   copies temporary UiBounds fields, and initializes panelFlags (+0x48) to drawFrame=1,
//   drawLayeredFrame=0, drawButtonFace=0 (EH state 3 unwinds via ??1TiPanel@@QAE@XZ at 0x102410).
// - Default-constructs embedded EditorString title at +0x80 (EH state 4 unwinds via 0x1a0820)
//   and two embedded UiPoint members at +0x8c and +0x98 (vtable _editMemberTable at 0x1b26a8).
// - Installs UiPopupWindow primary vtable at +0x00 (RVA 0x1b38f0) and secondary UiBounds vtable
//   at +0x10 (RVA 0x1b38e8), centers bounds on 640x440 (320 - width/2, 220 - height/2), assigns
//   title via EditorString::operator=(const char *) at RVA 0x1a04f0 (destroying the by-value
//   return temporary via cleanup funclet at 0x1ada0d), stores popupState at +0x7c, sets
//   drawButtonFace=1 at +0x48 bit 1, computes contentBottomRight = (x + width - 12, y + height - 12),
//   zeroes 5 child slots (+0xa4..+0xb7), sets flag 0x40000 at +0x24, saves g_uiManager
//   (RVA 0x2124fc) modal state via vtable slot +0x94 into +0xb8, and resets it to 0 via slot +0x90.

extern "C" {
extern unsigned char g_paletteRemaps[];            // RVA 0x36a000 (bound: _g_paletteRemaps)
extern const void *pointDispatch[];              // RVA 0x1b26a8 (bound: _editMemberTable)
extern const char rectMethods[];               // RVA 0x1b2780 (bound: _menuBoundsTable)
extern const char g_uiBitmapVtable[];              // RVA 0x1b2788 (bound: _g_uiBitmapVtable)
extern const void *g_tiPanelBoundsVtable[];        // RVA 0x1b38a0 (bound: _g_tiPanelBoundsVtable)
extern const void *g_tiPanelVtable[];              // RVA 0x1b38a8 (bound: _g_tiPanelVtable)
extern const void *g_uiPopupWindowBoundsVtable[];  // RVA 0x1b38e8 (bound: _g_uiPopupWindowBoundsVtable)
extern const void *g_uiPopupWindowVtable[];        // RVA 0x1b38f0 (bound: _g_uiPopupWindowVtable)
}

struct EditorString {
    char *data;            // +0x00
    unsigned int capacity; // +0x04
    unsigned int length;   // +0x08

    EditorString() {
        data = 0;
        length = 0;
        capacity = 0;
    }

    ~EditorString();                          // RVA 0x1a0820 (bound: ??1EditorString@@QAE@XZ)
    EditorString operator=(const char *text); // RVA 0x1a04f0 (bound: ??4EditorString@@QAE?AU0@PBD@Z)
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
    const void **vtable; // +0x00
    int x;               // +0x04
    int y;               // +0x08

    UiPoint() : vtable(pointDispatch) {}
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

    ~UiBitmap(); // RVA 0xdce00 (bound: ??1UiBitmap@@QAE@XZ)
};

class UiManager {
public:
    virtual void VSlot00();
    virtual void VSlot04();
    virtual void VSlot08();
    virtual void VSlot0C();
    virtual void VSlot10();
    virtual void VSlot14();
    virtual void VSlot18();
    virtual void VSlot1C();
    virtual void VSlot20();
    virtual void VSlot24();
    virtual void VSlot28();
    virtual void VSlot2C();
    virtual void VSlot30();
    virtual void VSlot34();
    virtual void VSlot38();
    virtual void VSlot3C();
    virtual void VSlot40();
    virtual void VSlot44();
    virtual void VSlot48();
    virtual void VSlot4C();
    virtual void VSlot50();
    virtual void VSlot54();
    virtual void VSlot58();
    virtual void VSlot5C();
    virtual void VSlot60();
    virtual void VSlot64();
    virtual void VSlot68();
    virtual void VSlot6C();
    virtual void VSlot70();
    virtual void VSlot74();
    virtual void VSlot78();
    virtual void VSlot7C();
    virtual void VSlot80();
    virtual void VSlot84();
    virtual void SetTooltipText(const char *text); // +0x88
    virtual void VSlot8C();                        // +0x8C
    virtual void SetModalState(int state);         // +0x90
    virtual int GetModalState();                   // +0x94
};

extern "C" {
extern UiManager *g_uiManager; // RVA 0x2124fc (bound: _g_uiManager)
}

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

    TiPanel(const char *name, void *parent, const UiBounds &bounds, int)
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

    ~TiPanel(); // RVA 0x102410 (bound: ??1TiPanel@@QAE@XZ)
};

class UiPopupWindow : public TiPanel {
public:
    int popupState;             // +0x7c
    EditorString title;         // +0x80..+0x8b
    UiPoint anchorPoint;        // +0x8c..+0x97
    UiPoint contentBottomRight; // +0x98..+0xa3
    void *childSlots[5];        // +0xa4..+0xb7
    int savedUiState;           // +0xb8

    UiPopupWindow(const char *name,
                  void *parentControl,
                  const UiPoint &size,
                  int state,
                  const char *titleText);
};

UiPopupWindow::UiPopupWindow(const char *name,
                             void *parentControl,
                             const UiPoint &size,
                             int state,
                             const char *titleText)
    : TiPanel(name, parentControl, UiBounds(), 0),
      title(),
      anchorPoint(),
      contentBottomRight()
{
    primaryVtable = g_uiPopupWindowVtable;
    boundsVtable = g_uiPopupWindowBoundsVtable;
    width = size.x;
    height = size.y;
    x = 320 - width / 2;
    y = 220 - height / 2;
    title = titleText;
    popupState = state;
    drawButtonFace = 1;
    contentBottomRight.x = x + width - 12;
    contentBottomRight.y = y + height - 12;
    for (int i = 0; i < 5; ++i) {
        childSlots[i] = 0;
    }
    controlFlags |= 0x40000;
    savedUiState = g_uiManager->GetModalState();
    g_uiManager->SetModalState(0);
}
