#ifndef DR_MM_ANET_LAYOUT_H
#define DR_MM_ANET_LAYOUT_H

#include "dr_types.h"
/*
 * Canonical shared layout and extern declarations for the four held MmAnet
 * VC4.2 /GX C++ EH routines in GOG 2.1.0.46 DKREIGN.EXE (mm_anet.cpp):
 *   - 0x15e070  @MultiMenuActiveNet_OnCreateGameButton@12
 *               full EH extent 4,963 B [0x15e070, 0x15f3d3), handler 0x15f38d,
 *               FuncInfo 0x1bd718 (maxState=46, pUnwindMap=0x5bd738)
 *   - 0x161440  @MmAnet_TryJoinSession@4
 *               full EH extent 3,667 B [0x161440, 0x162293), handler 0x16222c,
 *               FuncInfo 0x1bdbf8 (maxState=33, pUnwindMap=0x5bdc18)
 *   - 0x1622a0  @MmAnet_JoinSession@4
 *               full EH extent 5,116 B [0x1622a0, 0x16369c), handler 0x163685,
 *               FuncInfo 0x1bdd20 (maxState=47, pUnwindMap=0x5bdd40)
 *   - 0x163800  _MmAnet_ShowSessionPlayers
 *               full EH extent 745 B [0x163800, 0x163ae9), handler 0x163ad7,
 *               FuncInfo 0x1bdee8 (maxState=10, pUnwindMap=0x5bdf08)
 *
 * Existing headers include/mm_screen_manager.h, include/ui_bitmap.h,
 * include/editor_string.h, and include/tiedit.h are intentionally preserved
 * untouched so admitted anchor TUs retain their pinned VC4.2 codegen.
 */

#include <stddef.h>
#include "editor_string.h"

struct FontStyle;
struct EditStyle;
struct MenuButton;
struct MenuEditor;

/* -------------------------------------------------------------------------
 * Shared UI / Popup / Dialog layouts evidenced by mm_anet.cpp callers
 * ------------------------------------------------------------------------- */

struct MmAnetUiPointLayout {
    const void **vtable; /* +0x00 (_editMemberTable, RVA 0x1b26a8) */
    int x;               /* +0x04 */
    int y;               /* +0x08 */
};

struct MmAnetUiBoundsLayout {
    const void **vtable; /* +0x00 (_menuBoundsTable, RVA 0x1b2780) */
    int x;               /* +0x04 */
    int y;               /* +0x08 */
    int width;           /* +0x0c */
    int height;          /* +0x10 */
};

struct MmAnetUiBitmapLayout : MmAnetUiBoundsLayout {
    EditorString filename;   /* +0x14..+0x1f */
    void *surface;           /* +0x20 */
    unsigned int flags;      /* +0x24 */
    unsigned char *remap;    /* +0x28 (_g_paletteRemaps, RVA 0x36a000) */
    int field2c;             /* +0x2c */
};

struct MmAnetPanelLinkLayout {
    const void **vtable;           /* +0x00 */
    MmAnetPanelLinkLayout *next;   /* +0x04 */
    MmAnetPanelLinkLayout *child;  /* +0x08 */
    MmAnetPanelLinkLayout *parent; /* +0x0c */
};

struct MmAnetPopupWindowLayout : MmAnetPanelLinkLayout {
    MmAnetUiBoundsLayout bounds;   /* +0x10..+0x23 (boundsX at +0x14, boundsY at +0x18) */
    unsigned char rest[0xbc - 0x24];
};

struct MmAnetTiStaticLayout : MmAnetPanelLinkLayout {
    MmAnetUiBoundsLayout bounds;   /* +0x10..+0x23 */
    unsigned int flags;            /* +0x24 */
    unsigned char rest[0x90 - 0x28];
};

struct MmAnetUiButtonBaseLayout {
    unsigned char body[0x138];
};

struct MmAnetJoinSessionRecord {
    unsigned char header[0x17];    /* +0x00..+0x16 */
    char name[0x5f - 0x17];        /* +0x17..+0x5e (accessed at _g_mmAnetJoinSession+0x17 = 0x30f96b) */
};

struct MmAnetPaletteSpecLayout {
    unsigned char *palette;        /* +0x00 (_g_paletteRemaps, RVA 0x36a000) */
    int size;                      /* +0x04 (0x400 in MmAnet_ShowSessionPlayers) */
};

struct MmAnetStatusDialogLayout {
    unsigned char storage[0x44];
};

/*
 * Modal popup/screen manager virtual interface observed on _g_mmScreenManager
 * (RVA 0x30f44c) in 0x15e070, 0x161440, and 0x1622a0, and on
 * _g_anetUiManager_30f6b0 (RVA 0x30f6b0) in 0x163800:
 *   - vtable +0x3c (slot 15): runModal(popup, flag)
 *   - vtable +0x44 (slot 17): dismiss(popup, flag)
 *   - vtable +0x48 (slot 18): show(popup)
 *   - vtable +0x4c (slot 19): showDialog(statusDialog) on _g_anetUiManager_30f6b0
 *   - vtable +0x5c (slot 23): refreshDisplay() on _g_anetUiManager_30f6b0
 */

extern "C" {
/* Shared MmAnet globals in .data/.bss */
extern const void *pointDispatch[];                    /* RVA 0x1b26a8 */
extern const void *rectMethods[];                    /* RVA 0x1b2780 */
extern const void *g_uiBitmapVtable[];                   /* RVA 0x1b2788 */
extern unsigned char g_paletteRemaps[];                  /* RVA 0x36a000 */

extern unsigned char g_mmMessageContext[];               /* RVA 0x30f448 */
extern void *g_mmScreenManager;                          /* RVA 0x30f44c */
extern FontStyle *g_mmPopupTitleFontStyle;               /* RVA 0x30f450 */
extern FontStyle *g_mmPopupLabelFontStyle;               /* RVA 0x30f454 */
extern EditStyle *g_itemStyle;                           /* RVA 0x30f460 */
extern void *g_anetUiParent_30f464;                      /* RVA 0x30f464 */
extern const void *g_mmPopButtonStyle;                   /* RVA 0x30f468 */
extern void *g_mmPopButtonOwner;                         /* RVA 0x30f46c */
extern int g_mmPopButtonFlags;                           /* RVA 0x30f470 */
extern MmAnetPanelLinkLayout *g_mmRootPanel;             /* RVA 0x30f480 */
extern void *g_mmChatScreen;                             /* RVA 0x30f4a8 */
extern void *g_mmPreviousScreen;                         /* RVA 0x30f4ac */
extern void *g_mmActiveNetScreen;                        /* RVA 0x30f688 */
extern void *g_anetUiManager_30f6b0;                     /* RVA 0x30f6b0 */
extern char g_anetSessionName_30f6cb[];                  /* RVA 0x30f6cb */
extern char g_anetPlayerListReceived_30f738[];           /* RVA 0x30f738 */
extern EditorString g_activeNetJoinPassword;             /* RVA 0x30f948 */
extern MmAnetJoinSessionRecord g_mmAnetJoinSession;      /* RVA 0x30f954 (+0x17 = 0x30f96b) */
extern EditorString g_activeNetCreateName;               /* RVA 0x30f9c8 (+0x08 = 0x30f9d0) */
extern EditorString g_activeNetCreatePassword;           /* RVA 0x30f9d4 */
extern MmAnetTiStaticLayout *g_mmEditPrimaryButton;      /* RVA 0x30f9e0 */
extern MmAnetTiStaticLayout *g_mmEditAlternateButton;    /* RVA 0x30f9e4 */

/* Canonical callback claimed at RVA 0x163af0 (src/recovery_163af0.cpp) */
void __fastcall MultiMenu_AppendAnetPlayerName(void *playerInfo);
}

/* Compile-time size and offset assertions matching GOG 2.1.0.46 DKREIGN.EXE. */
DR_I386_SIZE_CHECK(DrMmAnetUiPointSizeCheck, sizeof(MmAnetUiPointLayout) == 0x0c);
DR_I386_SIZE_CHECK(DrMmAnetUiBoundsSizeCheck, sizeof(MmAnetUiBoundsLayout) == 0x14);
DR_I386_SIZE_CHECK(DrMmAnetUiBitmapSizeCheck, sizeof(MmAnetUiBitmapLayout) == 0x30);
DR_I386_SIZE_CHECK(DrMmAnetUiBitmapRemapOffCheck, offsetof(MmAnetUiBitmapLayout, remap) == 0x28);
DR_I386_SIZE_CHECK(DrMmAnetPanelLinkSizeCheck, sizeof(MmAnetPanelLinkLayout) == 0x10);
DR_I386_SIZE_CHECK(DrMmAnetPopupWindowSizeCheck, sizeof(MmAnetPopupWindowLayout) == 0xbc);
DR_I386_SIZE_CHECK(DrMmAnetPopupBoundsXOffCheck, offsetof(MmAnetPopupWindowLayout, bounds) + offsetof(MmAnetUiBoundsLayout, x) == 0x14);
DR_I386_SIZE_CHECK(DrMmAnetTiStaticSizeCheck, sizeof(MmAnetTiStaticLayout) == 0x90);
DR_I386_SIZE_CHECK(DrMmAnetTiStaticFlagsOffCheck, offsetof(MmAnetTiStaticLayout, flags) == 0x24);
DR_I386_SIZE_CHECK(DrMmAnetUiButtonBaseSizeCheck, sizeof(MmAnetUiButtonBaseLayout) == 0x138);
DR_I386_SIZE_CHECK(DrMmAnetJoinSessionSizeCheck, sizeof(MmAnetJoinSessionRecord) == 0x5f);
DR_I386_SIZE_CHECK(DrMmAnetJoinSessionNameOffCheck, offsetof(MmAnetJoinSessionRecord, name) == 0x17);
DR_I386_SIZE_CHECK(DrMmAnetPaletteSpecSizeCheck, sizeof(MmAnetPaletteSpecLayout) == 0x08);
DR_I386_SIZE_CHECK(DrMmAnetStatusDialogSizeCheck, sizeof(MmAnetStatusDialogLayout) == 0x44);

#endif /* DR_MM_ANET_LAYOUT_H */
