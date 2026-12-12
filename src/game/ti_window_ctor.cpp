// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1afce0, 0x1afea8) (456 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Symbol: ??0TiWindow@@QAE@PBDPAX@Z (TiWindow::TiWindow(const char *, void *)).
// Profile: vc42-cxx-eh (VC4.2 /GX C++ EH unwind states 0..2).
//
// Retail references:
// - 0x1b3850 (.rdata, unbound): _g_tiWindowBaseVtable (base class vtable)
// - 0x1b3a78 (.rdata, unbound): _g_tiWindowVtable (TiWindow vtable)
// - 0x1b26a8 (.rdata, bound):   _editMemberTable (UiPoint vtable)
// - 0x1b28c0 (.rdata, bound):   _g_meBrushEventVtable (UiEvent vtable)
// - 0x2124f8 (.data, bound):    _g_panelOperationFlags
// - 0x2124fc (.data, bound):    _g_uiManager
// - 0x1a33c0 (.text, unbound):  _UiEdit_InitCharSets
// - 0x1ac6c0 (.text, unbound):  ??1TiWindowBase@@QAE@XZ (EH unwind state 0 at 0x1afecb)
// - 0x1ac7e0 (.text, unbound):  ??1TiPanelList@@QAE@XZ (EH unwind state 1 at 0x1afeb6)
// - 0x1ac840 (.text, unbound):  ??1TiModalList@@QAE@XZ (EH unwind state 2 at 0x1afea8)

struct TiWindow;

extern "C" {
extern const void *pointDispatch[];       // RVA 0x1b26a8 (bound)
extern const void *g_meBrushEventVtable[];  // RVA 0x1b28c0 (bound)
extern const void *g_tiWindowBaseVtable[];  // RVA 0x1b3850 (unbound)
extern const void *g_tiWindowVtable[];      // RVA 0x1b3a78 (unbound)
extern unsigned g_panelOperationFlags;      // RVA 0x2124f8 (bound)
extern TiWindow *g_uiManager;               // RVA 0x2124fc (bound)
void __cdecl UiEdit_InitCharSets(void);     // RVA 0x1a33c0 (unbound)
}

struct TiWindowBase {
    const void **vtable;                    // +0x00
    void *head;                             // +0x04
    void *tail;                             // +0x08

    TiWindowBase() {
        vtable = g_tiWindowBaseVtable;
        head = 0;
        tail = 0;
    }

    ~TiWindowBase();                        // RVA 0x1ac6c0 (unbound)
};

struct TiPanelList {
    void *head;                             // +0x00
    void *tail;                             // +0x04
    int count;                              // +0x08

    TiPanelList() {
        count = 0;
        tail = 0;
        head = 0;
    }

    ~TiPanelList();                         // RVA 0x1ac7e0 (unbound)
};

struct TiModalList {
    void *head;                             // +0x00
    void *tail;                             // +0x04
    int count;                              // +0x08

    TiModalList() {
        count = 0;
        tail = 0;
        head = 0;
    }

    ~TiModalList();                         // RVA 0x1ac840 (unbound)
};

struct UiPoint {
    const void **vtable;                    // +0x00
    int x;                                  // +0x04
    int y;                                  // +0x08

    UiPoint() : vtable(pointDispatch) {}
};

struct UiEvent : public UiPoint {
    int eventFlags;                         // +0x0c
    int eventData1;                         // +0x10
    int eventData2;                         // +0x14
    int reserved18;                         // +0x18
    UiPoint origin;                         // +0x1c..+0x27

    UiEvent()
        : UiPoint(),
          origin() {
        eventFlags = 0;
        y = 0;
        x = 0;
        eventData1 = 0;
        eventData2 = 0;
        vtable = g_meBrushEventVtable;
    }
};

struct TiWindow : public TiWindowBase {
    int repeatDelayInitial;                 // +0x0c (config key RepeatDelayInitial, default 300)
    int repeatDelay;                        // +0x10 (config key RepeatDelay, default 75)
    unsigned char reserved14[0x58];         // +0x14..+0x6b
    TiPanelList activePanels;               // +0x6c..+0x77
    const char *windowName;                 // +0x78
    void *configTree;                       // +0x7c
    void *capturePanel;                     // +0x80
    void *hoverPanel;                       // +0x84
    void *focusPanel;                       // +0x88
    void *activePanel;                      // +0x8c
    void *dragPanel;                        // +0x90
    void *keyFocusPanel;                    // +0x94
    void *modalPanel;                       // +0x98
    TiModalList modalPanels;                // +0x9c..+0xa7
    unsigned char reservedA8[0x0c];         // +0xa8..+0xb3
    UiEvent lastEvent;                      // +0xb4..+0xdb
    UiEvent currentEvent;                   // +0xdc..+0x103
    UiEvent pendingEvent;                   // +0x104..+0x12b
    void *activeControl;                    // +0x12c
    int reserved130;                        // +0x130
    void *cursorTarget;                     // +0x134
    void *previousTarget;                   // +0x138
    int reserved13C;                        // +0x13c
    unsigned int isActive : 1;              // +0x140 bit 0
    unsigned int isModalLocked : 1;         // +0x140 bit 1
    unsigned int isDragging : 1;            // +0x140 bit 2
    unsigned int repeatEnabled : 1;         // +0x140 bit 3
    unsigned int isDirty : 1;               // +0x140 bit 4
    void *eventCallback;                    // +0x144
    void *callbackContext;                  // +0x148

    TiWindow(const char *name, void *callback);
};

TiWindow::TiWindow(const char *name, void *callback)
    : TiWindowBase(),
      activePanels(),
      modalPanels(),
      lastEvent(),
      currentEvent(),
      pendingEvent() {
    vtable = g_tiWindowVtable;
    eventCallback = callback;
    callbackContext = 0;
    configTree = 0;
    windowName = name;
    cursorTarget = 0;
    previousTarget = 0;
    isActive = 1;
    focusPanel = 0;
    isModalLocked = 0;
    activePanel = 0;
    hoverPanel = 0;
    isDragging = 0;
    capturePanel = 0;
    keyFocusPanel = 0;
    modalPanel = 0;
    dragPanel = 0;
    activeControl = 0;
    g_panelOperationFlags = 0x36200;
    g_uiManager = this;
    repeatDelayInitial = 300;
    repeatDelay = 75;
    repeatEnabled = 1;
    isDirty = 0;
    UiEdit_InitCharSets();
}
