#ifndef DR_MAP_EDITOR_LAYOUT_H
#define DR_MAP_EDITOR_LAYOUT_H

#include "dr_types.h"
/*
 * Canonical Map Editor and shared UI panel/button layout declarations
 * (GOG 2.1.0.46 DKREIGN.EXE).
 *
 * Reconciles the competing local declarations across admitted MapEditor TUs
 * (src/me_dabc0.cpp, src/me_dac20.cpp, src/editor_me_helper.cpp,
 * src/me_region_tool_draw.cpp, src/recovery_fd5be9a0_lane09.cpp,
 * src/panel_ctor.cpp, src/ui_bitmap_e5c70.cpp, src/ui_button_base_dtor.cpp)
 * and the four held MapEditor UI builder units:
 *   - 0x10f410 (@MeAddUnit_BuildAddUnitLayerPanels@4)
 *   - 0x1113f0 (@MeAddBuilding_BuildAddBuildingLayerPanels@4)
 *   - 0x1177f0 (?BuildMainMenu@MapEditor@@QAEXXZ)
 *   - 0x11abf0 (?BuildTeamMenu@MapEditor@@QAEXXZ)
 *
 * Existing destructor-only shell headers (include/ui_bitmap.h,
 * include/ui_button_base.h) remain untouched so admitted VC4.2 destructor TUs
 * do not emit extra vtable writes or EH frames.
 *
 * Declarations here establish verified shared ownership, struct layouts,
 * field offsets, and vtable/method RVAs; they do not admit held vc42-cxx-eh
 * bodies.
 */

#include <stddef.h>
#include "editor_string.h"

struct MapEditorDialog;
struct EditorViewport;
struct UiBitmapListItem;

/*
 * UiBounds / PanelRect layout (size 0x14).
 *   vtable: _menuBoundsTable / _rectMethods (RVA 0x1b2780)
 *   ctor:   ??0UiBounds@@QAE@XZ (RVA 0x16cec0, matching)
 *   assign: ??4UiRect@@QAE?AU0@ABU0@@Z (RVA 0x14dff0, matching)
 */
struct MeUiBoundsLayout {
    const void **vtable; /* +0x00 */
    int x;               /* +0x04 */
    int y;               /* +0x08 */
    int width;           /* +0x0c */
    int height;          /* +0x10 */
};

/*
 * UiPanelLink palette remap subobject (size 0x08).
 *   ctor: ??0UiPanelLink@@QAE@XZ (RVA 0x16ced0, matching; sets paletteRemap = _g_paletteRemaps 0x36a000)
 */
struct MeUiPanelLinkLayout {
    unsigned char *paletteRemap; /* +0x00 */
    int remapState;              /* +0x04 */
};

/*
 * Full UiBitmap layout (size 0x30; matches src/ui_bitmap_e5c70.cpp).
 *   vtable: _g_uiBitmapVtable (RVA 0x1b2788)
 *   ctor:   ??0UiBitmap@@QAE@ABUEditorString@@ABUUiBounds@@H@Z (RVA 0xe5c70)
 *   assign: ??4UiBitmap@@QAE?AU0@ABU0@@Z (RVA 0xe5d40)
 *   dtor:   ??1UiBitmap@@QAE@XZ (RVA 0xdce00)
 */
struct MeUiBitmapLayout : MeUiBoundsLayout {
    EditorString name;               /* +0x14..+0x1f */
    void *surface;                   /* +0x20 */
    unsigned int flag0 : 1;          /* +0x24 bit 0 (transparent) */
    unsigned int flag1 : 1;          /* +0x24 bit 1 */
    MeUiPanelLinkLayout paletteLink; /* +0x28..+0x2f */
};

/*
 * PanelLink intrusive tree node (size 0x10; matches src/panel_ctor.cpp).
 *   vtable: _g_panelLinkVtable (RVA 0x1b27e8)
 *   dtor:   ??1PanelLink@@QAE@XZ (RVA 0xe6180)
 */
struct MePanelLinkLayout {
    const void **vtable;            /* +0x00 */
    MePanelLinkLayout *nextSibling; /* +0x04 */
    MePanelLinkLayout *firstChild;  /* +0x08 */
    MePanelLinkLayout *parent;      /* +0x0c */
};

/*
 * Panel base control (size 0x48; matches src/panel_ctor.cpp).
 *   vtables: _g_panelVtable (0x1b3300) at +0x00, _g_panelRectVtable (0x1b32f8) at +0x10
 *   ctor:    ??0Panel@@QAE@PBDPAX@Z (RVA 0x19fa20, matching)
 *   dtor:    ??1Panel@@QAE@XZ (bound)
 */
struct MePanelLayout : MePanelLinkLayout, MeUiBoundsLayout {
    unsigned int flags;     /* +0x24 */
    void *context;          /* +0x28 */
    EditorString nameText;  /* +0x2c..+0x37 */
    EditorString labelText; /* +0x38..+0x43 */
    MePanelLayout *owner;   /* +0x44 */
};

/*
 * UIRadioGroup / MainMenuGroup (size 0x54; verified in 0x1177f0 and 0x11abf0).
 *   vtables: _g_menuPanelVtable (0x1b27a8) at +0x00,
 *            _g_menuPanelRectVtable (0x1b27a0) at +0x10
 */
struct MeUiRadioGroupLayout : MePanelLayout {
    void *menuData;         /* +0x48 */
    int *activeChild;       /* +0x4c (points to me_currentTeam 0x30ecd0 in 0x11abf0) */
    unsigned int menuFlags; /* +0x50 */
};

/*
 * Full UiButtonBase layout (size 0x138; verified in src/ui_button_base_dtor.cpp
 * and 0x10f410/0x1113f0/0x1177f0/0x11abf0).
 *   dtor: ??1UiButtonBase@@QAE@XZ (RVA 0x14e110, matching)
 */
struct MeUiButtonBaseLayout : MePanelLayout {
    int buttonState0;                /* +0x48 */
    int buttonState1;                /* +0x4c */
    unsigned int buttonFlags;        /* +0x50 */
    MeUiBitmapLayout normalBitmap;   /* +0x54..+0x83 */
    MeUiBitmapLayout hoverBitmap;    /* +0x84..+0xb3 */
    MeUiBitmapLayout pressedBitmap;  /* +0xb4..+0xe3 */
    MeUiBitmapLayout disabledBitmap; /* +0xe4..+0x113 */
    EditorString label;              /* +0x114..+0x11f */
    const void *font;                /* +0x120 */
    void *callback;                  /* +0x124 */
    void *altCallback;               /* +0x128 */
    const void **pointVtable;        /* +0x12c */
    int textOffsetX;                 /* +0x130 */
    int textOffsetY;                 /* +0x134 */
};

/*
 * TiPanel (size 0x7c), TiScrollBar / IncrementPanel (size 0x84),
 * and UIListBox (size 0xa4) observed in 0x10f410 and 0x1113f0.
 */
struct MeTiPanelLayout : MePanelLayout {
    unsigned char tiPanelTail[0x7c - 0x48]; /* +0x48..+0x7b */
};

struct MeTiScrollBarLayout : MePanelLayout {
    unsigned char tiScrollBarTail[0x84 - 0x48]; /* +0x48..+0x83 */
};

struct MeUiListBoxLayout : MePanelLayout {
    unsigned char uiListBoxTail[0xa4 - 0x48]; /* +0x48..+0xa3 */
};

/*
 * UiManager control-tree container (verified in 0x1177f0 and 0x11abf0).
 */
struct MeUiManagerLayout {
    const void **vtable;     /* +0x00 */
    MePanelLinkLayout *root; /* +0x04 */
    int count;               /* +0x08 */
};

/*
 * Canonical MapEditor layout (singleton g_mapEditor at RVA 0x30e928).
 *
 * Verified field offsets across retail functions and admitted TUs:
 *   +0x00: vtable / header word
 *   +0x04: uiManager (0x1177f0, 0x11abf0)
 *   +0x08: rootPanel (0x10f410, 0x1113f0, 0x1177f0, 0x11abf0)
 *   +0x0c: mainMenu (0x11abf0)
 *   +0x10: teamMenu (0x11abf0 at 0x51ac9d)
 *   +0x34: unitScroller (0x10f410 at 0x50fc49)
 *   +0x38: buildingScroller (0x1113f0 at 0x5116f5)
 *   +0x44: emptyListItem / scrollModel (0x10f410 at 0x50fba8, 0x1113f0 at 0x511760)
 *   +0x54: shadowFont / buttonFont (g_mapEditor+0x54 = 0x30e97c; 0x10f410/0x1113f0/0x1177f0/0x11abf0/editor_me_helper)
 *   +0x58: foregroundFont / buttonStyle (g_mapEditor+0x58 = 0x30e980; 0x10f410/0x1113f0/0x1177f0/0x11abf0/editor_me_helper)
 *   +0x64: dialog (g_mapEditorDialog = 0x30e98c = g_mapEditor+0x64; recovery_fd5be9a0_lane09, map_editor_handle_close_event)
 *   +0x70, +0xc0, +0x148, +0x18c, +0x1d0, +0x22c: six embedded tool panels (me_dabc0, me_dac20)
 *   +0x2c4: viewport (editor_me_helper, me_region_tool_draw)
 */
struct MeMapEditorLayout {
    const void **vtable;                      /* +0x00 */
    MeUiManagerLayout *uiManager;             /* +0x04 */
    MePanelLinkLayout *rootPanel;             /* +0x08 */
    MeUiRadioGroupLayout *mainMenu;           /* +0x0c */
    MeUiRadioGroupLayout *teamMenu;           /* +0x10 */
    unsigned char unknown14[0x34 - 0x14];     /* +0x14..+0x33 */
    MeUiListBoxLayout *unitScroller;          /* +0x34 */
    MeUiListBoxLayout *buildingScroller;      /* +0x38 */
    unsigned char unknown3c[0x44 - 0x3c];     /* +0x3c..+0x43 */
    UiBitmapListItem *emptyListItem;          /* +0x44 */
    unsigned char unknown48[0x54 - 0x48];     /* +0x48..+0x53 */
    const void *buttonFont;                   /* +0x54 */
    const void *buttonStyle;                  /* +0x58 */
    unsigned char unknown5c[0x64 - 0x5c];     /* +0x5c..+0x63 */
    MapEditorDialog *dialog;                  /* +0x64 */
    unsigned char unknown68[0x70 - 0x68];     /* +0x68..+0x6f */
    unsigned char toolPanel1[0xc0 - 0x70];    /* +0x70..+0xbf */
    unsigned char toolPanel2[0x148 - 0xc0];   /* +0xc0..+0x147 */
    unsigned char toolPanel3[0x18c - 0x148];  /* +0x148..+0x18b */
    unsigned char toolPanel4[0x1d0 - 0x18c];  /* +0x18c..+0x1cf */
    unsigned char toolPanel5[0x22c - 0x1d0];  /* +0x1d0..+0x22b */
    unsigned char primaryPanel[0x2c4 - 0x22c];/* +0x22c..+0x2c3 */
    EditorViewport *viewport;                 /* +0x2c4 */
};

/* Compile-time size and offset assertions matching GOG 2.1.0.46 DKREIGN.EXE. */
DR_I386_SIZE_CHECK(DrMeUiBoundsSizeCheck, sizeof(MeUiBoundsLayout) == 0x14);
DR_I386_SIZE_CHECK(DrMeUiPanelLinkSizeCheck, sizeof(MeUiPanelLinkLayout) == 0x08);
DR_I386_SIZE_CHECK(DrMeUiBitmapSizeCheck, sizeof(MeUiBitmapLayout) == 0x30);
DR_I386_SIZE_CHECK(DrMePanelLinkSizeCheck, sizeof(MePanelLinkLayout) == 0x10);
DR_I386_SIZE_CHECK(DrMePanelSizeCheck, sizeof(MePanelLayout) == 0x48);
DR_I386_SIZE_CHECK(DrMeUiRadioGroupSizeCheck, sizeof(MeUiRadioGroupLayout) == 0x54);
DR_I386_SIZE_CHECK(DrMeUiButtonBaseSizeCheck, sizeof(MeUiButtonBaseLayout) == 0x138);
DR_I386_SIZE_CHECK(DrMeTiPanelSizeCheck, sizeof(MeTiPanelLayout) == 0x7c);
DR_I386_SIZE_CHECK(DrMeTiScrollBarSizeCheck, sizeof(MeTiScrollBarLayout) == 0x84);
DR_I386_SIZE_CHECK(DrMeUiListBoxSizeCheck, sizeof(MeUiListBoxLayout) == 0xa4);
DR_I386_SIZE_CHECK(DrMeMapEditorUiManagerOffCheck, offsetof(MeMapEditorLayout, uiManager) == 0x04);
DR_I386_SIZE_CHECK(DrMeMapEditorRootPanelOffCheck, offsetof(MeMapEditorLayout, rootPanel) == 0x08);
DR_I386_SIZE_CHECK(DrMeMapEditorTeamMenuOffCheck, offsetof(MeMapEditorLayout, teamMenu) == 0x10);
DR_I386_SIZE_CHECK(DrMeMapEditorUnitScrollerOffCheck, offsetof(MeMapEditorLayout, unitScroller) == 0x34);
DR_I386_SIZE_CHECK(DrMeMapEditorBuildingScrollerOffCheck, offsetof(MeMapEditorLayout, buildingScroller) == 0x38);
DR_I386_SIZE_CHECK(DrMeMapEditorEmptyListItemOffCheck, offsetof(MeMapEditorLayout, emptyListItem) == 0x44);
DR_I386_SIZE_CHECK(DrMeMapEditorButtonFontOffCheck, offsetof(MeMapEditorLayout, buttonFont) == 0x54);
DR_I386_SIZE_CHECK(DrMeMapEditorButtonStyleOffCheck, offsetof(MeMapEditorLayout, buttonStyle) == 0x58);
DR_I386_SIZE_CHECK(DrMeMapEditorDialogOffCheck, offsetof(MeMapEditorLayout, dialog) == 0x64);
DR_I386_SIZE_CHECK(DrMeMapEditorToolPanel1OffCheck, offsetof(MeMapEditorLayout, toolPanel1) == 0x70);
DR_I386_SIZE_CHECK(DrMeMapEditorPrimaryPanelOffCheck, offsetof(MeMapEditorLayout, primaryPanel) == 0x22c);
DR_I386_SIZE_CHECK(DrMeMapEditorViewportOffCheck, offsetof(MeMapEditorLayout, viewport) == 0x2c4);

#endif /* DR_MAP_EDITOR_LAYOUT_H */
