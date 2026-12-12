#ifndef DR_UI_MENU_WIDGET_H
#define DR_UI_MENU_WIDGET_H

// Shared UI menu-widget base subobject (0x28 bytes: UiListNode + UiBounds + reserved)
// whose destructor lives at GOG 2.1.0.46 DKREIGN.EXE RVA 0xec4a0 (??1UiMenuWidget@@QAE@XZ).
// Used by ActiveNetServerListItem, IpxSessionListItem, MultiMenuTextItem, and related items.
struct UiMenuWidget {
    unsigned char widgetData[0x28]; // +0x00..+0x27

    ~UiMenuWidget(); // RVA 0xec4a0 (??1UiMenuWidget@@QAE@XZ)
};

#endif // DR_UI_MENU_WIDGET_H
