#ifndef DR_TI_DESKTOP_H
#define DR_TI_DESKTOP_H

#include "dr_types.h"
// Canonical shared TiWindow and TiDesktop layouts recovered from
// GOG 2.1.0.46 DKREIGN.EXE (D:\Dev\Projects\DarkReign\IfTactics\TiDesktop.cpp
// and TiWindow TU, RVAs 0x1aba90..0x1ac840 and 0x1afce0..0x1b0c40).
//
// Layout verified across:
// - TiWindow::TiWindow          [0x1afce0, 0x1afea8) (src/ti_window_ctor.cpp)
// - TiWindow::~TiWindow         [0x1ac640, 0x1ac6bf) (127 B, FuncInfo 0x1c0e90, unwinds +0x9c, +0x6c, +0x00)
// - TiDesktop::TiDesktop        [0x1aba90, 0x1abc07) (src/ui_control_1aba90.cpp; operator new(0x1a0) at 0x11f95c)
// - TiDesktop::SetModalControl  [0x1abdd0, 0x1abe04) (52 B; calls 0x1a87b0 and TiWindow::SetModalControl @ 0x1affc0)
// - TiDesktop::Shutdown         [0x1abec0, 0x1abf39) (src/recovery_1abec0.cpp)
// - TiDesktop::SetHoveredControl [0x1ac190, 0x1ac1d4) (68 B; calls TiWindow::SetCaptureControl @ 0x1b0280 and statusControl vtable+0x40)
// - TiDesktop::SetStatusText    [0x1ac580, 0x1ac59c) (src/recovery_1ac580.cpp)
// - ??_GTiDesktop@@UAEPAXI@Z    [0x1ac5a0, 0x1ac633) (147 B, FuncInfo 0x1c0e58, unwinds +0x15c, +0x14c, +0x00)

#include "ui_bitmap.h"

extern "C" {
extern const void *g_tiDesktopVtable[];     // RVA 0x1b37b8 (.rdata, slot 0 = 0x1ac5a0)
extern const void *g_tiWindowBaseVtable[];  // RVA 0x1b3850 (.rdata)
extern const void *g_tiWindowVtable[];      // RVA 0x1b3a78 (.rdata)
extern const char *g_uiResourceDir;         // RVA 0x212bb4 (.data)
}

struct TiWindowBase {
    const void **vtable;                    // +0x00
    void *head;                             // +0x04
    void *tail;                             // +0x08

    ~TiWindowBase();                        // RVA 0x1ac6c0 (??1TiWindowBase@@QAE@XZ)
};

struct TiPanelList {
    void *head;                             // +0x00
    void *tail;                             // +0x04
    int count;                              // +0x08

    ~TiPanelList();                         // RVA 0x1ac7e0 (??1TiPanelList@@QAE@XZ)
};

struct TiModalList {
    void *head;                             // +0x00
    void *tail;                             // +0x04
    int count;                              // +0x08

    ~TiModalList();                         // RVA 0x1ac840 (??1TiModalList@@QAE@XZ)
};

struct TiUiPoint {
    const void **vtable;                    // +0x00
    int x;                                  // +0x04
    int y;                                  // +0x08
};

struct TiUiEvent : public TiUiPoint {
    int eventFlags;                         // +0x0c
    int eventData1;                         // +0x10
    int eventData2;                         // +0x14
    int reserved18;                         // +0x18
    TiUiPoint origin;                       // +0x1c..+0x27
};

struct TiWindow : public TiWindowBase {
    int repeatDelayInitial;                 // +0x0c
    int repeatDelay;                        // +0x10
    unsigned char reserved14[0x58];         // +0x14..+0x6b
    TiPanelList activePanels;               // +0x6c..+0x77 (EH unwind[1] -> 0x1ac7e0)
    const char *windowName;                 // +0x78
    void *configTree;                       // +0x7c
    void *capturePanel;                     // +0x80
    void *hoverPanel;                       // +0x84
    void *focusPanel;                       // +0x88
    void *activePanel;                      // +0x8c
    void *dragPanel;                        // +0x90
    void *keyFocusPanel;                    // +0x94
    void *modalPanel;                       // +0x98
    TiModalList modalPanels;                // +0x9c..+0xa7 (EH unwind[2] -> 0x1ac840)
    unsigned char reservedA8[0x0c];         // +0xa8..+0xb3
    TiUiEvent lastEvent;                    // +0xb4..+0xdb
    TiUiEvent currentEvent;                 // +0xdc..+0x103
    TiUiEvent pendingEvent;                 // +0x104..+0x12b
    void *activeControl;                    // +0x12c
    int reserved130;                        // +0x130
    void *cursorTarget;                     // +0x134
    void *previousTarget;                   // +0x138
    int reserved13C;                        // +0x13c
    unsigned int flags140;                  // +0x140 (bit0=isActive, bit1=isModalLocked, bit2=isDragging, bit3=repeatEnabled, bit4=isDirty)
    void *eventCallback;                    // +0x144
    void *callbackContext;                  // +0x148

    TiWindow(const char *name, void *callback); // RVA 0x1afce0
    ~TiWindow();                                // RVA 0x1ac640..0x1ac6bf
    void LoadRepeatDelayConfig(void);           // RVA 0x1afee0..0x1aff27
    void SaveRepeatDelayConfig(void);           // RVA 0x1aff30..0x1aff77
};

struct UiBitmapList {
    void *head;                             // +0x00
    void *tail;                             // +0x04
    int count;                              // +0x08

    ~UiBitmapList();                        // RVA 0x1a75d0 (??1UiBitmapList@@QAE@XZ)
};

struct UiBitmapCache : public UiBitmapList {
    const char *resourceDir;                // +0x0c

    ~UiBitmapCache();                       // RVA 0x1a6c50 (??1UiBitmapCache@@QAE@XZ)
};

struct TiDesktop : public TiWindow {
    UiBitmapCache bitmapCache;              // +0x14c..+0x15b (EH unwind[1] -> 0x1a6c50)
    UiBitmap backgroundBitmap;              // +0x15c..+0x18b (EH unwind[2] -> 0xdce00)
    void *palette;                          // +0x18c
    const char *resourceDir;                // +0x190
    void *tooltipState;                     // +0x194 (provisional role, zeroed in ctor)
    void *statusControl;                    // +0x198 (used by TiDesktop::SetStatusText @ 0x1ac580)
    void *focusControl;                     // +0x19c (provisional role, zeroed in ctor)
};

DR_I386_SIZE_CHECK(DrTiWindowBaseSizeCheck, sizeof(TiWindowBase) == 0x0c);
DR_I386_SIZE_CHECK(DrTiUiEventSizeCheck, sizeof(TiUiEvent) == 0x28);
DR_I386_SIZE_CHECK(DrTiWindowSizeCheck, sizeof(TiWindow) == 0x14c);
DR_I386_SIZE_CHECK(DrUiBitmapCacheSizeCheck, sizeof(UiBitmapCache) == 0x10);
DR_I386_SIZE_CHECK(DrTiDesktopSizeCheck, sizeof(TiDesktop) == 0x1a0);

#endif // DR_TI_DESKTOP_H
