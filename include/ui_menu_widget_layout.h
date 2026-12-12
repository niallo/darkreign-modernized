#ifndef DARKREIGN_UI_MENU_WIDGET_LAYOUT_H
#define DARKREIGN_UI_MENU_WIDGET_LAYOUT_H

/*
 * Canonical shared memory-layout header for the UiMenuWidget owner cluster.
 *
 * Promoted during consumer dependency/evidence pass 1796568877642125000-4ffcc587
 * as an additive layout reference alongside the existing opaque anchor headers
 * (include/ui_menu_widget.h, include/ui_bitmap.h, include/editor_directory_item_layout.h)
 * so already-admitted VC4.2 anchor translation units remain completely untouched.
 *
 * Retail evidence (GOG 2.1.0.46 DKREIGN.EXE, decoded build/game.pe SHA-256
 * c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90):
 *   - 0xec4a0  ??1UiMenuWidget@@QAE@XZ [0xec4a0, 0xec4e9) (73 B; FuncInfo 0x1b4e68, maxState 1)
 *   - 0x1539c0 ??0EditorPrivateDirItem@@QAE@PAXPAUUiPaletteSpec@@PAUEditorString@@H@Z
 *              [0x1539c0, 0x153bb8) (504 B; FuncInfo 0x1bc820, maxState 8)
 *   - 0x153d00 ??0LockedSessionRow@@QAE@PAXPBX@Z [0x153d00, 0x153f53) (595 B; FuncInfo 0x1bc880, maxState 9)
 *   - 0x15c9a0 @ANetLobby_EnumSessionsCallback@4 [0x15c9a0, 0x15cb11) (369 B; FuncInfo 0x1bd4f8, maxState 2)
 *   - Admitted anchors:
 *       0x1726e0 ??0UiMenuWidget@@QAE@XZ
 *       0x1537c0 ??0EditorPrivateDirItem@@QAE@PAXPAUUiPaletteSpec@@PADH@Z
 *       0x1544d0 ??0ANetSessionItem@@QAE@PAXPBX@Z
 *       0x1a5a30 ??0EditorDirectoryItem@@QAE@PAXPAUUiPaletteSpec@@PAD@Z
 *       0x1a5b90 ??0UiStatusDialog@@QAE@PAXPAUUiPaletteSpec@@PAUEditorString@@@Z
 */

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct UiListNodeLayout {
    void *vtable;                  /* +0x00: base 0x1b2794; dtor 0xe5f90 */
    struct UiListNodeLayout *next; /* +0x04 */
    struct UiListNodeLayout *prev; /* +0x08 */
} UiListNodeLayout;                /* size 0x0c */

typedef struct UiBoundsLayout {
    void *vtable; /* +0x00: base 0x1b2780 */
    int x;        /* +0x04 */
    int y;        /* +0x08 */
    int width;    /* +0x0c */
    int height;   /* +0x10 */
} UiBoundsLayout; /* size 0x14 */

/*
 * UiMenuWidget: multiple inheritance of UiListNode (+0x00) and UiBounds (+0x0c),
 * followed by packed flag bitfield at +0x20 (bit 0 hovered, bit 1 selected,
 * bit 2 visible) and reserved dword at +0x24.
 * Base vtables: 0x1b2a48 (primary) / 0x1b2a40 (bounds secondary).
 */
typedef struct UiMenuWidgetLayout {
    UiListNodeLayout listNode;     /* +0x00..+0x0b */
    UiBoundsLayout bounds;         /* +0x0c..+0x1f */
    unsigned int widgetFlags;      /* +0x20: bit0 hovered, bit1 selected, bit2 visible */
    unsigned int widgetReserved24; /* +0x24 */
} UiMenuWidgetLayout;              /* size 0x28 */

typedef struct UiPanelLinkLayout {
    void *paletteRemap;      /* +0x00: default _g_uiPanelDefaultRemap (0x36a000) */
    unsigned int remapState; /* +0x04 */
} UiPanelLinkLayout;         /* size 0x08 */

typedef struct UiEditorStringLayout {
    void *data;   /* +0x00 */
    int length;   /* +0x04 */
    int capacity; /* +0x08 */
} UiEditorStringLayout; /* size 0x0c */

/*
 * UiBitmap: derived from UiBounds (+0x00, vtable 0x1b2788).
 * Ctors: 0x14e060 (default), 0xe5c70 (from EditorString); assign 0xe5d40; dtor 0xdce00.
 */
typedef struct UiBitmapLayout {
    UiBoundsLayout bounds;       /* +0x00..+0x13 */
    UiEditorStringLayout name;   /* +0x14..+0x1f */
    void *surface;               /* +0x20 */
    unsigned int flags;          /* +0x24: bit0 loaded, bit1 secondary flag */
    UiPanelLinkLayout panelLink; /* +0x28..+0x2f */
} UiBitmapLayout;                /* size 0x30 */

/*
 * EditorPrivateDirItem: derived from EditorDirectoryItem / UiStatusDialog (0x44 B;
 * ctors 0x1a5a30 and 0x1a5b90 share identical vtables 0x1b34e8 / 0x1b34e0 and dtor 0x14dc70).
 * Derived vtables: _g_editorPrivateDirItemVtable (0x1b3120) /
 * _g_editorPrivateDirItemBoundsVtable (0x1b3118).
 * Ctors: 0x1537c0 (char * label, uses _g_editorPrivateIconName 0x208bd0) and
 *        0x1539c0 (EditorString * label, uses _g_editorPrivateDirItemIconName 0x208bdc).
 */
typedef struct EditorPrivateDirItemLayout {
    UiMenuWidgetLayout widget;  /* +0x00..+0x27 */
    void *style;                /* +0x28 */
    void *palette;              /* +0x2c: UiPaletteSpec * */
    UiEditorStringLayout label; /* +0x30..+0x3b */
    int reserved3c;             /* +0x3c */
    int stateFlags40;           /* +0x40 */
    UiBitmapLayout privateIcon; /* +0x44..+0x73 */
    int isPrivate;              /* +0x74 */
} EditorPrivateDirItemLayout;   /* size 0x78 */

/*
 * ANetSessionInfo: 95-byte (0x5f) session descriptor copied verbatim by
 * 0x153d00 (LockedSessionRow), 0x1544d0 (ANetSessionItem), and 0x15c9a0
 * (@ANetLobby_EnumSessionsCallback@4). Session identity key is the 16-bit
 * word at +0x0f.
 */
#pragma pack(push, 1)
typedef struct ANetSessionInfoLayout {
    unsigned char prefix[0x0f];  /* +0x00..+0x0e */
    unsigned short sessionId;    /* +0x0f..+0x10 */
    unsigned char payload[0x4e]; /* +0x11..+0x5e */
} ANetSessionInfoLayout;         /* size 0x5f (95 B) */
#pragma pack(pop)

/*
 * LockedSessionRow: 0xbc-byte (188 B) unjoinable session list item allocated
 * at 0x15cab8 in @ANetLobby_EnumSessionsCallback@4 (0x15c9a0) and constructed
 * by ??0LockedSessionRow@@QAE@PAXPBX@Z (0x153d00).
 * Vtables: _g_lockedRowTable (0x1b3150) / _g_lockedRowBoundsTable (0x1b3148).
 * Bounds initialized to width=0xb2 (178), height=0x10 (16); padlockIcon loaded
 * from _g_lockedSessionPadlockName (0x208be8 = "padlock.bmp") at 16x16.
 */
typedef struct LockedSessionRowLayout {
    UiMenuWidgetLayout widget;         /* +0x00..+0x27 */
    void *itemStyle;                   /* +0x28: _g_anetSessionListStyle (0x30f460) */
    UiBitmapLayout padlockIcon;        /* +0x2c..+0x5b */
    ANetSessionInfoLayout sessionInfo; /* +0x5c..+0xba (sessionId at +0x6b) */
    unsigned char padBb;               /* +0xbb */
} LockedSessionRowLayout;              /* size 0xbc */

/*
 * ANetSessionItem: 0x14c-byte (332 B) joinable session list item allocated
 * at 0x15ca15 in @ANetLobby_EnumSessionsCallback@4 (0x15c9a0) and constructed
 * by admitted ??0ANetSessionItem@@QAE@PAXPBX@Z (0x1544d0).
 * Vtables: 0x1b31f8 / 0x1b31f0.
 */
typedef struct ANetSessionItemLayout {
    UiMenuWidgetLayout widget;         /* +0x00..+0x27 */
    void *itemStyle;                   /* +0x28: _g_anetSessionListStyle (0x30f460) */
    UiBitmapLayout icons[4];           /* +0x2c..+0xeb */
    ANetSessionInfoLayout sessionInfo; /* +0xec..+0x14a (sessionId at +0xfb) */
    unsigned char pad14b;              /* +0x14b */
} ANetSessionItemLayout;               /* size 0x14c */

/*
 * ANetSessionListReceiver: shared list container shape observed at
 * _g_activeNetGameList (0x30f69c) and _g_anetUnjoinableSessionList (0x30f698)
 * in @ANetLobby_EnumSessionsCallback@4 (0x15c9a0):
 *   - vtable slot +0x50 (index 20): AppendItem(UiListNodeLayout *item)
 *   - +0x94: head pointer to intrusive UiListNodeLayout chain (walked via +0x04)
 */
typedef struct ANetSessionListReceiverLayout {
    void **vtable;               /* +0x00: slot +0x50 appends item */
    unsigned char reserved04[0x90];
    UiListNodeLayout *firstChild; /* +0x94 */
} ANetSessionListReceiverLayout;

#define UI_MENU_WIDGET_STATIC_ASSERT(name, cond) \
    typedef char ui_menu_widget_assert_##name[(cond) ? 1 : -1]

UI_MENU_WIDGET_STATIC_ASSERT(list_node_size, sizeof(UiListNodeLayout) == 0x0c);
UI_MENU_WIDGET_STATIC_ASSERT(bounds_size, sizeof(UiBoundsLayout) == 0x14);
UI_MENU_WIDGET_STATIC_ASSERT(menu_widget_size, sizeof(UiMenuWidgetLayout) == 0x28);
UI_MENU_WIDGET_STATIC_ASSERT(menu_widget_bounds_off, offsetof(UiMenuWidgetLayout, bounds) == 0x0c);
UI_MENU_WIDGET_STATIC_ASSERT(menu_widget_flags_off, offsetof(UiMenuWidgetLayout, widgetFlags) == 0x20);
UI_MENU_WIDGET_STATIC_ASSERT(panel_link_size, sizeof(UiPanelLinkLayout) == 0x08);
UI_MENU_WIDGET_STATIC_ASSERT(editor_string_size, sizeof(UiEditorStringLayout) == 0x0c);
UI_MENU_WIDGET_STATIC_ASSERT(bitmap_size, sizeof(UiBitmapLayout) == 0x30);
UI_MENU_WIDGET_STATIC_ASSERT(bitmap_name_off, offsetof(UiBitmapLayout, name) == 0x14);
UI_MENU_WIDGET_STATIC_ASSERT(bitmap_flags_off, offsetof(UiBitmapLayout, flags) == 0x24);
UI_MENU_WIDGET_STATIC_ASSERT(bitmap_panel_link_off, offsetof(UiBitmapLayout, panelLink) == 0x28);
UI_MENU_WIDGET_STATIC_ASSERT(private_dir_item_size, sizeof(EditorPrivateDirItemLayout) == 0x78);
UI_MENU_WIDGET_STATIC_ASSERT(private_dir_item_icon_off, offsetof(EditorPrivateDirItemLayout, privateIcon) == 0x44);
UI_MENU_WIDGET_STATIC_ASSERT(private_dir_item_flag_off, offsetof(EditorPrivateDirItemLayout, isPrivate) == 0x74);
UI_MENU_WIDGET_STATIC_ASSERT(anet_session_info_size, sizeof(ANetSessionInfoLayout) == 0x5f);
UI_MENU_WIDGET_STATIC_ASSERT(anet_session_info_id_off, offsetof(ANetSessionInfoLayout, sessionId) == 0x0f);
UI_MENU_WIDGET_STATIC_ASSERT(locked_session_row_size, sizeof(LockedSessionRowLayout) == 0xbc);
UI_MENU_WIDGET_STATIC_ASSERT(locked_session_row_icon_off, offsetof(LockedSessionRowLayout, padlockIcon) == 0x2c);
UI_MENU_WIDGET_STATIC_ASSERT(locked_session_row_info_off, offsetof(LockedSessionRowLayout, sessionInfo) == 0x5c);
UI_MENU_WIDGET_STATIC_ASSERT(anet_session_item_size, sizeof(ANetSessionItemLayout) == 0x14c);
UI_MENU_WIDGET_STATIC_ASSERT(anet_session_item_icons_off, offsetof(ANetSessionItemLayout, icons) == 0x2c);
UI_MENU_WIDGET_STATIC_ASSERT(anet_session_item_info_off, offsetof(ANetSessionItemLayout, sessionInfo) == 0xec);
UI_MENU_WIDGET_STATIC_ASSERT(anet_list_receiver_first_child_off, offsetof(ANetSessionListReceiverLayout, firstChild) == 0x94);

#undef UI_MENU_WIDGET_STATIC_ASSERT

#ifdef __cplusplus
}
#endif

#endif /* DARKREIGN_UI_MENU_WIDGET_LAYOUT_H */
