#ifndef DR_EDITOR_DIRECTORY_ITEM_LAYOUT_H
#define DR_EDITOR_DIRECTORY_ITEM_LAYOUT_H

/*
 * Canonical shared layout header for the `editordirectoryitem` owner cluster.
 * Target: GOG 2.1.0.46 DKREIGN.EXE
 * Decoded image SHA-256:
 *   c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
 *
 * Evidence summary (pass 1796565236523957000-19db2a83):
 * - Admitted VC4.2 /GX anchors establishing the 0x44-byte base class layout:
 *     * 0x1a5a30 (350 B, src/editor_directory_item_ctor.cpp):
 *         ??0EditorDirectoryItem@@QAE@PAXABUEditorString@@@Z
 *     * 0x1a5b90 (366 B, src/ui_status_dialog_ctor.cpp):
 *         ??0UiStatusDialog@@QAE@PAXPAUUiPaletteSpec@@PAUEditorString@@@Z
 *   Both constructors install the exact same primary vtable
 *   `_g_uiStatusDialogVtable` (0x1b34e8, 9 slots; slot +0x00 = 0x1a6560) and
 *   bounds vtable `_g_uiStatusDialogBoundsVtable` (0x1b34e0, 2 slots), proving
 *   `EditorDirectoryItem` and `UiStatusDialog` are overloaded constructors of
 *   the same 0x44-byte class whose non-deleting destructor is 0x14dc70
 *   (`??1EditorDirectoryItem@@QAE@XZ` / `??1UiStatusDialog@@QAE@XZ`) and whose
 *   scalar deleting destructor is 0x1a6560 (full VC4.2 EH extent 122 B:
 *   [0x1a6560, 0x1a65da), primary body 93 B + 29 B EH funclets/handler).
 * - Derived subclasses sharing the 0x44-byte EditorDirectoryItem base:
 *     * MmChatLineItem (0x48 B, +0x44 lineState/controlId):
 *         vtables `_g_mmChatLineItemVtable` (0x1b2f68, slot +0x00 = 0x14dc00,
 *         slot +0x1c = 0x14e400) and `_g_mmChatLineItemBoundsVtable` (0x1b2f60);
 *         constructed in 0x1498b0 (`@MultiMenuChat_AppendLine@4`) and 0x14bd10
 *         (`@MultiMenuChat_UpdateTechLevelDescription@0`).
 *     * EditorPrivateDirItem (0x78 B, +0x44..+0x73 UiBitmap, +0x74 isPrivate):
 *         vtables `_g_editorPrivateDirItemVtable` (0x1b3120) and
 *         `_g_editorPrivateDirItemBoundsVtable` (0x1b3118);
 *         admitted at 0x1537c0 (src/editor_private_dir_item_ctor.cpp).
 *     * EditorDirectoryButton (0x104 B, 4x 0x30-byte UiBitmap at +0x44..+0x103):
 *         admitted scalar deleting dtor at 0x14dce0
 *         (src/editor_directory_button_scalar_deleting_dtor.cpp).
 * - List receivers and globals used across the 4 held units:
 *     * `_g_mmChatLineList` (0x30f508): list window with vtable +0x50 append,
 *       +0x60 clear, +0x10 bounds subobject, +0x94 firstChild (0x1498b0, 0x14bd10).
 *     * `_g_multiMenuIpxListWindow` (0x30fba0): list window with vtable +0x4c
 *       append (0x172b60) and +0x60 clear (0x172af0).
 *     * `_g_provisional_30f200` / `_provisional_mapInfoHeader_30f200` (0x30f200):
 *       map info header with `short techLevel` at +0x22 (RVA 0x30f222;
 *       sign-extended via `movsx eax, word ptr [0x70f222]` at 0x14bf22 in
 *       0x14bd10 and clamped [40, 90] in 0x1251e0; interior struct field,
 *       not an independent global binding).
 *     * 0x172b60 callback ABI note: `config/bindings.json` currently binds
 *       0x172b60 as `_MultiMenuIpx_AddEnumPlayer` (used by admitted caller
 *       `src/recovery_172af0.cpp` via `NetSession_ForEachEnumPlayer`), while
 *       retail 0x172b60 expects `EdiNetSessionEnumPlayerLayout *` in ECX
 *       (`__fastcall`, `@MultiMenuIpx_AddEnumPlayer@4`, `ret 0`).
 *
 * This header is additive and intentionally does not alter existing minimal
 * headers included by already-admitted VC4.2 anchor TUs.
 */

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Canonical vtables and globals already bound in config/bindings.json */
extern const void *g_uiListNodeVtable[];               /* RVA 0x1b2794 */
extern const void *rectMethods[];                  /* RVA 0x1b2780 */
extern const void *g_uiMenuWidgetVtable[];             /* RVA 0x1b2a48 */
extern const void *g_uiMenuWidgetBoundsVtable[];       /* RVA 0x1b2a40 */
extern const void *g_uiStatusDialogBoundsVtable[];     /* RVA 0x1b34e0 (2 slots) */
extern const void *g_uiStatusDialogVtable[];           /* RVA 0x1b34e8 (9 slots; [0]=0x1a6560) */
extern const void *g_mmChatLineItemBoundsVtable[];     /* RVA 0x1b2f60 (2 slots) */
extern const void *g_mmChatLineItemVtable[];           /* RVA 0x1b2f68 (9 slots; [0]=0x14dc00) */
extern const void *g_editorPrivateDirItemBoundsVtable[]; /* RVA 0x1b3118 */
extern const void *g_editorPrivateDirItemVtable[];     /* RVA 0x1b3120 */
extern unsigned char g_paletteRemaps[];                /* RVA 0x36a000 */

#ifdef __cplusplus
}
#endif

typedef struct EdiEditorStringLayout {
    char *data;                /* +0x00 */
    unsigned int capacity;     /* +0x04 */
    unsigned int length;       /* +0x08 */
} EdiEditorStringLayout;       /* size 0x0c */

typedef struct EdiUiListNodeLayout {
    const void **vtable;       /* +0x00 (_g_uiListNodeVtable 0x1b2794) */
    struct EdiUiListNodeLayout *next; /* +0x04 */
    struct EdiUiListNodeLayout *prev; /* +0x08 */
} EdiUiListNodeLayout;         /* size 0x0c */

typedef struct EdiUiBoundsLayout {
    const void **vtable;       /* +0x00 (_menuBoundsTable 0x1b2780) */
    int x;                     /* +0x04 */
    int y;                     /* +0x08 */
    int width;                 /* +0x0c */
    int height;                /* +0x10 */
} EdiUiBoundsLayout;           /* size 0x14 */

typedef struct EdiUiMenuWidgetLayout {
    EdiUiListNodeLayout node;  /* +0x00..+0x0b */
    EdiUiBoundsLayout bounds;  /* +0x0c..+0x1f */
    unsigned int widgetFlags;  /* +0x20 (bit0=hovered, bit1=selected, bit2=visible) */
    int widgetReserved24;      /* +0x24 */
} EdiUiMenuWidgetLayout;       /* size 0x28 */

typedef struct EdiUiPanelLinkLayout {
    unsigned char *paletteRemap; /* +0x00 (_g_paletteRemaps 0x36a000) */
    int remapState;              /* +0x04 */
} EdiUiPanelLinkLayout;          /* size 0x08 */

typedef struct EdiFontStyleLayout {
    const unsigned char *paletteBase; /* +0x00 */
    int paletteOffset;                /* +0x04 */
    int fontIndex;                    /* +0x08 */
} EdiFontStyleLayout;                 /* size 0x0c */

/*
 * Canonical 0x44-byte base class shared by:
 *   - EditorDirectoryItem (ctor 0x1a5a30)
 *   - UiStatusDialog      (ctor 0x1a5b90)
 *   - Non-deleting dtor   0x14dc70
 *   - Scalar deleting dtor 0x1a6560 (122 B full VC4.2 EH extent)
 */
typedef struct EdiEditorDirectoryItemLayout {
    EdiUiMenuWidgetLayout widget;  /* +0x00..+0x27 */
    EdiEditorStringLayout label;   /* +0x28..+0x33 */
    EdiFontStyleLayout *fontStyle; /* +0x34 */
    EdiUiPanelLinkLayout panelLink;/* +0x38..+0x3f */
    unsigned int activeFlags;      /* +0x40 (bit0=highlightEnabled/active) */
} EdiEditorDirectoryItemLayout;    /* size 0x44 */

/*
 * Derived 0x48-byte chat-line / description item constructed in
 * 0x1498b0 (@MultiMenuChat_AppendLine@4) and
 * 0x14bd10 (@MultiMenuChat_UpdateTechLevelDescription@0).
 */
typedef struct EdiMmChatLineItemLayout {
    EdiEditorDirectoryItemLayout base; /* +0x00..+0x43 */
    int lineState;                     /* +0x44 (chat line state / control id) */
} EdiMmChatLineItemLayout;             /* size 0x48 */

/*
 * Chat line list receiver (`_g_mmChatLineList` at RVA 0x30f508).
 * Observed vtable slots:
 *   +0x40: selectItem
 *   +0x50: appendItem(EdiEditorDirectoryItemLayout *item)
 *   +0x60: clearItems()
 */
typedef struct EdiChatLineListLayout {
    const void **vtable;               /* +0x00 */
    unsigned char headerPad[0x0c];     /* +0x04..+0x0f */
    EdiUiBoundsLayout bounds;          /* +0x10..+0x23 */
    unsigned char middlePad[0x70];     /* +0x24..+0x93 */
    EdiUiListNodeLayout *firstChild;   /* +0x94 */
} EdiChatLineListLayout;               /* size >= 0x98 */

/*
 * IPX player list window receiver (`_g_multiMenuIpxListWindow` at RVA 0x30fba0).
 * Observed vtable slots:
 *   +0x4c: appendItem(EdiEditorDirectoryItemLayout *item) (0x172b60)
 *   +0x60: clearItems() (0x172af0)
 */
typedef struct EdiIpxListWindowLayout {
    const void **vtable;               /* +0x00 */
    unsigned char headerPad[0x0c];     /* +0x04..+0x0f */
    unsigned char baseWindow[4];       /* +0x10 */
} EdiIpxListWindowLayout;              /* size >= 0x14 */

/*
 * Player record passed in ECX to 0x172b60 (@MultiMenuIpx_AddEnumPlayer@4).
 */
typedef struct EdiNetSessionEnumPlayerLayout {
    unsigned char headerPad[0x08];     /* +0x00..+0x07 */
    char name[1];                      /* +0x08 (inline NUL-terminated player name) */
} EdiNetSessionEnumPlayerLayout;

/*
 * Map info header (`_g_provisional_30f200` / `_provisional_mapInfoHeader_30f200`
 * at RVA 0x30f200). Field `techLevel` at +0x22 corresponds to RVA 0x30f222
 * observed in 0x14bd10 (@MultiMenuChat_UpdateTechLevelDescription@0).
 */
typedef struct EdiMapInfoHeaderLayout {
    unsigned char headerPad[0x22];     /* +0x00..+0x21 */
    short techLevel;                   /* +0x22 (RVA 0x30f222; movsx word at 0x14bf22) */
} EdiMapInfoHeaderLayout;

#define DR_EDI_STATIC_ASSERT(name, cond) \
    typedef char dr_edi_static_assert_##name[(cond) ? 1 : -1]

DR_EDI_STATIC_ASSERT(editor_string_size, sizeof(EdiEditorStringLayout) == 0x0c);
DR_EDI_STATIC_ASSERT(ui_list_node_size, sizeof(EdiUiListNodeLayout) == 0x0c);
DR_EDI_STATIC_ASSERT(ui_bounds_size, sizeof(EdiUiBoundsLayout) == 0x14);
DR_EDI_STATIC_ASSERT(ui_menu_widget_size, sizeof(EdiUiMenuWidgetLayout) == 0x28);
DR_EDI_STATIC_ASSERT(ui_menu_widget_bounds_off, offsetof(EdiUiMenuWidgetLayout, bounds) == 0x0c);
DR_EDI_STATIC_ASSERT(ui_menu_widget_flags_off, offsetof(EdiUiMenuWidgetLayout, widgetFlags) == 0x20);
DR_EDI_STATIC_ASSERT(ui_panel_link_size, sizeof(EdiUiPanelLinkLayout) == 0x08);
DR_EDI_STATIC_ASSERT(edi_base_size, sizeof(EdiEditorDirectoryItemLayout) == 0x44);
DR_EDI_STATIC_ASSERT(edi_base_label_off, offsetof(EdiEditorDirectoryItemLayout, label) == 0x28);
DR_EDI_STATIC_ASSERT(edi_base_font_off, offsetof(EdiEditorDirectoryItemLayout, fontStyle) == 0x34);
DR_EDI_STATIC_ASSERT(edi_base_panel_off, offsetof(EdiEditorDirectoryItemLayout, panelLink) == 0x38);
DR_EDI_STATIC_ASSERT(edi_base_flags_off, offsetof(EdiEditorDirectoryItemLayout, activeFlags) == 0x40);
DR_EDI_STATIC_ASSERT(mm_chat_line_size, sizeof(EdiMmChatLineItemLayout) == 0x48);
DR_EDI_STATIC_ASSERT(mm_chat_line_state_off, offsetof(EdiMmChatLineItemLayout, lineState) == 0x44);
DR_EDI_STATIC_ASSERT(chat_list_bounds_off, offsetof(EdiChatLineListLayout, bounds) == 0x10);
DR_EDI_STATIC_ASSERT(chat_list_first_child_off, offsetof(EdiChatLineListLayout, firstChild) == 0x94);
DR_EDI_STATIC_ASSERT(ipx_list_base_window_off, offsetof(EdiIpxListWindowLayout, baseWindow) == 0x10);
DR_EDI_STATIC_ASSERT(ipx_enum_player_name_off, offsetof(EdiNetSessionEnumPlayerLayout, name) == 0x08);
DR_EDI_STATIC_ASSERT(map_info_tech_level_off, offsetof(EdiMapInfoHeaderLayout, techLevel) == 0x22);
DR_EDI_STATIC_ASSERT(map_info_tech_level_size, sizeof(((EdiMapInfoHeaderLayout *)0)->techLevel) == 2);

#undef DR_EDI_STATIC_ASSERT

#endif /* DR_EDITOR_DIRECTORY_ITEM_LAYOUT_H */
