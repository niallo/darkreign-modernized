// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x1a1460, 0x1a16c5) (613 bytes)
// Provisional queue symbol: provisional_sub_1a1460
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Caller evidence:
// - 0x1a17f0 (UI list input handler) calls 0x1a1460 at 0x1a187d (toggle=1) and
//   0x1a188d (toggle=0) with `this` in ECX, stack args (toggleMode, inputEvent,
//   eventCode), callee cleanup `ret 0xc`.
//
// Callee evidence:
// - 0x1a13d0 (UIListBox::DispatchItemEvent) called at 0x1a1567 with `this` in
//   ECX, stack args (item, inputEvent, eventCode), callee cleanup `ret 0xc`.

struct UIListItem {
    void *vtable;           // +0x00
    UIListItem *next;       // +0x04
    unsigned char pad08[0x18];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_32_0[4];
#endif
    unsigned int flags;     // +0x20 (0x01=selected, 0x02=disabled, 0x04=dirty)
};

enum UIListFlags {
    UILIST_FLAG_SELECTABLE     = 0x04,
    UILIST_FLAG_MULTI_SELECT   = 0x08,
    UILIST_FLAG_DRAG_SELECT    = 0x40,
    UILIST_FLAG_DRAG_DESELECT  = 0x80,
    UILIST_FLAG_DRAG_MASK      = 0xC0
};

enum UIListItemFlags {
    UILIST_ITEM_SELECTED = 0x01,
    UILIST_ITEM_DISABLED = 0x02,
    UILIST_ITEM_DIRTY    = 0x04
};

class UIListBox {
public:
    virtual void VSlot00();                                      // +0x00
    virtual void NotifyEvent(int eventId, void *inputEvent);     // +0x04
    virtual void VSlot08();                                      // +0x08
    virtual void VSlot0C();                                      // +0x0C
    virtual void VSlot10();                                      // +0x10
    virtual void VSlot14();                                      // +0x14
    virtual void VSlot18();                                      // +0x18
    virtual void VSlot1C();                                      // +0x1C
    virtual void VSlot20();                                      // +0x20
    virtual void VSlot24();                                      // +0x24
    virtual void VSlot28();                                      // +0x28
    virtual void VSlot2C();                                      // +0x2C
    virtual void VSlot30();                                      // +0x30
    virtual void VSlot34();                                      // +0x34
    virtual void VSlot38();                                      // +0x38
    virtual void RedrawItem(int flag, int itemIndex);            // +0x3C
    virtual void VSlot40();                                      // +0x40
    virtual void VSlot44();                                      // +0x44
    virtual void VSlot48();                                      // +0x48
    virtual void VSlot4C();                                      // +0x4C
    virtual void VSlot50();                                      // +0x50
    virtual void VSlot54();                                      // +0x54
    virtual void VSlot58();                                      // +0x58
    virtual void RedrawAll();                                    // +0x5C

    unsigned char pad04[0x44];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_72_0[8];
#endif
    unsigned int flags;         // +0x48
    int unknown4C;              // +0x4C
    int selectedIndex;          // +0x50
    int hoverIndex;             // +0x54
    unsigned char pad58[0x3C];
    UIListItem *itemHead;       // +0x94

    // Direct callee at retail RVA 0x1a13d0 (not yet bound in config/bindings.json).
    void DispatchItemEvent(UIListItem *item, void *inputEvent, int eventCode);

    // Inline list helpers observed in retail codegen at 0x1a1486, 0x1a14c8, 0x1a1510.
    UIListItem *GetItemAt(int index) {
        UIListItem *node = itemHead;
        while (node != 0 && index != 0) {
            node = node->next;
            index--;
        }
        return node;
    }

    static UIListItem *NextItem(UIListItem *node) {
        return node != 0 ? node->next : 0;
    }

    void SelectHoveredItem(int toggleMode, void *inputEvent, int eventCode);
};

void UIListBox::SelectHoveredItem(int toggleMode, void *inputEvent, int eventCode) {
    int isDisabled = 0;
    int prevSelected = selectedIndex;

    if (prevSelected == hoverIndex && (flags & UILIST_FLAG_DRAG_MASK) != 0) {
        return;
    }

    UIListItem *hoveredItem = GetItemAt(hoverIndex);
    if (hoveredItem != 0 && (hoveredItem->flags & UILIST_ITEM_DISABLED) != 0) {
        isDisabled = 1;
    }

    if (!toggleMode && (flags & UILIST_FLAG_MULTI_SELECT) == 0) {
        UIListItem *targetItem = GetItemAt(hoverIndex);
        if (targetItem != 0 && (targetItem->flags & UILIST_ITEM_DISABLED) == 0) {
            int anyCleared = 0;
            UIListItem *node = itemHead;
            while (node != 0) {
                if ((node->flags & UILIST_ITEM_SELECTED) != 0) {
                    anyCleared = 1;
                    node->flags &= ~UILIST_ITEM_SELECTED;
                    node->flags |= UILIST_ITEM_DIRTY;
                }
                node = NextItem(node);
            }

            if (anyCleared != 0) {
                selectedIndex = -1;
                RedrawAll();
            } else if (selectedIndex != -1) {
                int oldSelected = selectedIndex;
                selectedIndex = -1;
                RedrawItem(0, oldSelected);
            }

            selectedIndex = hoverIndex;
            if ((flags & UILIST_FLAG_SELECTABLE) != 0) {
                targetItem->flags |= UILIST_ITEM_SELECTED;
            }
            DispatchItemEvent(targetItem, inputEvent, eventCode);
            RedrawItem(0, selectedIndex);
            flags = (flags & ~UILIST_FLAG_DRAG_DESELECT) | UILIST_FLAG_DRAG_SELECT;
        }
    } else if ((flags & UILIST_FLAG_SELECTABLE) != 0 && hoveredItem != 0) {
        unsigned int dragState = flags & UILIST_FLAG_DRAG_MASK;
        if (dragState == 0) {
            if (isDisabled == 0) {
                if ((hoveredItem->flags & UILIST_ITEM_SELECTED) != 0) {
                    hoveredItem->flags &= ~UILIST_ITEM_SELECTED;
                    flags = (flags & ~UILIST_FLAG_DRAG_SELECT) | UILIST_FLAG_DRAG_DESELECT;
                    int oldSelected = selectedIndex;
                    selectedIndex = -1;
                    if (oldSelected != -1) {
                        RedrawItem(0, oldSelected);
                    }
                    RedrawItem(0, hoverIndex);
                } else {
                    hoveredItem->flags |= UILIST_ITEM_SELECTED;
                    flags = (flags & ~UILIST_FLAG_DRAG_DESELECT) | UILIST_FLAG_DRAG_SELECT;
                    int oldSelected = selectedIndex;
                    selectedIndex = hoverIndex;
                    if (oldSelected != -1) {
                        RedrawItem(0, oldSelected);
                    }
                    RedrawItem(0, hoverIndex);
                }
            }
        } else if (dragState == UILIST_FLAG_DRAG_SELECT) {
            if (isDisabled == 0) {
                hoveredItem->flags |= UILIST_ITEM_SELECTED;
                int oldSelected = selectedIndex;
                selectedIndex = hoverIndex;
                if (oldSelected != -1) {
                    RedrawItem(0, oldSelected);
                }
                RedrawItem(0, hoverIndex);
            }
        } else if (dragState == UILIST_FLAG_DRAG_DESELECT) {
            if (isDisabled == 0) {
                hoveredItem->flags &= ~UILIST_ITEM_SELECTED;
                int oldSelected = selectedIndex;
                selectedIndex = hoverIndex;
                if (oldSelected != -1) {
                    RedrawItem(0, oldSelected);
                }
                RedrawItem(0, hoverIndex);
            }
        }
    }

    if (selectedIndex != prevSelected) {
        NotifyEvent(12, inputEvent);
    }
}
