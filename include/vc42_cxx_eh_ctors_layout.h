#ifndef DR_VC42_CXX_EH_CTORS_LAYOUT_H
#define DR_VC42_CXX_EH_CTORS_LAYOUT_H

#include "dr_types.h"
/*
 * Canonical constructor subobject layouts and vtable/EH ABI declarations
 * for the five held vc42-cxx-eh constructor units in GOG 2.1.0.46 DKREIGN.EXE:
 *   - 0xea330  ??0MeBrushItem@@QAE@XZ
 *              full EH extent 107 B [0xea330, 0xea39b) = 89 B body + 18 B EH trailer
 *              FuncInfo 0x1b4cb0 (maxState=1, unwind state 0 -> 0xea393 -> ??1UiListNode@@QAE@XZ 0xe5f90)
 *   - 0x125890 ??0MmChatLineItem@@QAE@PAXABUEditorString@@H@Z
 *              full EH extent 118 B [0x125890, 0x125906) = 100 B body + 18 B EH trailer
 *              FuncInfo 0x1b8f60 (maxState=1, unwind state 0 -> 0x1258fe -> ??1EditorDirectoryItem@@QAE@XZ 0x14dc70)
 *   - 0x14e060 ??0UiBitmap@@QAE@XZ
 *              full EH extent 144 B [0x14e060, 0x14e0f0) = 123 B body + 21 B EH trailer
 *              FuncInfo 0x1bbe30 (maxState=1, unwind state 0 -> 0x14e0e5 -> ??1EditorString@@QAE@XZ 0x1a0820)
 *   - 0x1a0840 ??0BigMapPanel@@QAE@PBDP6IHPAXI1@ZABUPanelRect@@@Z
 *              full EH extent 141 B [0x1a0840, 0x1a08cd) = 123 B body + 18 B EH trailer
 *              FuncInfo 0x1bfc08 (maxState=1, unwind state 0 -> 0x1a08c5 -> ??1Panel@@QAE@XZ 0xe6100)
 *   - 0x1a0940 ??0TiContainer@@QAE@PBDPAX@Z
 *              full EH extent 131 B [0x1a0940, 0x1a09c3) = 113 B body + 18 B EH trailer
 *              FuncInfo 0x1bfc58 (maxState=1, unwind state 0 -> 0x1a09bb -> ??1Panel@@QAE@XZ 0xe6100)
 *
 * Existing minimal headers include/me_brush_item.h, include/ui_bitmap.h, and
 * include/editor_string.h are intentionally preserved unchanged so admitted
 * anchor TUs keep their pinned VC4.2 codegen and EH label numbering.
 */

#include <stddef.h>
#include "editor_string.h"

extern "C" {
/* Shared vtables and data tables referenced by the five constructors */
extern const void *rectMethods[];               /* RVA 0x1b2780 (_menuBoundsTable / _rectMethods) */
extern const void *g_uiBitmapVtable[];              /* RVA 0x1b2788 (_g_uiBitmapVtable) */
extern const void *g_uiListNodeVtable[];            /* RVA 0x1b2794 (_g_uiListNodeVtable) */
extern const void *g_panelLinkVtable[];             /* RVA 0x1b27e8 (_g_panelLinkVtable) */
extern const void *g_meBrushItemVtable[];           /* RVA 0x1b2938 (_g_meBrushItemVtable) */
extern const void *g_mmChatLineItemBoundsVtable[];  /* RVA 0x1b2f60 (_g_mmChatLineItemBoundsVtable) */
extern const void *g_mmChatLineItemVtable[];        /* RVA 0x1b2f68 (_g_mmChatLineItemVtable) */
extern const void *g_panelRectVtable[];             /* RVA 0x1b32f8 (_g_panelRectVtable) */
extern const void *g_panelVtable[];                 /* RVA 0x1b3300 (_g_panelVtable) */
extern const void *g_bigMapPanelRectVtable[];       /* RVA 0x1b3340 (_g_bigMapPanelRectVtable) */
extern const void *g_bigMapPanelVtable[];           /* RVA 0x1b3348 (_g_bigMapPanelVtable) */
extern const void *g_tiContainerRectVtable[];       /* RVA 0x1b3388 (_g_tiContainerRectVtable) */
extern const void *g_tiContainerVtable[];           /* RVA 0x1b3390 (_g_tiContainerVtable) */
extern unsigned char g_paletteRemaps[];             /* RVA 0x36a000 (_g_paletteRemaps) */
}

/* -------------------------------------------------------------------------
 * 1. MeBrushItem (0xea330)
 * ------------------------------------------------------------------------- */

struct EhUiListNodeLayout {
    const void **vtable;     /* +0x00 (_g_uiListNodeVtable, 0x1b2794) */
    EhUiListNodeLayout *next;/* +0x04 */
    EhUiListNodeLayout *prev;/* +0x08 */
};

struct EhMeBrushItemLayout : EhUiListNodeLayout {
    int worldX;              /* +0x0c */
    int worldY;              /* +0x10 */
    unsigned int flags;      /* +0x14 (bit 0 cleared in ctor) */
};

/* -------------------------------------------------------------------------
 * 2. MmChatLineItem (0x125890)
 * ------------------------------------------------------------------------- */

struct EhUiBoundsLayout {
    const void **vtable;     /* +0x00 (_menuBoundsTable, 0x1b2780) */
    int x;                   /* +0x04 */
    int y;                   /* +0x08 */
    int width;               /* +0x0c */
    int height;              /* +0x10 */
};

struct EhUiPanelLinkLayout {
    unsigned char *paletteRemap; /* +0x00 (_g_paletteRemaps, 0x36a000) */
    int remapState;              /* +0x04 */
};

struct EhUiMenuWidgetLayout : EhUiListNodeLayout, EhUiBoundsLayout {
    unsigned int widgetFlags;/* +0x20 (bitfields hovered/selected/visible) */
    int widgetReserved24;    /* +0x24 */
};

struct EhEditorDirectoryItemLayout : EhUiMenuWidgetLayout {
    EditorString label;            /* +0x28..+0x33 */
    void *fontStyle;               /* +0x34 */
    EhUiPanelLinkLayout panelLink; /* +0x38..+0x3f */
    unsigned int activeFlags;      /* +0x40 (bit 0 set by EditorDirectoryItem ctor) */
};

struct EhMmChatLineItemLayout : EhEditorDirectoryItemLayout {
    int lineFlags;           /* +0x44 */
};

/* -------------------------------------------------------------------------
 * 3. UiBitmap (0x14e060)
 * ------------------------------------------------------------------------- */

struct EhUiBitmapLayout : EhUiBoundsLayout {
    EditorString filename;   /* +0x14..+0x1f */
    void *surface;           /* +0x20 */
    unsigned int flags;      /* +0x24 (bits 0 and 1 cleared in ctor) */
    unsigned char *remap;    /* +0x28 (_g_paletteRemaps, 0x36a000) */
    int field2c;             /* +0x2c */
};

/* -------------------------------------------------------------------------
 * 4 & 5. BigMapPanel (0x1a0840) and TiContainer (0x1a0940)
 * ------------------------------------------------------------------------- */

struct EhPanelLinkLayout {
    const void **vtable;     /* +0x00 (_g_panelLinkVtable, 0x1b27e8) */
    void *prev;              /* +0x04 */
    void *next;              /* +0x08 */
    void *parent;            /* +0x0c */
};

struct EhPanelRectLayout {
    const void **vtable;     /* +0x00 (+0x10 in Panel; _menuBoundsTable / _rectMethods) */
    int left;                /* +0x04 (+0x14 in Panel) */
    int top;                 /* +0x08 (+0x18 in Panel) */
    int right;               /* +0x0c (+0x1c in Panel; width in Panel ctor) */
    int bottom;              /* +0x10 (+0x20 in Panel; height in Panel ctor) */
};

struct EhPanelLayout : EhPanelLinkLayout, EhPanelRectLayout {
    unsigned int flags;      /* +0x24 (TiContainer sets 0x4000, clears 0x10000) */
    void *context;           /* +0x28 */
    EditorString nameText;   /* +0x2c..+0x37 */
    EditorString labelText;  /* +0x38..+0x43 */
    void *owner;             /* +0x44 */
};

/* Compile-time size and offset assertions matching GOG 2.1.0.46 DKREIGN.EXE. */
DR_I386_SIZE_CHECK(DrEhUiListNodeSizeCheck, sizeof(EhUiListNodeLayout) == 0x0c);
DR_I386_SIZE_CHECK(DrEhMeBrushItemSizeCheck, sizeof(EhMeBrushItemLayout) == 0x18);
DR_I386_SIZE_CHECK(DrEhMeBrushItemFlagsOffCheck, offsetof(EhMeBrushItemLayout, flags) == 0x14);

DR_I386_SIZE_CHECK(DrEhUiBoundsSizeCheck, sizeof(EhUiBoundsLayout) == 0x14);
DR_I386_SIZE_CHECK(DrEhUiMenuWidgetSizeCheck, sizeof(EhUiMenuWidgetLayout) == 0x28);
DR_I386_SIZE_CHECK(DrEhEditorDirectoryItemSizeCheck, sizeof(EhEditorDirectoryItemLayout) == 0x44);
DR_I386_SIZE_CHECK(DrEhMmChatLineItemSizeCheck, sizeof(EhMmChatLineItemLayout) == 0x48);
DR_I386_SIZE_CHECK(DrEhMmChatLineItemFlagsOffCheck, offsetof(EhMmChatLineItemLayout, lineFlags) == 0x44);

DR_I386_SIZE_CHECK(DrEhUiBitmapSizeCheck, sizeof(EhUiBitmapLayout) == 0x30);
DR_I386_SIZE_CHECK(DrEhUiBitmapFilenameOffCheck, offsetof(EhUiBitmapLayout, filename) == 0x14);
DR_I386_SIZE_CHECK(DrEhUiBitmapSurfaceOffCheck, offsetof(EhUiBitmapLayout, surface) == 0x20);
DR_I386_SIZE_CHECK(DrEhUiBitmapFlagsOffCheck, offsetof(EhUiBitmapLayout, flags) == 0x24);
DR_I386_SIZE_CHECK(DrEhUiBitmapRemapOffCheck, offsetof(EhUiBitmapLayout, remap) == 0x28);
DR_I386_SIZE_CHECK(DrEhUiBitmapField2cOffCheck, offsetof(EhUiBitmapLayout, field2c) == 0x2c);

DR_I386_SIZE_CHECK(DrEhPanelLinkSizeCheck, sizeof(EhPanelLinkLayout) == 0x10);
DR_I386_SIZE_CHECK(DrEhPanelRectSizeCheck, sizeof(EhPanelRectLayout) == 0x14);
DR_I386_SIZE_CHECK(DrEhPanelSizeCheck, sizeof(EhPanelLayout) == 0x48);
DR_I386_SIZE_CHECK(DrEhPanelLeftOffCheck, offsetof(EhPanelLayout, left) == 0x14);
DR_I386_SIZE_CHECK(DrEhPanelBottomOffCheck, offsetof(EhPanelLayout, bottom) == 0x20);
DR_I386_SIZE_CHECK(DrEhPanelFlagsOffCheck, offsetof(EhPanelLayout, flags) == 0x24);
DR_I386_SIZE_CHECK(DrEhPanelNameTextOffCheck, offsetof(EhPanelLayout, nameText) == 0x2c);
DR_I386_SIZE_CHECK(DrEhPanelOwnerOffCheck, offsetof(EhPanelLayout, owner) == 0x44);

#endif /* DR_VC42_CXX_EH_CTORS_LAYOUT_H */
