// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA [0x1abcc0, 0x1abd3e) (126 bytes).
// Queue symbol: provisional_sub_1abcc0
// TiWindow::FreezeAndCenterCursor: saves the current event state, freezes the
// mouse cursor, recenters it to (320, 240), and resets lastEvent/currentEvent
// coordinates while copying event flags/data from lastEvent to currentEvent.

extern "C" {
void __fastcall Mouse_FreezeCursor(void);
void __fastcall Mouse_SetPosition(int x, int y);
}

struct UiEventState {
    const void **vtable;    // +0x00
    int x;                  // +0x04
    int y;                  // +0x08
    int eventFlags;         // +0x0c
    int eventData1;         // +0x10
    int eventData2;         // +0x14
    int reserved18;         // +0x18
    int originVtable;       // +0x1c
    int originX;            // +0x20
    int originY;            // +0x24
};

struct TiWindow {
    unsigned char header[0xb4];         // +0x00..+0xb3


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_180_0[40];
#endif
    UiEventState lastEvent;             // +0xb4..+0xdb
    UiEventState currentEvent;          // +0xdc..+0x103

    void SaveEventState();
    void FreezeAndCenterCursor();
};

void TiWindow::FreezeAndCenterCursor() {
    SaveEventState();
    Mouse_FreezeCursor();
    Mouse_SetPosition(320, 240);
    lastEvent.x = 320;
    lastEvent.y = 240;
    lastEvent.originX = 320;
    lastEvent.originY = 240;
    currentEvent.x = 320;
    currentEvent.y = 240;
    currentEvent.eventFlags = lastEvent.eventFlags;
    currentEvent.eventData1 = lastEvent.eventData1;
    currentEvent.eventData2 = lastEvent.eventData2;
}
