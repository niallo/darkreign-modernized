// GOG 2.1.0.46 DKREIGN.EXE [0x1a2130, 0x1a21ec) (188 bytes)
// Queue symbol: provisional_sub_1a2130
// Semantic symbol: UIListBox::ShowTooltip()
// Mangled symbol: ?ShowTooltip@UIListBox@@QAEXXZ
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// If tooltipEnabled (+0x40) is non-zero, copies this->tooltipText (+0x38) into
// g_uiTooltipBuffer, then traverses items.head (+0x94) by hoverItemIndex (+0x54).
// If a hovered UIListItem is found, overwrites g_uiTooltipBuffer with
// item->GetTooltip() (vtable +0x18). Finally displays g_uiTooltipBuffer via
// g_uiManager->ShowTooltip(...) (vtable +0x88) if non-empty, otherwise falls
// back to this->tooltipText.

#include <string.h>

struct UIManager {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4C();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5C();
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void Slot6C();
    virtual void Slot70();
    virtual void Slot74();
    virtual void Slot78();
    virtual void Slot7C();
    virtual void Slot80();
    virtual void Slot84();
    virtual void ShowTooltip(const char *text); // +0x88
};

struct UIListItem {
    virtual ~UIListItem();              // +0x00
    virtual void Slot04();              // +0x04
    virtual void Slot08();              // +0x08
    virtual void Slot0C();              // +0x0C
    virtual void Slot10();              // +0x10
    virtual void Slot14();              // +0x14
    virtual const char *GetTooltip();   // +0x18

    UIListItem *next;                   // +0x04
};

struct UIListItemList {
    UIListItem *head;                   // +0x00
    UIListItem *tail;                   // +0x04
    int count;                          // +0x08
};

extern "C" {
extern UIManager *g_uiManager;          // RVA 0x2124fc
extern char g_uiTooltipBuffer[];        // RVA 0x3174a8
}

class UIListBox {
public:
    void ShowTooltip();

    unsigned char pad00[0x38];
    const char *tooltipText;            // +0x38
    unsigned char pad3C[0x04];
    int tooltipEnabled;                 // +0x40
    unsigned char pad44[0x10];
    int hoverItemIndex;                 // +0x54
    unsigned char pad58[0x3C];
    UIListItemList items;               // +0x94
};

void UIListBox::ShowTooltip() {
    if (!tooltipEnabled) {
        return;
    }

    strcpy(g_uiTooltipBuffer, tooltipText);

    int index = hoverItemIndex;
    UIListItem *item = items.head;
    while (item && index) {
        item = item->next;
        index--;
    }

    if (item) {
        strcpy(g_uiTooltipBuffer, item->GetTooltip());
    }

    if (strlen(g_uiTooltipBuffer)) {
        g_uiManager->ShowTooltip(g_uiTooltipBuffer);
    } else {
        g_uiManager->ShowTooltip(tooltipText);
    }
}
