#ifndef DR_PANEL_LAYOUT_H
#define DR_PANEL_LAYOUT_H

#include "dr_types.h"
/*
 * Canonical shared Panel / IncrementPanel / TiStatic / UIEvent layout and
 * extern declarations for the four held 'panel' owner-cluster VC4.2 /GX C++ EH
 * routines in GOG 2.1.0.46 DKREIGN.EXE:
 *   - 0xe6100   ??1Panel@@QAE@XZ
 *               full EH extent 124 B [0xe6100, 0xe617c), handler 0xe616a,
 *               FuncInfo 0x1b4788 (maxState=3, pUnwindMap=0x5b47a8):
 *                 state 2 -> 0xe6154 (this+0x38 ??1EditorString@@QAE@XZ 0x1a0820)
 *                 state 1 -> 0xe615f (this+0x2c ??1EditorString@@QAE@XZ 0x1a0820)
 *                 state 0 -> 0xe6174 (this+0x00 ??1PanelLink@@QAE@XZ    0xe6180)
 *   - 0xf6a80   @MeMenuFile_QueryAutoRidge@4
 *               full EH extent 243 B [0xf6a80, 0xf6b73), handler 0xf6b61,
 *               FuncInfo 0x1b5900 (maxState=1, pUnwindMap=0x5b5920):
 *                 state 0 -> 0xf6b6b ([ebp-0x80] ??1Panel@@QAE@XZ       0xe6100)
 *   - 0xf78d0   ??1IncrementPanel@@QAE@XZ
 *               full EH extent 73 B [0xf78d0, 0xf7919), handler 0xf7907,
 *               FuncInfo 0x1b59c0 (maxState=1, pUnwindMap=0x5b59e0):
 *                 state 0 -> 0xf7911 (this+0x00 ??1Panel@@QAE@XZ        0xe6100)
 *   - 0x14e2c0  ??1TiStatic@@QAE@XZ
 *               full EH extent 124 B [0x14e2c0, 0x14e33c), handler 0x14e32a,
 *               FuncInfo 0x1bbf08 (maxState=3, pUnwindMap=0x5bbf28):
 *                 state 2 -> 0x14e314 (this+0x58 ??1UiBitmap@@QAE@XZ    0xdce00)
 *                 state 1 -> 0x14e31f (this+0x48 ??1EditorString@@QAE@XZ 0x1a0820)
 *                 state 0 -> 0x14e334 (this+0x00 ??1Panel@@QAE@XZ       0xe6100)
 *
 * Reconciles verified field offsets across admitted anchor TUs
 * (src/panel_ctor.cpp, src/ui_panel_19fb50.cpp, src/panel_scalar_deleting_dtor.cpp,
 * src/recovery_fd5be9a0_lane09.cpp, src/recovery_e6190.cpp,
 * src/increment_panel_ctor.cpp, src/increment_panel_ctor_bounds.cpp,
 * src/increment_panel_attach.cpp, src/increment_panel_handle_event.cpp,
 * src/ti_static_1a7630.cpp, src/tistatic_1a7790.cpp, src/tistatic_1a7950.cpp,
 * src/tistatic_draw.cpp, src/ti_static_scalar_deleting_dtor.cpp,
 * src/memenu_compute_checksum.cpp, src/memenufile_prompt_dialog.cpp,
 * src/meterrain_e3a90.cpp, src/ui_1a2400.cpp) while preserving existing
 * include/editor_string.h, include/ui_bitmap.h, include/map_editor_layout.h,
 * and include/me_menu_file_layout.h untouched so admitted anchors retain their
 * pinned VC4.2 codegen.
 */

#include <stddef.h>
#include "editor_string.h"
#include "ui_bitmap.h"
#include "me_menu_file_layout.h"

struct FontStyle;

/* -------------------------------------------------------------------------
 * Shared Panel hierarchy base subobjects
 * ------------------------------------------------------------------------- */

/*
 * PanelLink intrusive tree base (size 0x10).
 *   vtable: _g_panelLinkVtable (RVA 0x1b27e8)
 *   dtor:   ??1PanelLink@@QAE@XZ (RVA 0xe6180, src/recovery_fd5be9a0_lane09.cpp)
 *   sddtor: ?ScalarDeletingDestructor@PanelLink@@QAEPAXI@Z (RVA 0xe6190, src/recovery_e6190.cpp)
 */
struct PanelLinkLayout {
    const void **vtable;          /* +0x00 */
    PanelLinkLayout *nextSibling; /* +0x04 */
    PanelLinkLayout *firstChild;  /* +0x08 */
    PanelLinkLayout *parent;      /* +0x0c */
};

/*
 * PanelRect / UiBounds secondary base (size 0x14).
 *   vtable: _rectMethods / _menuBoundsTable (RVA 0x1b2780)
 */
struct PanelRectLayout {
    const void **vtable; /* +0x00 (+0x10 in Panel) */
    int left;            /* +0x04 (+0x14 in Panel) */
    int top;             /* +0x08 (+0x18 in Panel) */
    int width;           /* +0x0c (+0x1c in Panel) */
    int height;          /* +0x10 (+0x20 in Panel) */
};

/*
 * UiPoint / PanelPoint geometry member (size 0x0c).
 *   vtable: _editMemberTable / _pointDispatch (RVA 0x1b26a8)
 */
struct PanelPointLayout {
    const void **vtable; /* +0x00 */
    int x;               /* +0x04 */
    int y;               /* +0x08 */
};

/*
 * Canonical Panel base control (size 0x48).
 *   primary vtable:   _g_panelVtable (RVA 0x1b3300) at +0x00
 *   secondary vtable: _g_panelRectVtable (RVA 0x1b32f8) at +0x10
 *   ctors:  ??0Panel@@QAE@PBDPAX@Z (RVA 0x19fa20, src/panel_ctor.cpp)
 *           ??0Panel@@QAE@XZ       (RVA 0x19fb50, src/ui_panel_19fb50.cpp)
 *   dtor:   ??1Panel@@QAE@XZ       (RVA 0xe6100, held VC4.2 /GX EH)
 *   sddtor: ?ScalarDeletingDtor@Panel@@QAEPAXI@Z (RVA 0x1a0190, src/panel_scalar_deleting_dtor.cpp)
 */
struct PanelLayout : PanelLinkLayout, PanelRectLayout {
    unsigned int flags;     /* +0x24 (initialized from _g_panelOperationFlags, RVA 0x2124f8) */
    void *context;          /* +0x28 */
    EditorString nameText;  /* +0x2c..+0x37 (unwound in state 1 -> 0x1a0820) */
    EditorString labelText; /* +0x38..+0x43 (unwound in state 2 -> 0x1a0820) */
    PanelLayout *owner;     /* +0x44 */
};

/*
 * Canonical IncrementPanel control (size 0x84).
 *   primary vtable:   _g_incrementPanelVtable (RVA 0x1b3458) at +0x00
 *   secondary vtable: _g_incrementPanelRectVtable (RVA 0x1b3450) at +0x10
 *   ctors:  ??0IncrementPanel@@QAE@XZ (RVA 0x1a26e0, src/increment_panel_ctor.cpp)
 *           ??0IncrementPanel@@QAE@PBDPAXABUUiBounds@@HPAH33H11@Z (RVA 0x1a25c0, src/increment_panel_ctor_bounds.cpp)
 *   dtor:   ??1IncrementPanel@@QAE@XZ (RVA 0xf78d0, held VC4.2 /GX EH)
 */
struct IncrementPanelLayout : PanelLayout {
    int *rangeStart;              /* +0x48 */
    int *rangeLimit;              /* +0x4c */
    int savedValue;               /* +0x50 */
    int *pageSpan;                /* +0x54 */
    int thumbStart;               /* +0x58 */
    int thumbEnd;                 /* +0x5c */
    int trackPosition;            /* +0x60 */
    unsigned char dragging;       /* +0x64 (3 bytes padding at +0x65..+0x67) */
    PanelPointLayout dragOrigin;  /* +0x68..+0x73 */
    int stepDelta;                /* +0x74 */
    PanelLayout *increment;       /* +0x78 */
    PanelLayout *decrement;       /* +0x7c */
    int orientation;              /* +0x80 */
};

/*
 * Canonical TiStatic control (size 0x90).
 *   primary vtable:   _g_tiStaticVtable (RVA 0x1b3098) at +0x00
 *   secondary vtable: _g_tiStaticBoundsVtable (RVA 0x1b3090) at +0x10
 *   ctors:  0x1a7630 (src/ti_static_1a7630.cpp)
 *           0x1a7790 (src/tistatic_1a7790.cpp)
 *           0x1a7950 (src/tistatic_1a7950.cpp)
 *   draw:   ?Draw@TiStatic@@UAEXH@Z (RVA 0x1a7ae0, src/tistatic_draw.cpp)
 *   dtor:   ??1TiStatic@@QAE@XZ (RVA 0x14e2c0, held VC4.2 /GX EH)
 *   sddtor: ?ScalarDeletingDtor@TiStatic@@QAEPAXI@Z (RVA 0x14e230, src/ti_static_scalar_deleting_dtor.cpp)
 */
struct TiStaticLayout : PanelLayout {
    EditorString text;               /* +0x48..+0x53 (unwound in state 1 -> 0x1a0820) */
    FontStyle *fontStyle;            /* +0x54 */
    UiBitmap image;                  /* +0x58..+0x87 (0x30 B; unwound in state 2 -> 0xdce00) */
    unsigned int fillBackground : 1; /* +0x88 bit 0 */
    int alignment;                   /* +0x8c */
};

/*
 * Canonical UIEvent stack payload (size 0x28; verified in 0xf6a80, src/ui_1a2400.cpp,
 * src/me_rect_tool_commit_region.cpp, src/ui_radiogroup_sync_selection.cpp,
 * src/mebrushtool_apply_brush.cpp, src/ti_window_ctor.cpp).
 *   Default ctor zeroes x, y, eventFlags, eventData1, eventData2, sets vtable =
 *   _g_meBrushEventVtable (RVA 0x1b28c0) and origin.vtable = _editMemberTable
 *   (RVA 0x1b26a8), and leaves reserved18 (+0x18), origin.x (+0x20), and
 *   origin.y (+0x24) uninitialized.
 */
struct UIEventLayout {
    const void **vtable;     /* +0x00 (_g_meBrushEventVtable, RVA 0x1b28c0) */
    int x;                   /* +0x04 */
    int y;                   /* +0x08 */
    int eventFlags;          /* +0x0c */
    int eventData1;          /* +0x10 */
    int eventData2;          /* +0x14 */
    int reserved18;          /* +0x18 (uninitialized by default ctor) */
    PanelPointLayout origin; /* +0x1c..+0x27 */
};

extern "C" {
/* Bound vtables and globals referenced across the 'panel' owner cluster */
extern const void *pointDispatch[];             /* RVA 0x1b26a8 */
extern const void *rectMethods[];                 /* RVA 0x1b2780 */
extern const void *g_uiBitmapVtable[];            /* RVA 0x1b2788 */
extern const void *g_panelLinkVtable[];           /* RVA 0x1b27e8 */
extern const void *g_meBrushEventVtable[];        /* RVA 0x1b28c0 */
extern const void *g_tiStaticBoundsVtable[];      /* RVA 0x1b3090 */
extern const void *g_tiStaticVtable[];            /* RVA 0x1b3098 */
extern const void *g_panelRectVtable[];           /* RVA 0x1b32f8 */
extern const void *g_panelVtable[];               /* RVA 0x1b3300 */
extern const void *g_incrementPanelRectVtable[];  /* RVA 0x1b3450 */
extern const void *g_incrementPanelVtable[];      /* RVA 0x1b3458 */
extern unsigned int g_panelOperationFlags;        /* RVA 0x2124f8 */
extern char g_scenarioBaseName[];                 /* RVA 0x34e718 */
extern const char g_meScenarioAutoRidgePrompt[];  /* RVA 0x1ff2ac ("AutoRidge Scenrio %s ?") */
extern const char g_meScenarioAutoRidgeKey[];     /* RVA 0x1ff2c4 ("QueryAutoRidge") */
extern unsigned char g_paletteRemaps[];           /* RVA 0x36a000 */

/* Admitted C/fastcall callees of 0xf6a80 @MeMenuFile_QueryAutoRidge@4 */
unsigned long __fastcall MeMenuFile_ComputeChecksum(MeMenuFileSingletonLayout *self); /* RVA 0xf74d0 */
int __cdecl MeMenuFile_PromptDialog(
    MeMenuFileSingletonLayout *self,
    int flags,
    const char *key,
    const char *format,
    ...
); /* RVA 0xf46e0 */
}

/*
 * Canonical MeTerrain::AutoRidge receiver at RVA 0xe3a90 (src/meterrain_e3a90.cpp,
 * ?AutoRidge@MeTerrain@@QAEXPAXH0@Z), called on _g_mapEditor (RVA 0x30e928) from
 * 0xf6a80 @MeMenuFile_QueryAutoRidge@4.
 */

/* Compile-time size and offset assertions matching GOG 2.1.0.46 DKREIGN.EXE. */
DR_I386_SIZE_CHECK(DrPanelLinkSizeCheck, sizeof(PanelLinkLayout) == 0x10);
DR_I386_SIZE_CHECK(DrPanelRectSizeCheck, sizeof(PanelRectLayout) == 0x14);
DR_I386_SIZE_CHECK(DrPanelPointSizeCheck, sizeof(PanelPointLayout) == 0x0c);
DR_I386_SIZE_CHECK(DrPanelSizeCheck, sizeof(PanelLayout) == 0x48);
DR_I386_SIZE_CHECK(DrPanelFlagsOffCheck, offsetof(PanelLayout, flags) == 0x24);
DR_I386_SIZE_CHECK(DrPanelNameOffCheck, offsetof(PanelLayout, nameText) == 0x2c);
DR_I386_SIZE_CHECK(DrPanelLabelOffCheck, offsetof(PanelLayout, labelText) == 0x38);
DR_I386_SIZE_CHECK(DrPanelOwnerOffCheck, offsetof(PanelLayout, owner) == 0x44);
DR_I386_SIZE_CHECK(DrIncrementPanelSizeCheck, sizeof(IncrementPanelLayout) == 0x84);
DR_I386_SIZE_CHECK(DrIncrementPanelRangeStartOffCheck, offsetof(IncrementPanelLayout, rangeStart) == 0x48);
DR_I386_SIZE_CHECK(DrIncrementPanelDragOriginOffCheck, offsetof(IncrementPanelLayout, dragOrigin) == 0x68);
DR_I386_SIZE_CHECK(DrIncrementPanelOrientationOffCheck, offsetof(IncrementPanelLayout, orientation) == 0x80);
DR_I386_SIZE_CHECK(DrTiStaticSizeCheck, sizeof(TiStaticLayout) == 0x90);
DR_I386_SIZE_CHECK(DrTiStaticTextOffCheck, offsetof(TiStaticLayout, text) == 0x48);
DR_I386_SIZE_CHECK(DrTiStaticFontOffCheck, offsetof(TiStaticLayout, fontStyle) == 0x54);
DR_I386_SIZE_CHECK(DrTiStaticImageOffCheck, offsetof(TiStaticLayout, image) == 0x58);
DR_I386_SIZE_CHECK(DrTiStaticAlignmentOffCheck, offsetof(TiStaticLayout, alignment) == 0x8c);
DR_I386_SIZE_CHECK(DrUIEventSizeCheck, sizeof(UIEventLayout) == 0x28);
DR_I386_SIZE_CHECK(DrUIEventOriginOffCheck, offsetof(UIEventLayout, origin) == 0x1c);

#endif /* DR_PANEL_LAYOUT_H */
