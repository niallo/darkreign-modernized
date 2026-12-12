// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x1a11f0, 0x1a1352) (354 bytes)
// Provisional queue symbol: provisional_sub_1a11f0
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Caller evidence:
// - 0x1a17f0 (UIListBox::HandleEvent) calls 0x1a11f0 at 0x1a1836 and 0x1a192a
//   with `this` in ECX and a single stack argument `UIInputEvent *inputEvent`
//   (callee cleanup `ret 0x4`).
//
// Callee / global evidence:
// - 0x19ffe0 (UIWidget::IsHidden, unbound in config/bindings.json): called at
//   0x1a1258 with `this` in ECX (0 stack args, `ret`). Walks the widget parent
//   chain (`this + 0x0c`) and returns non-zero if any widget lacks flag 0x2000
//   in `widgetFlags` (`+0x24`).
// - 0x3174a8 (g_uiTooltipBuffer, unbound in config/bindings.json): `.data`
//   scratch string buffer referenced at 0x1a12ad, 0x1a12f3, 0x1a1301, 0x1a1314.
// - 0x2124fc (_g_uiManager, bound in config/bindings.json): `.data` pointer to
//   UIManager, referenced at 0x1a1319 and 0x1a1332 to call vtable slot +0x88
//   (`SetTooltipText(const char *)`).

#include <string.h>

struct UIInputEvent {
    int type;                       // +0x00
    int x;                          // +0x04
    int y;                          // +0x08
};

struct UIListItem {
    virtual ~UIListItem();          // +0x00
    virtual void VSlot04();         // +0x04
    virtual void VSlot08();         // +0x08
    virtual int GetHeight();        // +0x0C
    virtual int GetWidth();         // +0x10
    virtual void VSlot14();         // +0x14
    virtual const char *GetTooltipText(); // +0x18

    UIListItem *next;               // +0x04
};

class UIManager {
public:
    virtual void VSlot00();         // +0x00
    virtual void VSlot04();         // +0x04
    virtual void VSlot08();         // +0x08
    virtual void VSlot0C();         // +0x0C
    virtual void VSlot10();         // +0x10
    virtual void VSlot14();         // +0x14
    virtual void VSlot18();         // +0x18
    virtual void VSlot1C();         // +0x1C
    virtual void VSlot20();         // +0x20
    virtual void VSlot24();         // +0x24
    virtual void VSlot28();         // +0x28
    virtual void VSlot2C();         // +0x2C
    virtual void VSlot30();         // +0x30
    virtual void VSlot34();         // +0x34
    virtual void VSlot38();         // +0x38
    virtual void VSlot3C();         // +0x3C
    virtual void VSlot40();         // +0x40
    virtual void VSlot44();         // +0x44
    virtual void VSlot48();         // +0x48
    virtual void VSlot4C();         // +0x4C
    virtual void VSlot50();         // +0x50
    virtual void VSlot54();         // +0x54
    virtual void VSlot58();         // +0x58
    virtual void VSlot5C();         // +0x5C
    virtual void VSlot60();         // +0x60
    virtual void VSlot64();         // +0x64
    virtual void VSlot68();         // +0x68
    virtual void VSlot6C();         // +0x6C
    virtual void VSlot70();         // +0x70
    virtual void VSlot74();         // +0x74
    virtual void VSlot78();         // +0x78
    virtual void VSlot7C();         // +0x7C
    virtual void VSlot80();         // +0x80
    virtual void VSlot84();         // +0x84
    virtual void SetTooltipText(const char *text); // +0x88
};

extern "C" {
extern UIManager *g_uiManager;      // RVA 0x2124fc
extern char g_uiTooltipBuffer[];    // RVA 0x3174a8 (unbound)
}

class UIWidget {
public:
    virtual void VSlot00();         // +0x00
    virtual void VSlot04();         // +0x04
    virtual void VSlot08();         // +0x08
    virtual void VSlot0C();         // +0x0C
    virtual void VSlot10();         // +0x10
    virtual void VSlot14();         // +0x14
    virtual void VSlot18();         // +0x18
    virtual void VSlot1C();         // +0x1C
    virtual void VSlot20();         // +0x20
    virtual void VSlot24();         // +0x24
    virtual void VSlot28();         // +0x28
    virtual void VSlot2C();         // +0x2C
    virtual void VSlot30();         // +0x30
    virtual void VSlot34();         // +0x34
    virtual void VSlot38();         // +0x38
    virtual void RedrawItem(int flag, int itemIndex); // +0x3C

    UIWidget *nextSibling;          // +0x04
    UIWidget *firstChild;           // +0x08
    UIWidget *parent;               // +0x0C
    int pad10;                      // +0x10
    int viewX;                      // +0x14
    int viewY;                      // +0x18
    int viewWidth;                  // +0x1C
    int viewHeight;                 // +0x20
    unsigned int widgetFlags;       // +0x24
    unsigned char pad28[0x10];
    const char *defaultTooltip;     // +0x38
    int pad3C;                      // +0x3C
    int tooltipEnabled;             // +0x40

    // Direct callee at retail RVA 0x19ffe0 (unbound in config/bindings.json).
    int IsHidden();
};

class UIListBox : public UIWidget {
public:
    unsigned char pad44[0x10];
    int hoverIndex;                 // +0x54
    int columnCount;                // +0x58
    int pad5C;                      // +0x5C
    int scrollX;                    // +0x60
    int scrollY;                    // +0x64
    unsigned char pad68[0x10];
    int maxItemWidth;               // +0x78
    int maxItemHeight;              // +0x7C
    unsigned char pad80[0x14];
    UIListItem *itemHead;           // +0x94

    UIListItem *GetItemAt(int index) {
        UIListItem *node = itemHead;
        while (node != 0 && index != 0) {
            node = node->next;
            index--;
        }
        return node;
    }

    void UpdateTooltip() {
        if (tooltipEnabled) {
            strcpy(g_uiTooltipBuffer, defaultTooltip);
            UIListItem *item = GetItemAt(hoverIndex);
            if (item != 0) {
                strcpy(g_uiTooltipBuffer, item->GetTooltipText());
            }
            if (strlen(g_uiTooltipBuffer) != 0) {
                g_uiManager->SetTooltipText(g_uiTooltipBuffer);
            } else {
                g_uiManager->SetTooltipText(defaultTooltip);
            }
        }
    }

    void UpdateHoveredItem(UIInputEvent *inputEvent);
};

void UIListBox::UpdateHoveredItem(UIInputEvent *inputEvent) {
    int x = inputEvent->x;
    int y = inputEvent->y;

    if (x < viewX) {
        x = viewX;
    }
    if (y < viewY) {
        y = viewY;
    }
    if (x > viewX + viewWidth) {
        x = viewX + viewWidth;
    }
    if (y > viewY + viewHeight) {
        y = viewY + viewHeight;
    }

    int col = (x + scrollX - viewX) / maxItemWidth;
    int row = (y + scrollY - viewY) / maxItemHeight;
    int newHoverIndex = columnCount * row + col;

    if (hoverIndex != newHoverIndex) {
        if (!IsHidden()) {
            int oldHover = hoverIndex;
            hoverIndex = -1;
            if (oldHover != -1) {
                RedrawItem(0, oldHover);
            }
            hoverIndex = newHoverIndex;
            RedrawItem(0, newHoverIndex);
            UpdateTooltip();
        } else {
            hoverIndex = newHoverIndex;
        }
    }
}
