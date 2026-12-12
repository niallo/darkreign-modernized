// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1b0100, 0x1b014e) (78 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Queue provenance: provisional_sub_1b0100.
// Semantic name: TiWindow::EndDrag (?EndDrag@TiWindow@@QAEXXZ).
// Caller at 0x1abd43 invokes this before Mouse_UnfreezeCursor and Mouse_SetPosition
// using lastEvent.x/y (+0xb8/+0xbc), clearing isDragging (bit 2 at +0x140) and
// copying pendingEvent's 5 payload fields (+0x108..+0x118) into lastEvent (+0xb8..+0xc8).
// Compiler profile: vc42-squad.

struct UiPoint {
    const void **vtable;                    // +0x00
    int x;                                  // +0x04
    int y;                                  // +0x08
};

struct UiEvent : public UiPoint {
    int eventFlags;                         // +0x0c
    int eventData1;                         // +0x10
    int eventData2;                         // +0x14
    int reserved18;                         // +0x18
    UiPoint origin;                         // +0x1c..+0x27
};

struct TiWindow {
    unsigned char baseAndState[0xb4];       // +0x00..+0xb3
    UiEvent lastEvent;                      // +0xb4..+0xdb
    UiEvent currentEvent;                   // +0xdc..+0x103
    UiEvent pendingEvent;                   // +0x104..+0x12b
    unsigned char tailState[0x14];          // +0x12c..+0x13f
    unsigned int isActive : 1;              // +0x140 bit 0
    unsigned int isModalLocked : 1;         // +0x140 bit 1
    unsigned int isDragging : 1;            // +0x140 bit 2
    unsigned int repeatEnabled : 1;         // +0x140 bit 3
    unsigned int isDirty : 1;               // +0x140 bit 4

    void EndDrag();
};

void TiWindow::EndDrag() {
    isDragging = 0;
    lastEvent.x = pendingEvent.x;
    lastEvent.y = pendingEvent.y;
    lastEvent.eventFlags = pendingEvent.eventFlags;
    lastEvent.eventData1 = pendingEvent.eventData1;
    lastEvent.eventData2 = pendingEvent.eventData2;
}
