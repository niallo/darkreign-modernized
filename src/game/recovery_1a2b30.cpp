// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x1a2b30, 0x1a2bdf) (175 bytes)
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Queue symbol: provisional_sub_1a2b30
// Semantic identity: IncrementPanel::OnChildEvent(Panel *, int, void *)
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Layout matches IncrementPanel in src/increment_panel_handle_event.cpp (0x1a2820)
// and src/increment_panel_attach.cpp (0x1a2be0). No external callees or data
// globals; dispatches via vtable slots +0x04 (notify) and +0x20 (redraw).

struct PanelPoint {
    const void **vtable;            // +0x00
    int x;                          // +0x04
    int y;                          // +0x08
};

struct PanelLink {
    virtual void slot0();           // +0x00
    virtual void notify(int code, void *eventData); // +0x04
    virtual void slot2();           // +0x08
    virtual void slot3();           // +0x0c
    virtual void slot4();           // +0x10
    void HandleEvent(void *eventChain, int eventCode, void *eventData); // +0x14
    virtual void slot6();           // +0x18
    virtual void slot7();           // +0x1c
    virtual void redraw(int flag);  // +0x20

    unsigned linkFields[3];         // +0x04..+0x0f
};

struct PanelRect {
    const void **vtable;            // +0x00
    int left;                       // +0x04
    int top;                        // +0x08
    int width;                      // +0x0c
    int height;                     // +0x10
};

struct Panel : PanelLink, PanelRect {
    unsigned flags;                 // +0x24
    unsigned state;                 // +0x28
    char *nameText;                 // +0x2c
    unsigned nameCapacity;          // +0x30
    unsigned nameLength;            // +0x34
    unsigned panelReserved[3];      // +0x38..+0x43
    Panel *owner;                   // +0x44
};

struct IncrementPanel : Panel {
public: virtual void _dr_no_vtable_key();
    int *rangeStart;                // +0x48
    int *rangeLimit;                // +0x4c
    int *stepSize;                  // +0x50
    int *pageSpan;                  // +0x54
    int thumbStart;                 // +0x58
    int thumbEnd;                   // +0x5c
    int trackPosition;              // +0x60
    unsigned char dragging;         // +0x64
    PanelPoint dragOrigin;          // +0x68..+0x73
    int stepDelta;                  // +0x74
    Panel *increment;               // +0x78
    Panel *decrement;               // +0x7c
    int orientation;                // +0x80

    virtual void OnChildEvent(Panel *sender, int eventCode, void *eventData);
};

void IncrementPanel::OnChildEvent(Panel *sender, int eventCode, void *eventData) {
    if (eventCode != 0x11) {
        return;
    }

    if (sender == increment) {
        int maxVal = *rangeLimit - *pageSpan;
        if (maxVal < 0) {
            maxVal = 0;
        }
        int oldVal = *rangeStart;
        int newVal;
        if (stepSize != 0) {
            newVal = *stepSize + oldVal;
        } else {
            newVal = oldVal + 1;
        }
        if (newVal > maxVal) {
            newVal = maxVal;
        }
        if (newVal != oldVal) {
            *rangeStart = newVal;
            redraw(0);
            notify(0xc, eventData);
        }
    } else if (sender == decrement) {
        int oldVal = *rangeStart;
        int newVal;
        if (stepSize != 0) {
            newVal = oldVal - *stepSize;
        } else {
            newVal = oldVal - 1;
        }
        if (newVal < 0) {
            newVal = 0;
        }
        if (newVal != oldVal) {
            *rangeStart = newVal;
            redraw(0);
            notify(0xc, eventData);
        }
    }
}
