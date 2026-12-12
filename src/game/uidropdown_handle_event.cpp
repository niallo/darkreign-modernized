// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1af920, 0x1afb49) (553 bytes).
// Provisional symbol: provisional_sub_1af920 (vtable slot +0x14 at 0x1b3a14).
// Unbound retail dependencies:
//   - UiListBase::handleEvent (0x1a17f0, near-call at 0x1af950 and 0x1af9f0)
//   - g_uiManager (0x2124fc, addr32 at 0x1afa2c and 0x1afa5e)

extern "C" {
extern const char rectMethods[];
}

struct UiBounds {
    const char *vtable;
    int x;
    int y;
    int width;
    int height;

    UiBounds(const UiBounds *other)
        : vtable(rectMethods),
          x(other->x),
          y(other->y),
          width(other->width),
          height(other->height) {}
};

struct UiManager {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void invalidateRect(int flags, UiBounds *rect) = 0;

    unsigned char pad04[0x13c];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_320_0[56];
#endif
    unsigned int flags; // +0x140
};

extern "C" {
extern UiManager *g_uiManager;
}

struct UiListItem {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void notifySelection(void *eventData, int code) = 0; // +0x14

    UiListItem *next; // +0x04
};

struct UiDropdown;
typedef void (__fastcall *UiWidgetCallback)(UiDropdown *widget, int notifyCode, void *eventData);

struct UiWidgetHead {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void handleEvent(void *eventChain, int eventCode, void *eventData); // +0x14
    virtual void slot6();
    virtual void slot7();
    virtual void draw(int flags); // +0x20

    int headReserved04;
    int headReserved08;
    int headReserved0c;
};

struct UiListBase : public UiWidgetHead, public UiBounds {
    unsigned int widgetFlags;     // +0x24
    UiWidgetCallback callback;    // +0x28
    int baseReserved2c[9];        // +0x2c..+0x4f
    int selectedIndex;            // +0x50
    int baseReserved54[16];       // +0x54..+0x93
    UiListItem *itemListHead;     // +0x94
    int baseReserved98[51];       // +0x98..+0x163

    virtual void handleEvent(void *eventChain, int eventCode, void *eventData);
};

struct UiDropdown : public UiListBase {
    unsigned int dropdownFlags;   // +0x164
    UiBounds collapsedBounds;     // +0x168..+0x17b
    UiBounds expandedBounds;      // +0x17c..+0x18f
    UiListItem *selectedItem;     // +0x190

    virtual void handleEvent(void *eventChain, int eventCode, void *eventData);
};

enum UiEventCode {
    UI_EVENT_ENTER = 1,
    UI_EVENT_LEAVE = 2,
    UI_EVENT_PRESS = 3,
    UI_EVENT_RELEASE = 4
};

enum UiWidgetFlag {
    UI_FLAG_DISABLED = 0x0001,
    UI_FLAG_DIRTY    = 0x0200,
    UI_FLAG_ACTIVE   = 0x0400
};

enum UiDropdownFlag {
    UI_DROPDOWN_EXPANDED = 0x0001
};

enum UiNotifyCode {
    UI_NOTIFY_EXPANDED  = 0x15,
    UI_NOTIFY_COLLAPSED = 0x16
};

void UiDropdown::handleEvent(void *eventChain, int eventCode, void *eventData) {
    if (dropdownFlags & UI_DROPDOWN_EXPANDED) {
        if (eventCode != UI_EVENT_LEAVE && eventCode != UI_EVENT_RELEASE) {
            UiListBase::handleEvent(eventChain, eventCode, eventData);
            return;
        }

        if (!(widgetFlags & UI_FLAG_ACTIVE)) {
            return;
        }

        widgetFlags &= ~UI_FLAG_ACTIVE;

        UiListItem *item = itemListHead;
        int index = selectedIndex;
        while (item && index) {
            item = item->next;
            index--;
        }
        if (item) {
            selectedItem = item;
            item->notifySelection(eventData, UI_EVENT_RELEASE);
        }

        UiBounds dirtyRect(static_cast<const UiBounds *>(this));
        dropdownFlags &= ~UI_DROPDOWN_EXPANDED;
        widgetFlags |= UI_FLAG_DIRTY;
        UiListBase::handleEvent(eventChain, eventCode, eventData);

        x = collapsedBounds.x;
        y = collapsedBounds.y;
        width = collapsedBounds.width;
        height = collapsedBounds.height;

        dirtyRect.x -= 2;
        dirtyRect.y -= 2;
        dirtyRect.width += 6;
        dirtyRect.height += 6;

        g_uiManager->flags |= 0x20;
        draw(0);
        g_uiManager->invalidateRect(0, &dirtyRect);

        if (callback) {
            callback(this, UI_NOTIFY_COLLAPSED, eventData);
        }
        return;
    }

    switch (eventCode) {
    case UI_EVENT_ENTER:
        widgetFlags |= UI_FLAG_ACTIVE;
        draw(0);
        break;
    case UI_EVENT_LEAVE:
        widgetFlags &= ~UI_FLAG_ACTIVE;
        draw(0);
        break;
    case UI_EVENT_PRESS:
        if (widgetFlags & UI_FLAG_DISABLED) {
            return;
        }
        dropdownFlags |= UI_DROPDOWN_EXPANDED;
        x = expandedBounds.x;
        y = expandedBounds.y;
        width = expandedBounds.width;
        height = expandedBounds.height;
        widgetFlags |= UI_FLAG_ACTIVE;
        widgetFlags |= UI_FLAG_DIRTY;
        draw(0);
        if (callback) {
            callback(this, UI_NOTIFY_EXPANDED, eventData);
        }
        break;
    }
}
