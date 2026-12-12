#ifndef DR_UI_LISTBOX_LAYOUT_H
#define DR_UI_LISTBOX_LAYOUT_H

#include "dr_types.h"
/*
 * Canonical shared UIListBox / UIListSelectionList / UIListItemList layout and
 * extern declarations for the 'uilistbox' owner-cluster VC4.2 /GX C++ EH
 * lifetime routines in GOG 2.1.0.46 DKREIGN.EXE:
 *   - 0x163e70  ??_GMmInternetListBox@@UAEPAXI@Z
 *               full EH extent 98 B [0x163e70, 0x163ed2), handler 0x163ec0,
 *               FuncInfo 0x1be058 (40 B, maxState=1):
 *                 state 0 -> 0x163eca (this+0x00 ??1UIListBox@@QAE@XZ 0x163ee0)
 *               deallocates via ??3@YAXPAX@Z (RVA 0xdcce0, src/recovery_dcce0.cpp).
 *   - 0x163ee0  ??1UIListBox@@QAE@XZ
 *               full EH extent 130 B [0x163ee0, 0x163f62), handler 0x163f50,
 *               FuncInfo 0x1be080 (56 B, maxState=3):
 *                 state 2 -> 0x163f34 (this+0x94 ??1UIListItemList@@QAE@XZ      0x163fd0)
 *                 state 1 -> 0x163f42 (this+0x88 ??1UIListSelectionList@@QAE@XZ 0x163f70)
 *                 state 0 -> 0x163f5a (this+0x00 ??1Panel@@QAE@XZ               0xe6100)
 *
 * Consolidates shared PanelLink/PanelRect/PanelPoint/Panel/IncrementPanel base
 * owners from include/panel_layout.h with verified UIListBox member offsets
 * across admitted anchor TUs (src/ui_listbox_ctor.cpp, src/recovery_163f70.cpp,
 * src/recovery_163fd0.cpp, src/recovery_153780.cpp, src/uilistbox_scroll_by.cpp,
 * src/uilistbox_clear_items.cpp, src/uilistbox_show_tooltip.cpp,
 * src/uilistbox_get_random_selected_item.cpp,
 * src/uilistbox_get_random_selected_index.cpp, src/editor_item_helper.cpp,
 * src/recovery_1a1d70.cpp, src/ui_list_box_update_items.cpp,
 * src/recovery_1a1ef0.cpp) while leaving existing anchor sources untouched so
 * pinned VC4.2 codegen is preserved.
 */

#include <stddef.h>
#include "panel_layout.h"

struct UIListItem;

/*
 * Intrusive doubly-linked list of selected UIListItem pointers (size 0x0c).
 *   dtor: ??1UIListSelectionList@@QAE@XZ (RVA 0x163f70, src/recovery_163f70.cpp)
 */
struct UIListSelectionListLayout {
    UIListItem *head; /* +0x00 */
    UIListItem *tail; /* +0x04 */
    int count;        /* +0x08 */
};

/*
 * Intrusive doubly-linked list of owned UIListItem pointers (size 0x0c).
 *   dtor: ??1UIListItemList@@QAE@XZ (RVA 0x163fd0, src/recovery_163fd0.cpp)
 */
struct UIListItemListLayout {
    UIListItem *head; /* +0x00 */
    UIListItem *tail; /* +0x04 */
    int count;        /* +0x08 */
};

/*
 * Canonical UIListBox control (size 0xa4).
 *   primary vtable:   _g_uiListBoxVtable     (RVA 0x1b33d8) at +0x00
 *   secondary vtable: _g_uiListBoxRectVtable (RVA 0x1b33d0) at +0x10
 *   ctor:   ??0UIListBox@@QAE@PBDPAXABUUiBounds@@ABUUiPoint@@H11@Z
 *           (RVA 0x1a0a40, src/ui_listbox_ctor.cpp)
 *   dtor:   ??1UIListBox@@QAE@XZ
 *           (RVA 0x163ee0, held VC4.2 /GX EH)
 *   sddtor: ??_GMmInternetListBox@@UAEPAXI@Z
 *           (RVA 0x163e70, held VC4.2 /GX EH)
 */
struct UIListBoxLayout : PanelLayout {
    unsigned int drawBorder : 1;               /* +0x48 bit 0 (0x001) */
    unsigned int autoSelect : 1;               /* +0x48 bit 1 (0x002) */
    unsigned int selectable : 1;               /* +0x48 bit 2 (0x004) */
    unsigned int multiSelect : 1;              /* +0x48 bit 3 (0x008) */
    unsigned int sortMode : 2;                 /* +0x48 bits 4..5 (0x030) */
    unsigned int dragMode : 2;                 /* +0x48 bits 6..7 (0x0c0) */
    unsigned int clearCellBg : 1;              /* +0x48 bit 8 (0x100) */
    unsigned int scrollDirty : 1;              /* +0x48 bit 9 (0x200) */
    int anchorIndex;                           /* +0x4c */
    int selectedIndex;                         /* +0x50 */
    int hoverIndex;                            /* +0x54 */
    int listMode;                              /* +0x58 */
    PanelPointLayout scrollPos;                /* +0x5c..+0x67 */
    PanelPointLayout scrollMax;                /* +0x68..+0x73 */
    PanelPointLayout cellSize;                 /* +0x74..+0x7f */
    IncrementPanelLayout *verticalScrollBar;   /* +0x80 */
    IncrementPanelLayout *horizontalScrollBar; /* +0x84 */
    UIListSelectionListLayout selectedItems;   /* +0x88..+0x93 */
    UIListItemListLayout items;                /* +0x94..+0x9f */
    UIListItem *emptyItem;                     /* +0xa0 */
};

extern "C" {
extern const void *g_uiListBoxRectVtable[]; /* RVA 0x1b33d0 */
extern const void *g_uiListBoxVtable[];     /* RVA 0x1b33d8 */
}

/* Compile-time size and offset assertions matching GOG 2.1.0.46 DKREIGN.EXE. */
DR_I386_SIZE_CHECK(DrUIListSelectionListSizeCheck, sizeof(UIListSelectionListLayout) == 0x0c);
DR_I386_SIZE_CHECK(DrUIListItemListSizeCheck, sizeof(UIListItemListLayout) == 0x0c);
DR_I386_SIZE_CHECK(DrUIListBoxSizeCheck, sizeof(UIListBoxLayout) == 0xa4);
DR_I386_SIZE_CHECK(DrUIListBoxAnchorOffCheck, offsetof(UIListBoxLayout, anchorIndex) == 0x4c);
DR_I386_SIZE_CHECK(DrUIListBoxSelectedOffCheck, offsetof(UIListBoxLayout, selectedIndex) == 0x50);
DR_I386_SIZE_CHECK(DrUIListBoxHoverOffCheck, offsetof(UIListBoxLayout, hoverIndex) == 0x54);
DR_I386_SIZE_CHECK(DrUIListBoxScrollPosOffCheck, offsetof(UIListBoxLayout, scrollPos) == 0x5c);
DR_I386_SIZE_CHECK(DrUIListBoxScrollMaxOffCheck, offsetof(UIListBoxLayout, scrollMax) == 0x68);
DR_I386_SIZE_CHECK(DrUIListBoxCellSizeOffCheck, offsetof(UIListBoxLayout, cellSize) == 0x74);
DR_I386_SIZE_CHECK(DrUIListBoxVScrollOffCheck, offsetof(UIListBoxLayout, verticalScrollBar) == 0x80);
DR_I386_SIZE_CHECK(DrUIListBoxHScrollOffCheck, offsetof(UIListBoxLayout, horizontalScrollBar) == 0x84);
DR_I386_SIZE_CHECK(DrUIListBoxSelectedItemsOffCheck, offsetof(UIListBoxLayout, selectedItems) == 0x88);
DR_I386_SIZE_CHECK(DrUIListBoxItemsOffCheck, offsetof(UIListBoxLayout, items) == 0x94);
DR_I386_SIZE_CHECK(DrUIListBoxEmptyItemOffCheck, offsetof(UIListBoxLayout, emptyItem) == 0xa0);

#endif /* DR_UI_LISTBOX_LAYOUT_H */
