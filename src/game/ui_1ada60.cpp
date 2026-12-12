// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE span [0x1ada60, 0x1adbca) (362 bytes).
// Queue symbol: sub_1ada60 (profile: vc42-writable-literals-eh).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Semantic identity: UiPopupWindow::UiPopupWindow(const char *, void *,
//   const UiPoint &, const UiBitmap &)
//
// Retail evidence:
// - Direct callers pass popup names such as "PopError" (0x120664, 0x120e74, 0x121565),
//   "PopYesNo" (0x121cb3), "ChatCheckingSync" (0x1347a8), "ActiveNetConnecting" (0x15c2ac),
//   and "ModemConnecting" (0x16ba5e) with 4 stack arguments (ret 0x10).
// - Calls base UiBitmapWindow constructor at RVA 0x1ad4d0 passing a temporary UiBounds()
//   (vtable _menuBoundsTable at RVA 0x1b2780); EH state 0 unwinds via base destructor at
//   RVA 0x102410.
// - Default-constructs embedded EditorString title at +0x80 (EH state 1 unwinds via
//   ??1EditorString@@QAE@XZ at RVA 0x1a0820) and two embedded UiPoint members at +0x8c
//   and +0x98 (vtable _editMemberTable at RVA 0x1b26a8).
// - Installs primary vtable at +0x00 (RVA 0x1b38f0; slot +0x00 is destructor 0x1ae1c0,
//   slot +0x1c is 0x1adfb0 referencing "PopupTitle") and secondary UiBounds vtable at
//   +0x10 (RVA 0x1b38e8).
// - Centers the popup window on a 640x440 origin (320 - width/2, 220 - height/2),
//   clears title via EditorString::operator=(const char *) at RVA 0x1a04f0, sets
//   contentBottomRight to (x + width - 12, y + height - 12), clears state (+0x7c) and
//   5 child slots (+0xa4..+0xb7), sets flag 0x40000 at +0x24, saves g_uiManager
//   (RVA 0x2124fc) state via vtable slot +0x94 into +0xb8, and resets it to 0 via
//   vtable slot +0x90 (matching destructor 0x1ae1c0 which restores +0xb8 via +0x90).
// - Class, base-class, and unobserved parameter/field names remain provisional.

extern "C" {
extern const char rectMethods[];               // RVA 0x1b2780
extern const void *pointDispatch[];              // RVA 0x1b26a8
extern const void *g_uiPopupWindowVtable[];        // RVA 0x1b38f0
extern const char g_uiPopupWindowBoundsVtable[];   // RVA 0x1b38e8
}

struct EditorString {
    char *data;
    unsigned int capacity;
    unsigned int length;

    EditorString() {
        data = 0;
        length = 0;
        capacity = 0;
    }

    ~EditorString(); // Existing binding: ??1EditorString@@QAE@XZ (RVA 0x1a0820)
    EditorString operator=(const char *text); // Existing binding: ??4EditorString@@QAE?AU0@PBD@Z (RVA 0x1a04f0)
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

struct UiPoint {
    const void **vtable;
    int x;
    int y;

    UiPoint() : vtable(pointDispatch) {}
};

struct UiBitmap;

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
extern UiManager *g_uiManager; // RVA 0x2124fc
}

struct TiPanel {
    const void **vtable;        // +0x00
    int listLinks[3];           // +0x04..+0x0f
    UiBounds bounds;            // +0x10..+0x23
    unsigned int flags;         // +0x24
    unsigned char baseRest[0x7c - 0x28]; // +0x28..+0x7b

    TiPanel(const char *name,
            void *parentControl,
            const UiBounds &rect,
            const UiBitmap &background); // RVA 0x1ad4d0
    ~TiPanel();                          // RVA 0x102410
};

class UiPopupWindow : public TiPanel {
public:
    int popupState;                 // +0x7c
    EditorString title;             // +0x80..+0x8b
    UiPoint anchorPoint;            // +0x8c..+0x97
    UiPoint contentBottomRight;     // +0x98..+0xa3
    void *childSlots[5];            // +0xa4..+0xb7
    int savedUiState;               // +0xb8

    UiPopupWindow(const char *name,
                  void *parentControl,
                  const UiPoint &size,
                  const UiBitmap &background);
};

UiPopupWindow::UiPopupWindow(const char *name,
                             void *parentControl,
                             const UiPoint &size,
                             const UiBitmap &background)
    : TiPanel(name, parentControl, UiBounds(), background),
      title(),
      anchorPoint(),
      contentBottomRight()
{
    vtable = g_uiPopupWindowVtable;
    bounds.vtable = g_uiPopupWindowBoundsVtable;
    bounds.width = size.x;
    bounds.height = size.y;
    bounds.x = 320 - bounds.width / 2;
    bounds.y = 220 - bounds.height / 2;
    title = 0;
    popupState = 0;
    contentBottomRight.x = bounds.x + bounds.width - 12;
    contentBottomRight.y = bounds.y + bounds.height - 12;
    for (int i = 0; i < 5; ++i) {
        childSlots[i] = 0;
    }
    flags |= 0x40000;
    savedUiState = g_uiManager->GetModalState();
    g_uiManager->SetModalState(0);
}
