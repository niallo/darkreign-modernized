#ifndef DARKREIGN_UI_STATUS_DIALOG_LAYOUT_H
#define DARKREIGN_UI_STATUS_DIALOG_LAYOUT_H

/*
 * Canonical shared memory-layout header for the UiStatusDialog owner cluster.
 *
 * Promoted during consumer dependency/evidence pass 1796604766880516000-c962bdbf
 * as an additive layout reference alongside existing anchor headers
 * (include/ui_menu_widget_layout.h, include/editor_directory_item_layout.h,
 * include/ui_bitmap.h) so already-admitted VC4.2 anchor translation units
 * remain untouched.
 *
 * Retail evidence (GOG 2.1.0.46 DKREIGN.EXE, decoded build/game.pe SHA-256
 * c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90):
 *   - 0x1a5b90 ??0UiStatusDialog@@QAE@PAXPAUUiPaletteSpec@@PAUEditorString@@@Z
 *              [0x1a5b90, 0x1a5cd1) (321 B; admitted matching anchor src/ui_status_dialog_ctor.cpp)
 *   - 0x1a5a30 ??0EditorDirectoryItem@@QAE@PAXABUEditorString@@@Z
 *              (admitted matching anchor src/editor_directory_item_ctor.cpp; installs identical
 *              vtables _g_uiStatusDialogVtable 0x1b34e8 / _g_uiStatusDialogBoundsVtable 0x1b34e0)
 *   - 0x14dc70 ??1EditorDirectoryItem@@QAE@XZ / ??1UiStatusDialog@@QAE@XZ
 *              [0x14dc70, 0x14dcd1) (97 B full VC4.2 EH extent: 68 B body + 29 B EH funclets/handler;
 *              FuncInfo 0x1bbce0, magic 0x19930520, maxState 2, unwind[0]=0x14dcc9 -> 0xec4a0,
 *              unwind[1]=0x14dcb4 -> 0x1a0820 at +0x28)
 *   - 0x163b50 ?Destroy@UiStatusBitmapDialog@@QAEPAXI@Z
 *              [0x163b50, 0x163bca) (122 B full VC4.2 EH extent: 93 B body + 29 B EH funclets/handler;
 *              FuncInfo 0x1bdf58, magic 0x19930520, maxState 2, unwind[0]=0x163bc2 -> 0x14dc70,
 *              unwind[1]=0x163bad -> 0xdce00 at +0x44; conditionally calls ??3@YAXPAX@Z 0xdcce0)
 */

#include <stddef.h>
#include "ui_menu_widget_layout.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct UiStatusPaletteSpecLayout {
    unsigned char *palette; /* +0x00: default _g_paletteRemaps (0x36a000) */
    int size;               /* +0x04 */
} UiStatusPaletteSpecLayout; /* size 0x08 */

typedef struct UiStatusFontStyleLayout {
    const unsigned char *paletteBase; /* +0x00 */
    int paletteOffset;                /* +0x04 */
    int fontIndex;                    /* +0x08 */
} UiStatusFontStyleLayout;            /* size 0x0c */

/*
 * UiStatusDialog / EditorDirectoryItem (0x44 B):
 *   +0x00..+0x27 UiMenuWidget (UiListNode +0x00..+0x0b, UiBounds +0x0c..+0x1f, flags +0x20, reserved +0x24)
 *   +0x28..+0x33 EditorString text (destroyed by 0x14dcb4 -> ??1EditorString@@QAE@XZ 0x1a0820)
 *   +0x34..+0x37 FontStyle *font
 *   +0x38..+0x3f UiPaletteSpec palette (canonical struct, not flattened pointer/int)
 *   +0x40..+0x43 highlightFlags (bit 0: highlightEnabled)
 */
typedef struct UiStatusDialogLayout {
    UiMenuWidgetLayout widget;         /* +0x00..+0x27 */
    UiEditorStringLayout text;         /* +0x28..+0x33 */
    UiStatusFontStyleLayout *font;     /* +0x34..+0x37 */
    UiStatusPaletteSpecLayout palette; /* +0x38..+0x3f */
    unsigned int highlightFlags;       /* +0x40..+0x43 (bit 0: highlightEnabled) */
} UiStatusDialogLayout;                /* size 0x44 */

/*
 * UiStatusBitmapDialog (0x74 B):
 *   Derived from UiStatusDialog (+0x00..+0x43) with an embedded 0x30-byte UiBitmap at +0x44..+0x73.
 *   Scalar deleting destructor 0x163b50 destroys bitmap (+0x44 via 0xdce00) then base (+0x00 via 0x14dc70).
 */
typedef struct UiStatusBitmapDialogLayout {
    UiStatusDialogLayout base; /* +0x00..+0x43 */
    UiBitmapLayout bitmap;     /* +0x44..+0x73 */
} UiStatusBitmapDialogLayout;  /* size 0x74 */

#ifdef __cplusplus
}
#endif

#if defined(DR_PORT_LP64)
#define DR_UISTATUSDIALOG_STATIC_ASSERT(cond, msg) typedef char dr_uistatusdialog_sa_##__LINE__[1]
#elif defined(__cplusplus)
#define DR_UISTATUSDIALOG_STATIC_ASSERT(cond, msg) static_assert(cond, msg)
#elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
#define DR_UISTATUSDIALOG_STATIC_ASSERT(cond, msg) _Static_assert(cond, msg)
#else
#define DR_UISTATUSDIALOG_STATIC_ASSERT(cond, msg) typedef char dr_uistatusdialog_sa_##__LINE__[(cond) ? 1 : -1]
#endif

DR_UISTATUSDIALOG_STATIC_ASSERT(sizeof(UiStatusPaletteSpecLayout) == 0x08, "UiStatusPaletteSpecLayout size");
DR_UISTATUSDIALOG_STATIC_ASSERT(sizeof(UiStatusFontStyleLayout) == 0x0c, "UiStatusFontStyleLayout size");
DR_UISTATUSDIALOG_STATIC_ASSERT(offsetof(UiStatusDialogLayout, widget) == 0x00, "UiStatusDialogLayout.widget");
DR_UISTATUSDIALOG_STATIC_ASSERT(offsetof(UiStatusDialogLayout, text) == 0x28, "UiStatusDialogLayout.text");
DR_UISTATUSDIALOG_STATIC_ASSERT(offsetof(UiStatusDialogLayout, font) == 0x34, "UiStatusDialogLayout.font");
DR_UISTATUSDIALOG_STATIC_ASSERT(offsetof(UiStatusDialogLayout, palette) == 0x38, "UiStatusDialogLayout.palette");
DR_UISTATUSDIALOG_STATIC_ASSERT(offsetof(UiStatusDialogLayout, highlightFlags) == 0x40, "UiStatusDialogLayout.highlightFlags");
DR_UISTATUSDIALOG_STATIC_ASSERT(sizeof(UiStatusDialogLayout) == 0x44, "UiStatusDialogLayout size");
DR_UISTATUSDIALOG_STATIC_ASSERT(offsetof(UiStatusBitmapDialogLayout, base) == 0x00, "UiStatusBitmapDialogLayout.base");
DR_UISTATUSDIALOG_STATIC_ASSERT(offsetof(UiStatusBitmapDialogLayout, bitmap) == 0x44, "UiStatusBitmapDialogLayout.bitmap");
DR_UISTATUSDIALOG_STATIC_ASSERT(sizeof(UiStatusBitmapDialogLayout) == 0x74, "UiStatusBitmapDialogLayout size");

#undef DR_UISTATUSDIALOG_STATIC_ASSERT

#endif /* DARKREIGN_UI_STATUS_DIALOG_LAYOUT_H */
