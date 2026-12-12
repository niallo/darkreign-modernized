#ifndef DR_TISTATICTITLE_LAYOUT_H
#define DR_TISTATICTITLE_LAYOUT_H

#include "dr_types.h"
/*
 * Canonical shared TiStaticTitle layout and extern declarations for the
 * 'tistatictitle' owner cluster in GOG 2.1.0.46 DKREIGN.EXE (decoded image
 * SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90):
 *
 *   - 0x1a7df0  ?LocalizeText@TiStaticTitle@@QAEXXZ (vtable owner: TiStatic)
 *               full EH extent 185 B [0x1a7df0, 0x1a7ea9)
 *               (167 B body [0x1a7df0, 0x1a7e97) +
 *                18 B VC4.2 EH handler/funclet [0x1a7e97, 0x1a7ea9)),
 *               handler 0x1a7e97, FuncInfo 0x1c05d8 (magic=0x19930520,
 *               maxState=1, pUnwindMap=0x5c05f8):
 *                 state 0 -> -1: 0x1a7ea1 ([ebp-0x18] ??1EditorString@@QAE@XZ 0x1a0820)
 *               Followed by 7 B VC4.2 .text alignment padding [0x1a7ea9, 0x1a7eb0)
 *               (8d a4 24 00 00 00 00, lea esp, [esp+0x0]).
 *               Vtable audit: referenced at slot 13 (+0x34) of _g_tiStaticVtable
 *               (0x1b3098, slot RVA 0x1b30cc) and _g_uiBitmapPanelVtable
 *               (0x1b3040, slot RVA 0x1b3074). References .data string
 *               "StaticTitle" at 0x212d0c (_g_tiStaticLocalizeSuffix).
 *
 *   - 0x1a7eb0  ??0TiStaticTitle@@QAE@PBDPAXABUUiBounds@@0PAUFontStyle@@H@Z
 *               full EH extent 235 B [0x1a7eb0, 0x1a7f9b)
 *               (198 B body [0x1a7eb0, 0x1a7f76) +
 *                37 B VC4.2 EH funclets [0x1a7f76, 0x1a7f9b)),
 *               handler 0x1a7f89, FuncInfo 0x1c0600 (magic=0x19930520,
 *               maxState=3, pUnwindMap=0x5c0620):
 *                 state 2 ->  1: 0x1a7f76 ([ebp-0x1c] ??1EditorString@@QAE@XZ 0x1a0820)
 *                 state 1 ->  0: 0x1a7f7e (this+0x48  ??1EditorString@@QAE@XZ 0x1a0820)
 *                 state 0 -> -1: 0x1a7f93 (this+0x00  ??1Panel@@QAE@XZ        0xe6100)
 *               Followed by 5 B VC4.2 .text alignment padding [0x1a7f9b, 0x1a7fa0)
 *               (05 00 00 00 00, add eax, 0).
 *               Installs existing bound vtables _g_uiTextPanelVtable (0x1b3580)
 *               at +0x00 and _g_uiTextPanelBoundsVtable (0x1b3578) at +0x10.
 *
 *   - 0x1a7fa0  ?LocalizeTitle@TiStaticTitle@@QAEXXZ
 *               full EH extent 185 B [0x1a7fa0, 0x1a8059)
 *               (167 B body [0x1a7fa0, 0x1a8047) +
 *                18 B VC4.2 EH handler/funclet [0x1a8047, 0x1a8059)),
 *               handler 0x1a8047, FuncInfo 0x1c0638 (magic=0x19930520,
 *               maxState=1, pUnwindMap=0x5c0658):
 *                 state 0 -> -1: 0x1a8051 ([ebp-0x18] ??1EditorString@@QAE@XZ 0x1a0820)
 *               Followed by 7 B VC4.2 .text alignment padding [0x1a8059, 0x1a8060)
 *               (8d a4 24 00 00 00 00, lea esp, [esp+0x0]).
 *               Vtable audit: referenced at slot 13 (+0x34) of _g_uiTextPanelVtable
 *               (0x1b3580, slot RVA 0x1b35b4). References .data string
 *               "StaticTitle" at 0x212d18 (_g_tiStaticTitleLocalizeSuffix).
 *
 * Reconciles verified field offsets across admitted TiStaticTitle, TiStatic,
 * Panel, EditorString, and Mlstring anchor TUs (src/tistatictitle_draw.cpp,
 * src/tistatic_draw.cpp, src/panel_ctor.cpp, src/editor_string_assign_cstr.cpp,
 * src/recovery_1a0820.cpp, src/mlstring_lookup.cpp) while preserving existing
 * headers and admitted anchor sources untouched so pinned VC4.2 codegen is
 * retained.
 */

#include <stddef.h>
#include "panel_layout.h"

/*
 * FontStyle descriptor pointed to by TiStaticTitle::fontStyle (+0x54).
 * Verified in src/tistatictitle_draw.cpp (0x1a8060) and src/tistatic_draw.cpp.
 */
struct TiFontStyleLayout {
    const unsigned char *paletteBase; /* +0x00 */
    int paletteOffset;                /* +0x04 */
    int fontIndex;                    /* +0x08 */
};

/*
 * Canonical TiStaticTitle control (size 0x5c).
 *   primary vtable:   _g_uiTextPanelVtable       (RVA 0x1b3580) at +0x00
 *     slot 0  (+0x00): 0x1a8730  TiStaticTitle::ScalarDeletingDtor
 *     slot 8  (+0x20): 0x1a8060  ?Draw@TiStaticTitle@@UAEXH@Z
 *     slot 13 (+0x34): 0x1a7fa0  ?LocalizeTitle@TiStaticTitle@@QAEXXZ
 *     slot 14 (+0x38): 0x1a00d0  Panel virtual method
 *   secondary vtable: _g_uiTextPanelBoundsVtable (RVA 0x1b3578) at +0x10
 *     slots [0x19fc10, 0x19fdd0] (matching Panel secondary UiBounds vtable)
 */
struct TiStaticTitleLayout : PanelLayout {
    EditorString text;            /* +0x48..+0x53 (0x0c B; unwound in state 1 -> 0x1a0820) */
    TiFontStyleLayout *fontStyle; /* +0x54..+0x57 */
    int alignment;                /* +0x58..+0x5b (0=left, 1=center, 2=right) */
};

extern "C" {
/* Reused existing canonical vtable bindings in .rdata (no duplicate-RVA aliases). */
extern const void *g_uiTextPanelBoundsVtable[]; /* RVA 0x1b3578 */
extern const void *g_uiTextPanelVtable[];       /* RVA 0x1b3580 */

/* Promoted .data localization key suffix literals ("StaticTitle"). */
extern const char g_tiStaticLocalizeSuffix[];      /* RVA 0x212d0c (used by 0x1a7df0) */
extern const char g_tiStaticTitleLocalizeSuffix[]; /* RVA 0x212d18 (used by 0x1a7fa0) */
}

/* Compile-time size and offset assertions matching GOG 2.1.0.46 DKREIGN.EXE. */
DR_I386_SIZE_CHECK(DrTiFontStyleSizeCheck, sizeof(TiFontStyleLayout) == 0x0c);
DR_I386_SIZE_CHECK(DrTiStaticTitleSizeCheck, sizeof(TiStaticTitleLayout) == 0x5c);
DR_I386_SIZE_CHECK(DrTiStaticTitleNameOffCheck, offsetof(TiStaticTitleLayout, nameText) == 0x2c);
DR_I386_SIZE_CHECK(DrTiStaticTitleTextOffCheck, offsetof(TiStaticTitleLayout, text) == 0x48);
DR_I386_SIZE_CHECK(DrTiStaticTitleTextLenOffCheck, offsetof(TiStaticTitleLayout, text) + offsetof(EditorString, length) == 0x50);
DR_I386_SIZE_CHECK(DrTiStaticTitleFontStyleOffCheck, offsetof(TiStaticTitleLayout, fontStyle) == 0x54);
DR_I386_SIZE_CHECK(DrTiStaticTitleAlignmentOffCheck, offsetof(TiStaticTitleLayout, alignment) == 0x58);

#endif /* DR_TISTATICTITLE_LAYOUT_H */
