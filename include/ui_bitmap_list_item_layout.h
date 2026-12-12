#ifndef DR_UI_BITMAP_LIST_ITEM_LAYOUT_H
#define DR_UI_BITMAP_LIST_ITEM_LAYOUT_H

/*
 * Canonical shared layout header for the `uibitmaplistitem` owner cluster.
 * Target: GOG 2.1.0.46 DKREIGN.EXE
 * Decoded image SHA-256:
 *   c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
 *
 * Evidence summary (pass 1796568178825491000-32b64165):
 * - Admitted VC4.2 /GX anchors establishing the 0xe8-byte base class layout:
 *     * 0x1a6120 (src/ui_control_1a6120.cpp):
 *         ??0UiBitmapListItem@@QAE@ABUUiBitmap@@000ABUEditorPoint@@@Z
 *       Constructs UiMenuWidget (+0x00..+0x27, 0x28 B) and four 0x30-byte
 *       UiBitmap members at +0x28, +0x58, +0x88, +0xb8, installing primary
 *       vtable `_g_uiBitmapListItemVtable` (0x1b3548, 10 slots; slot +0x00 =
 *       0x1a6650) and bounds vtable `_g_uiBitmapListItemBoundsVtable`
 *       (0x1b3540, 2 slots).
 *     * 0x107410 (`??1UiBitmapListItem@@QAE@XZ`):
 *       Non-deleting destructor, full VC4.2 EH extent 170 B
 *       [0x107410, 0x1074ba) (102 B body + 4 UiBitmap unwind thunks ->
 *       0xdce00 + EH handler 0x1074a8 + UiMenuWidget unwind thunk -> 0xec4a0;
 *       FuncInfo 0x1b6ce0, maxState=5). Tail-jumped by 12 retail sites.
 *     * 0x1a6650 (`?ScalarDeletingDtor@UiBitmapListItem@@QAEPAXI@Z`):
 *       Vtable slot 0 scalar deleting destructor, full VC4.2 EH extent 195 B
 *       [0x1a6650, 0x1a6713) (127 B body + 4 UiBitmap unwind thunks ->
 *       0xdce00 + EH handler 0x1a6701 + UiMenuWidget unwind thunk -> 0xec4a0;
 *       FuncInfo 0x1c0380, maxState=5).
 * - Derived subclasses sharing the 0xe8-byte UiBitmapListItem base:
 *     * MeTerrainTool (0x344 B):
 *         vtables `_g_meTerrainToolVtable` (0x1b2d10, slot +0x00 = 0x107380)
 *         and `_g_meTerrainToolBoundsVtable` (0x1b2d08); constructed in
 *         0x104920 (`src/me_terrain_panel_ctor.cpp`); event handler 0x104e30
 *         (`src/recovery_104e30.cpp`) writes `terrainType` (+0xe8) through
 *         `boundValue` (+0xf0); non-deleting dtor 0x104dc0 (full VC4.2 EH
 *         extent 104 B [0x104dc0, 0x104e28), FuncInfo 0x1b6908, maxState=1)
 *         frees `tileBitmap` (+0x334, 0x10 B) via `@Graph_FreeBitmap@4`
 *         (0xa02f0) before tail-calling `??1UiBitmapListItem@@QAE@XZ`
 *         (0x107410); scalar deleting dtor 0x107380
 *         (`src/me_terrain_tool_scalar_deleting_dtor.cpp`).
 *     * MeTerrainMaskItem (0x340 B):
 *         vtables `_g_meTerrainMaskItemVtable` (0x1b2d40, slot +0x00 =
 *         0x1074c0) and `_g_meTerrainMaskItemBoundsVtable` (0x1b2d38);
 *         constructed in 0x104ef0 (`src/me_terrain_subpanel_ctor.cpp`);
 *         non-deleting dtor 0x105310 (full VC4.2 EH extent 104 B
 *         [0x105310, 0x105378), FuncInfo 0x1b6a08, maxState=1) frees
 *         `maskBitmap` (+0x330, 0x10 B) via `@Graph_FreeBitmap@4` (0xa02f0)
 *         before tail-calling `??1UiBitmapListItem@@QAE@XZ` (0x107410).
 *     * Sibling 0xec-byte MapEditor frame-panel items (each adding a single
 *       4-byte payload pointer at +0xe8):
 *         - MeUnitTool: vtables `_g_meUnitToolVtable` (0x1b2d70) /
 *           `_g_meUnitToolBoundsVtable` (0x1b2d68), scalar dtor 0x107550,
 *           constructed in 0x105720 (`src/me_frames_panel_a_ctor.cpp`).
 *         - MeBuildingTool: vtables `_g_meBuildingToolVtable` (0x1b2da0) /
 *           `_g_meBuildingToolBoundsVtable` (0x1b2d98), scalar dtor 0x1075c0,
 *           constructed in 0x105fb0 (`src/me_frames_panel_b_ctor.cpp`).
 *         - MeFramesPanelItem / MeOverlayTool: vtables
 *           `_g_meFramesPanelItemVtable` (0x1b2dd0) /
 *           `_g_meFramesPanelItemBoundsVtable` (0x1b2dc8), scalar dtor
 *           0x107630, constructed in 0x106a90 (`src/me_frames_panel_c_ctor.cpp`).
 *
 * This header is additive and intentionally does not alter existing minimal
 * headers (`include/ui_bitmap_list_item.h`, `include/ui_bitmap.h`) included
 * by already-admitted VC4.2 anchor TUs.
 */

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Canonical vtables and globals already bound in config/bindings.json */
extern const void *g_uiListNodeVtable[];                 /* RVA 0x1b2794 */
extern const void *rectMethods[];                    /* RVA 0x1b2780 */
extern const void *g_uiMenuWidgetBoundsVtable[];         /* RVA 0x1b2a40 */
extern const void *g_uiMenuWidgetVtable[];               /* RVA 0x1b2a48 */
extern const void *g_uiBitmapListItemBoundsVtable[];     /* RVA 0x1b3540 (2 slots) */
extern const void *g_uiBitmapListItemVtable[];           /* RVA 0x1b3548 (10 slots; [0]=0x1a6650) */
extern const void *g_meTerrainToolBoundsVtable[];        /* RVA 0x1b2d08 (2 slots) */
extern const void *g_meTerrainToolVtable[];              /* RVA 0x1b2d10 (10 slots; [0]=0x107380) */
extern const void *g_meTerrainMaskItemBoundsVtable[];    /* RVA 0x1b2d38 (2 slots) */
extern const void *g_meTerrainMaskItemVtable[];          /* RVA 0x1b2d40 (10 slots; [0]=0x1074c0) */
extern const void *g_meUnitToolBoundsVtable[];           /* RVA 0x1b2d68 (2 slots) */
extern const void *g_meUnitToolVtable[];                 /* RVA 0x1b2d70 (10 slots; [0]=0x107550) */
extern const void *g_meBuildingToolBoundsVtable[];       /* RVA 0x1b2d98 (2 slots) */
extern const void *g_meBuildingToolVtable[];             /* RVA 0x1b2da0 (10 slots; [0]=0x1075c0) */
extern const void *g_meFramesPanelItemBoundsVtable[];    /* RVA 0x1b2dc8 (2 slots) */
extern const void *g_meFramesPanelItemVtable[];          /* RVA 0x1b2dd0 (10 slots; [0]=0x107630) */
extern unsigned char g_paletteRemaps[];                  /* RVA 0x36a000 */

#ifdef __cplusplus
}
#endif

typedef struct UbliEditorStringLayout {
    char *data;                         /* +0x00 */
    unsigned int capacity;              /* +0x04 */
    unsigned int length;                /* +0x08 */
} UbliEditorStringLayout;               /* size 0x0c */

typedef struct UbliUiListNodeLayout {
    const void **vtable;                /* +0x00 (_g_uiListNodeVtable 0x1b2794) */
    struct UbliUiListNodeLayout *next;  /* +0x04 */
    struct UbliUiListNodeLayout *prev;  /* +0x08 */
} UbliUiListNodeLayout;                 /* size 0x0c */

typedef struct UbliUiBoundsLayout {
    const void **vtable;                /* +0x00 (_menuBoundsTable 0x1b2780) */
    int x;                              /* +0x04 */
    int y;                              /* +0x08 */
    int width;                          /* +0x0c */
    int height;                         /* +0x10 */
} UbliUiBoundsLayout;                   /* size 0x14 */

typedef struct UbliUiMenuWidgetLayout {
    UbliUiListNodeLayout node;          /* +0x00..+0x0b */
    UbliUiBoundsLayout bounds;          /* +0x0c..+0x1f */
    unsigned int widgetFlags;           /* +0x20 (bit0=hovered, bit1=selected, bit2=visible) */
    int widgetReserved24;               /* +0x24 */
} UbliUiMenuWidgetLayout;               /* size 0x28 */

typedef struct UbliUiPanelLinkLayout {
    unsigned char *paletteRemap;        /* +0x00 (_g_paletteRemaps 0x36a000) */
    int remapState;                     /* +0x04 */
} UbliUiPanelLinkLayout;                /* size 0x08 */

typedef struct UbliUiBitmapLayout {
    UbliUiBoundsLayout bounds;          /* +0x00..+0x13 */
    UbliEditorStringLayout filename;    /* +0x14..+0x1f */
    void *surface;                      /* +0x20 */
    unsigned int flags;                 /* +0x24 */
    UbliUiPanelLinkLayout panelLink;    /* +0x28..+0x2f */
} UbliUiBitmapLayout;                   /* size 0x30 */

typedef struct UbliGraphBitmapLayout {
    int width;                          /* +0x00 */
    int height;                         /* +0x04 */
    void *pixels;                       /* +0x08 */
    int strideOrFlags;                  /* +0x0c */
} UbliGraphBitmapLayout;                /* size 0x10 */

/*
 * Canonical 0xe8-byte base class shared by:
 *   - UiBitmapListItem ctor (0x1a6120)
 *   - Non-deleting dtor (0x107410, 170 B full VC4.2 EH extent)
 *   - Scalar deleting dtor (0x1a6650, 195 B full VC4.2 EH extent)
 */
typedef struct UbliUiBitmapListItemLayout {
    UbliUiMenuWidgetLayout widget;      /* +0x00..+0x27 */
    UbliUiBitmapLayout normalBitmap;    /* +0x28..+0x57 */
    UbliUiBitmapLayout hoverBitmap;     /* +0x58..+0x87 */
    UbliUiBitmapLayout selectedBitmap;  /* +0x88..+0xb7 */
    UbliUiBitmapLayout disabledBitmap;  /* +0xb8..+0xe7 */
} UbliUiBitmapListItemLayout;           /* size 0xe8 */

/*
 * Derived 0x344-byte terrain palette item (`MeTerrainTool`).
 * Constructed in 0x104920 (`src/me_terrain_panel_ctor.cpp`).
 * Non-deleting dtor 0x104dc0 (104 B full VC4.2 EH extent) frees
 * `tileBitmap` at +0x334 via `@Graph_FreeBitmap@4` (0xa02f0).
 */
typedef struct UbliMeTerrainToolLayout {
    UbliUiBitmapListItemLayout base;    /* +0x000..+0x0e7 */
    int terrainType;                    /* +0x0e8 */
    int variation;                      /* +0x0ec */
    int *boundValue;                    /* +0x0f0 (written with terrainType in 0x104e30) */
    unsigned char tilePixels[24 * 24];  /* +0x0f4..+0x333 (576 B preview pixel buffer) */
    UbliGraphBitmapLayout tileBitmap;   /* +0x334..+0x343 (freed by Graph_FreeBitmap) */
} UbliMeTerrainToolLayout;              /* size 0x344 */

/*
 * Derived 0x340-byte terrain mask item (`MeTerrainMaskItem`).
 * Constructed in 0x104ef0 (`src/me_terrain_subpanel_ctor.cpp`).
 * Non-deleting dtor 0x105310 (104 B full VC4.2 EH extent) frees
 * `maskBitmap` at +0x330 via `@Graph_FreeBitmap@4` (0xa02f0).
 */
typedef struct UbliMeTerrainMaskItemLayout {
    UbliUiBitmapListItemLayout base;      /* +0x000..+0x0e7 */
    int maskIndex;                        /* +0x0e8 */
    void *palette;                        /* +0x0ec */
    unsigned char previewPixels[24 * 24]; /* +0x0f0..+0x32f (576 B preview pixel buffer) */
    UbliGraphBitmapLayout maskBitmap;     /* +0x330..+0x33f (freed by Graph_FreeBitmap) */
} UbliMeTerrainMaskItemLayout;            /* size 0x340 */

/*
 * Derived 0xec-byte MapEditor frame-panel items (`MeUnitTool`,
 * `MeBuildingTool`, `MeFramesPanelItem` / `MeOverlayTool`).
 * Constructed in 0x105720, 0x105fb0, 0x106a90; scalar deleting dtors
 * 0x107550, 0x1075c0, 0x107630.
 */
typedef struct UbliMeFramesToolItemLayout {
    UbliUiBitmapListItemLayout base;    /* +0x00..+0xe7 */
    void *payload;                      /* +0xe8 (UnitType *, BuildingType *, or overlay) */
} UbliMeFramesToolItemLayout;           /* size 0xec */

#define DR_UBLI_STATIC_ASSERT(name, cond) \
    typedef char dr_ubli_static_assert_##name[(cond) ? 1 : -1]

DR_UBLI_STATIC_ASSERT(editor_string_size, sizeof(UbliEditorStringLayout) == 0x0c);
DR_UBLI_STATIC_ASSERT(ui_list_node_size, sizeof(UbliUiListNodeLayout) == 0x0c);
DR_UBLI_STATIC_ASSERT(ui_bounds_size, sizeof(UbliUiBoundsLayout) == 0x14);
DR_UBLI_STATIC_ASSERT(ui_menu_widget_size, sizeof(UbliUiMenuWidgetLayout) == 0x28);
DR_UBLI_STATIC_ASSERT(ui_menu_widget_bounds_off, offsetof(UbliUiMenuWidgetLayout, bounds) == 0x0c);
DR_UBLI_STATIC_ASSERT(ui_menu_widget_flags_off, offsetof(UbliUiMenuWidgetLayout, widgetFlags) == 0x20);
DR_UBLI_STATIC_ASSERT(ui_panel_link_size, sizeof(UbliUiPanelLinkLayout) == 0x08);
DR_UBLI_STATIC_ASSERT(ui_bitmap_size, sizeof(UbliUiBitmapLayout) == 0x30);
DR_UBLI_STATIC_ASSERT(ui_bitmap_filename_off, offsetof(UbliUiBitmapLayout, filename) == 0x14);
DR_UBLI_STATIC_ASSERT(ui_bitmap_surface_off, offsetof(UbliUiBitmapLayout, surface) == 0x20);
DR_UBLI_STATIC_ASSERT(ui_bitmap_panel_link_off, offsetof(UbliUiBitmapLayout, panelLink) == 0x28);
DR_UBLI_STATIC_ASSERT(graph_bitmap_size, sizeof(UbliGraphBitmapLayout) == 0x10);
DR_UBLI_STATIC_ASSERT(ubli_base_size, sizeof(UbliUiBitmapListItemLayout) == 0xe8);
DR_UBLI_STATIC_ASSERT(ubli_normal_off, offsetof(UbliUiBitmapListItemLayout, normalBitmap) == 0x28);
DR_UBLI_STATIC_ASSERT(ubli_hover_off, offsetof(UbliUiBitmapListItemLayout, hoverBitmap) == 0x58);
DR_UBLI_STATIC_ASSERT(ubli_selected_off, offsetof(UbliUiBitmapListItemLayout, selectedBitmap) == 0x88);
DR_UBLI_STATIC_ASSERT(ubli_disabled_off, offsetof(UbliUiBitmapListItemLayout, disabledBitmap) == 0xb8);
DR_UBLI_STATIC_ASSERT(me_terrain_tool_size, sizeof(UbliMeTerrainToolLayout) == 0x344);
DR_UBLI_STATIC_ASSERT(me_terrain_tool_bound_off, offsetof(UbliMeTerrainToolLayout, boundValue) == 0xf0);
DR_UBLI_STATIC_ASSERT(me_terrain_tool_pixels_off, offsetof(UbliMeTerrainToolLayout, tilePixels) == 0xf4);
DR_UBLI_STATIC_ASSERT(me_terrain_tool_bitmap_off, offsetof(UbliMeTerrainToolLayout, tileBitmap) == 0x334);
DR_UBLI_STATIC_ASSERT(me_terrain_mask_size, sizeof(UbliMeTerrainMaskItemLayout) == 0x340);
DR_UBLI_STATIC_ASSERT(me_terrain_mask_pixels_off, offsetof(UbliMeTerrainMaskItemLayout, previewPixels) == 0xf0);
DR_UBLI_STATIC_ASSERT(me_terrain_mask_bitmap_off, offsetof(UbliMeTerrainMaskItemLayout, maskBitmap) == 0x330);
DR_UBLI_STATIC_ASSERT(me_frames_tool_size, sizeof(UbliMeFramesToolItemLayout) == 0xec);
DR_UBLI_STATIC_ASSERT(me_frames_tool_payload_off, offsetof(UbliMeFramesToolItemLayout, payload) == 0xe8);

#undef DR_UBLI_STATIC_ASSERT

#endif /* DR_UI_BITMAP_LIST_ITEM_LAYOUT_H */
