// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA [0x1b00b0, 0x1b0100) (80 bytes).
// Queue symbol: provisional_sub_1b00b0
// TiWindow::SaveEventState: copies the five event fields from lastEvent
// (+0xb8..+0xc8) into pendingEvent (+0x108..+0x118) and sets flag bit 2 (0x4)
// at +0x140. Called from 0x1abcc3 before freezing/recentering the cursor.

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
    UiEventState lastEvent;             // +0xb4..+0xdb
    UiEventState currentEvent;          // +0xdc..+0x103
    UiEventState pendingEvent;          // +0x104..+0x12b
    unsigned char trailing[0x14];       // +0x12c..+0x13f
    unsigned int isActive : 1;          // +0x140 bit 0
    unsigned int isModalLocked : 1;     // +0x140 bit 1
    unsigned int isDragging : 1;        // +0x140 bit 2
    unsigned int repeatEnabled : 1;     // +0x140 bit 3
    unsigned int isDirty : 1;           // +0x140 bit 4

    void SaveEventState();
};

void TiWindow::SaveEventState() {
    pendingEvent.x = lastEvent.x;
    pendingEvent.y = lastEvent.y;
    pendingEvent.eventFlags = lastEvent.eventFlags;
    pendingEvent.eventData1 = lastEvent.eventData1;
    pendingEvent.eventData2 = lastEvent.eventData2;
    isDragging = 1;
}
