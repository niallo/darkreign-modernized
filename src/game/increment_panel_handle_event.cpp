// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x1a2820, 0x1a2b00) (736 bytes, followed by 9-entry jump table at 0x1a2b00)
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Queue symbol: provisional_sub_1a2820
// Semantic identity: IncrementPanel::HandleEvent(void *, int, void *)
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Layout matches IncrementPanel in src/increment_panel_ctor_bounds.cpp (0x1a25c0).
// No external callees or data globals; dispatches via vtable slots +0x04 (notify),
// +0x14 (HandleEvent), and +0x20 (redraw).

struct UIInputEvent {
    int type;                       // +0x00
    int x;                          // +0x04
    int y;                          // +0x08
};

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
    virtual void HandleEvent(void *eventChain, int eventCode, void *eventData); // +0x14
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
    int *rangeStart;                // +0x48
    int *rangeLimit;                // +0x4c
    int savedValue;                 // +0x50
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

    virtual void HandleEvent(void *eventChain, int eventCode, void *eventData);
};

void IncrementPanel::HandleEvent(void *eventChain, int eventCode, void *eventData) {
    UIInputEvent *input = static_cast<UIInputEvent *>(eventData);
    int localX = input->x - left;
    int localY = input->y - top;

    PanelLink **chain = static_cast<PanelLink **>(eventChain);
    PanelLink *child = *chain;
    if (child != 0) {
        child->HandleEvent(chain - 1, eventCode, eventData);
        return;
    }

    switch (eventCode) {
    case 1:
        flags |= 0x400u;
        break;

    case 2:
        flags &= ~0x400u;
        dragging = 0;
        redraw(0);
        break;

    case 3:
        if (!dragging) {
            if (orientation == 0) {
                int oldValue = *rangeStart;
                dragOrigin.x = localX;
                dragOrigin.y = localY;
                if (localX < trackPosition) {
                    *rangeStart -= *pageSpan;
                    *rangeStart = (*rangeStart > 0) ? *rangeStart : 0;
                    if (*rangeStart != oldValue) {
                        redraw(0);
                        notify(0xc, eventData);
                    }
                } else if (thumbStart + trackPosition < localX) {
                    *rangeStart += *pageSpan;
                    int maxVal = *rangeLimit - *pageSpan;
                    *rangeStart = (maxVal < *rangeStart) ? maxVal : *rangeStart;
                    *rangeStart = (*rangeStart > 0) ? *rangeStart : 0;
                    if (*rangeStart != oldValue) {
                        redraw(0);
                        notify(0xc, eventData);
                    }
                } else {
                    dragOrigin.x = localX - trackPosition;
                    dragging = 1;
                }
            } else if (orientation == 1) {
                int oldValue = *rangeStart;
                dragOrigin.x = localX;
                dragOrigin.y = localY;
                if (localY < trackPosition) {
                    *rangeStart -= *pageSpan;
                    *rangeStart = (*rangeStart > 0) ? *rangeStart : 0;
                    if (*rangeStart != oldValue) {
                        redraw(0);
                        notify(0xc, eventData);
                    }
                } else if (thumbStart + trackPosition < localY) {
                    *rangeStart += *pageSpan;
                    int maxVal = *rangeLimit - *pageSpan;
                    *rangeStart = (maxVal < *rangeStart) ? maxVal : *rangeStart;
                    *rangeStart = (*rangeStart > 0) ? *rangeStart : 0;
                    if (*rangeStart != oldValue) {
                        redraw(0);
                        notify(0xc, eventData);
                    }
                } else {
                    dragOrigin.y = localY - trackPosition;
                    dragging = 1;
                }
            }
        }
        redraw(0);
        break;

    case 4:
        dragging = 0;
        redraw(0);
        break;

    case 9:
        if (dragging) {
            int oldValue = *rangeStart;
            localX -= dragOrigin.x;
            localY -= dragOrigin.y;
            if (orientation == 0) {
                *rangeStart = (*rangeLimit * localX) / (width - stepDelta);
            } else if (orientation == 1) {
                *rangeStart = (*rangeLimit * localY) / (height - stepDelta);
            }
            int maxVal = *rangeLimit - *pageSpan;
            *rangeStart = (maxVal < *rangeStart) ? maxVal : *rangeStart;
            *rangeStart = (*rangeStart > 0) ? *rangeStart : 0;
            if (*rangeStart != oldValue) {
                redraw(0);
                notify(0xc, eventData);
            }
        }
        break;
    }
}
