// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x1a17f0, 0x1a195f) (367 bytes)
// Queue / binding symbol: ?handleEvent@UiListBase@@UAEXPAXH0@Z
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Caller evidence:
// - 0x1af920 (UiDropdown::handleEvent) calls 0x1a17f0 at 0x1af94f and 0x1af9ef
//   with `this` in ECX and 3 stack arguments `(void *eventChain, int eventCode, void *eventData)`
//   (callee cleanup `ret 0xc`).
//
// Callee / global evidence:
// - 0x1a0c70 (?ScrollBy@UIListBox@@QAEXHH@Z): claimed
// - 0x1a11f0 (?UpdateHoveredItem@UIListBox@@QAEXPAUUIInputEvent@@@Z): claimed
// - 0x1a1460 (?SelectHoveredItem@UIListBox@@QAEXHPAXH@Z): claimed
// - 0x2124fc (_g_uiManager): bound in config/bindings.json

struct UIInputEvent {
    int type;                       // +0x00
    int x;                          // +0x04
    int y;                          // +0x08
    int reserved0c;                 // +0x0C
    unsigned int buttons;           // +0x10
    unsigned int modifiers;         // +0x14
    int reserved18;                 // +0x18
    int reserved1c;                 // +0x1C
    int prevX;                      // +0x20
    int prevY;                      // +0x24
};

struct UiManager {
    unsigned char pad00[0x140];
    unsigned int flags;             // +0x140
};

extern "C" {
extern UiManager *g_uiManager;      // RVA 0x2124fc
}

class UIListBox {
public:
    void ScrollBy(int deltaX, int deltaY);
    void UpdateHoveredItem(UIInputEvent *inputEvent);
    void SelectHoveredItem(int additive, void *eventData, int eventCode);
};

struct UiWidgetHead {
    virtual void slot0();           // +0x00
    virtual void slot1();           // +0x04
    virtual void slot2();           // +0x08
    virtual void slot3();           // +0x0C
    virtual void slot4();           // +0x10
    void handleEvent(void *eventChain, int eventCode, void *eventData); // +0x14
    virtual void slot6();           // +0x18
    virtual void slot7();           // +0x1C
    virtual void slot8();           // +0x20
    virtual void slot9();           // +0x24
    virtual void slot10();          // +0x28
    virtual void slot11();          // +0x2C
    virtual void slot12();          // +0x30
    virtual void slot13();          // +0x34
    virtual void slot14();          // +0x38
    virtual void drawItem(void *surface, int itemIndex); // +0x3C

    int headReserved04;             // +0x04
    int headReserved08;             // +0x08
    int headReserved0c;             // +0x0C
    int boundsReserved10[5];        // +0x10..+0x23
};

struct UiListBase : public UiWidgetHead {
public: virtual void _dr_no_vtable_key();
    unsigned int widgetFlags;       // +0x24
    int baseReserved28[8];          // +0x28..+0x47
    unsigned int listFlags;         // +0x48
    int baseReserved4c;             // +0x4C
    int selectedIndex;              // +0x50
    int hoverIndex;                 // +0x54

    virtual void handleEvent(void *eventChain, int eventCode, void *eventData);
};

enum UiListEventCode {
    UI_LIST_EVENT_ENTER         = 1,
    UI_LIST_EVENT_LEAVE         = 2,
    UI_LIST_EVENT_LEFT_PRESS    = 3,
    UI_LIST_EVENT_LEFT_RELEASE  = 4,
    UI_LIST_EVENT_RIGHT_PRESS   = 7,
    UI_LIST_EVENT_RIGHT_RELEASE = 8,
    UI_LIST_EVENT_MOVE          = 9
};

void UiListBase::handleEvent(void *eventChain, int eventCode, void *eventData) {
    UiWidgetHead **chain = static_cast<UiWidgetHead **>(eventChain);
    if (*chain != 0) {
        (*chain)->handleEvent(chain - 1, eventCode, eventData);
        return;
    }

    UIInputEvent *inputEvent = static_cast<UIInputEvent *>(eventData);
    switch (eventCode) {
    case UI_LIST_EVENT_ENTER:
        reinterpret_cast<UIListBox *>(this)->UpdateHoveredItem(inputEvent);
        break;

    case UI_LIST_EVENT_LEAVE: {
        int oldHover = hoverIndex;
        hoverIndex = -1;
        if (oldHover != -1) {
            drawItem(0, oldHover);
        }
        listFlags &= ~0xc0;
        break;
    }

    case UI_LIST_EVENT_LEFT_PRESS:
        if (inputEvent->modifiers & 0x04) {
            reinterpret_cast<UIListBox *>(this)->SelectHoveredItem(1, eventData, eventCode);
        } else {
            reinterpret_cast<UIListBox *>(this)->SelectHoveredItem(0, eventData, eventCode);
        }
        break;

    case UI_LIST_EVENT_LEFT_RELEASE:
        listFlags &= ~0xc0;
        break;

    case UI_LIST_EVENT_RIGHT_PRESS:
        if (inputEvent->modifiers & 0x04) {
            reinterpret_cast<UIListBox *>(this)->SelectHoveredItem(1, eventData, eventCode);
        } else {
            reinterpret_cast<UIListBox *>(this)->SelectHoveredItem(0, eventData, eventCode);
        }
        break;

    case UI_LIST_EVENT_RIGHT_RELEASE:
        listFlags &= ~0xc0;
        break;

    case UI_LIST_EVENT_MOVE:
        if ((g_uiManager->flags & 0x04) && (widgetFlags & 0x1000)) {
            reinterpret_cast<UIListBox *>(this)->ScrollBy(
                inputEvent->x - inputEvent->prevX,
                inputEvent->y - inputEvent->prevY);
        } else {
            reinterpret_cast<UIListBox *>(this)->UpdateHoveredItem(inputEvent);
            if (inputEvent->buttons & 0x03) {
                if (inputEvent->modifiers & 0x04) {
                    reinterpret_cast<UIListBox *>(this)->SelectHoveredItem(1, eventData, eventCode);
                } else {
                    reinterpret_cast<UIListBox *>(this)->SelectHoveredItem(0, eventData, eventCode);
                }
            }
        }
        break;
    }
}
