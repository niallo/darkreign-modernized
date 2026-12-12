#ifndef DR_SCENARIO_ITEM_LAYOUT_H
#define DR_SCENARIO_ITEM_LAYOUT_H

/*
 * Canonical shared layout header for the `scenarioitem` owner cluster.
 * Target: GOG 2.1.0.46 DKREIGN.EXE
 * Decoded image SHA-256:
 *   c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
 *
 * Evidence summary (pass 1796571741706629000-975e969a):
 * - Inherits the 0x44-byte EditorDirectoryItem / UiStatusDialog base class
 *   (`include/editor_directory_item_layout.h`, constructors 0x1a5a30 and
 *   0x1a5b90, non-deleting destructor 0x14dc70).
 * - Adds 5 32-bit fields at +0x44..+0x57 (total size 0x58 bytes):
 *     * +0x44: int selectionTarget
 *     * +0x48: int itemValue
 *     * +0x4c: EdiFontStyleLayout *normalFont
 *     * +0x50: EdiFontStyleLayout *selectedFont
 *     * +0x54: int alignment (0 = left, 1 = center, 2 = right;
 *              proven by ScenarioItem::Draw at 0x1a5f40)
 * - Admitted ScenarioItem anchors:
 *     * 0x1a5e10 (142 B = 124 B body + 18 B VC4.2 /GX EH tail, FuncInfo
 *       0x1c0248, exact under vc42-cxx-eh, src/scenario_item_ctor.cpp):
 *         ??0ScenarioItem@@QAE@PAX00ABUEditorString@@HHH@Z
 *     * 0x1a5f40 (440 B, behavioral under vc42-squad,
 *       src/scenario_item_draw.cpp):
 *         ?Draw@ScenarioItem@@UAEXPBUUiPoint@@PBUUiRect@@I@Z
 * - Held ScenarioItem units audited in pass 1796571741706629000-975e969a
 *   (all non-FuncInfo external operands already bound or claimed):
 *     * 0x14df30 [0x14df30, 0x14df79) (73 B = 55 B body + 18 B EH tail;
 *       FuncInfo 0x1bbde0, maxState=1, unwind[0]=0x14df71 -> 0x14dc70):
 *         ??1ScenarioItem@@QAE@XZ
 *     * 0x1a5ea0 [0x1a5ea0, 0x1a5f32) (146 B = 128 B body + 18 B EH tail;
 *       FuncInfo 0x1c0270, maxState=1, unwind[0]=0x1a5f2a -> 0x14dc70;
 *       base ctor 0x1a5b90):
 *         ??0ScenarioItem@@QAE@PAX00PAUUiPaletteSpec@@PAUEditorString@@HHH@Z
 *     * 0x1a65e0 [0x1a65e0, 0x1a6642) (98 B = 80 B body + 18 B EH tail;
 *       FuncInfo 0x1c0358, maxState=1, unwind[0]=0x1a663a -> 0x14dc70;
 *       operator delete 0xdcce0; primary vtable slot 0):
 *         ?ScalarDeletingDtor@ScenarioItem@@QAEPAXI@Z
 * - Canonical vtables installed by both ScenarioItem constructors (0x1a5e10,
 *   0x1a5ea0):
 *     * `_g_scenarioItemBoundsVtable` (0x1b3510, 2 slots, installed at +0x0c):
 *         [+0x00] 0x19f940 (?LoadConfig@UiRect@@QAEHPAVUiConfigTree@@PBD@Z)
 *         [+0x04] 0x19f9b0 (?SaveConfig@UiRect@@QAEHPAVUiConfigTree@@PBD@Z)
 *     * `_g_scenarioItemVtable` (0x1b3518, 9 slots, installed at +0x00):
 *         [+0x00] 0x1a65e0 (?ScalarDeletingDtor@ScenarioItem@@QAEPAXI@Z, held)
 *         [+0x04] 0x0ec3c0 (@Ui_EmptySlotCallback@0, matching)
 *         [+0x08] 0x1a5f40 (?Draw@ScenarioItem@@UAEXPBUUiPoint@@PBUUiRect@@I@Z, behavioral)
 *         [+0x0c] 0x14e350 (?GetLineHeight@UiTextWidget@@QAEHXZ, matching)
 *         [+0x10] 0x14e3a0 (?GetTextWidth@UiTextWidget@@QAEHXZ, exact)
 *         [+0x14] 0x1a6100 (?HandleNotify@UiBoundIntWidget@@QAEXPAXH@Z, matching)
 *         [+0x18] 0x0ec410 (?GetTooltipText@MeMenuDefaults@@QAEPBDXZ, matching)
 *         [+0x1c] 0x14e3c0 (?CompareNameICase@MultiMenuEntry28@@QBEHPBU1@@Z, matching)
 *         [+0x20] 0x14e3e0 (?SetMetric@MultiMenuEntryMetric@@QAEXH@Z, matching)
 * - Derived subclass:
 *     * ChatPlayerItem (0x1ac B): ScenarioItem (+0x00..+0x57) + 4x 0x30-byte
 *       UiBitmap (+0x58..+0x117) + unsigned int slotFlags (+0x118) + 3x
 *       0x30-byte UiBitmap (+0x11c..+0x1ab). Admitted anchors:
 *       src/multi_menu_ping_item_ctor.cpp (0x126960) and
 *       src/chat_player_item_scalar_deleting_dtor.cpp (0x14de20, 267 B exact
 *       under vc42-cxx-eh, tail-jumping to ??1ScenarioItem@@QAE@XZ at 0x14df30).
 *
 * This header is additive and intentionally does not alter existing minimal
 * headers included by already-admitted VC4.2 anchor TUs.
 */

#include <stddef.h>
#include "editor_directory_item_layout.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Canonical ScenarioItem vtables already bound in config/bindings.json */
extern const void *g_scenarioItemBoundsVtable[]; /* RVA 0x1b3510 (2 slots) */
extern const void *g_scenarioItemVtable[];       /* RVA 0x1b3518 (9 slots; [0]=0x1a65e0) */

#ifdef __cplusplus
}
#endif

typedef enum ScenarioItemAlignment {
    SCENARIO_ITEM_ALIGN_LEFT = 0,
    SCENARIO_ITEM_ALIGN_CENTER = 1,
    SCENARIO_ITEM_ALIGN_RIGHT = 2
} ScenarioItemAlignment;

/*
 * Canonical 0x58-byte ScenarioItem layout shared across:
 *   - 0x1a5e10: ??0ScenarioItem@@QAE@PAX00ABUEditorString@@HHH@Z (admitted)
 *   - 0x1a5ea0: ??0ScenarioItem@@QAE@PAX00PAUUiPaletteSpec@@PAUEditorString@@HHH@Z (held)
 *   - 0x1a5f40: ?Draw@ScenarioItem@@UAEXPBUUiPoint@@PBUUiRect@@I@Z (admitted)
 *   - 0x14df30: ??1ScenarioItem@@QAE@XZ (held)
 *   - 0x1a65e0: ?ScalarDeletingDtor@ScenarioItem@@QAEPAXI@Z (held)
 */
typedef struct ScenarioItemLayout {
    EdiEditorDirectoryItemLayout base; /* +0x00..+0x43 */
    int selectionTarget;               /* +0x44 */
    int itemValue;                     /* +0x48 */
    EdiFontStyleLayout *normalFont;    /* +0x4c */
    EdiFontStyleLayout *selectedFont;  /* +0x50 */
    int alignment;                     /* +0x54 (ScenarioItemAlignment) */
} ScenarioItemLayout;                  /* size 0x58 */

/* C/C++-compatible 0x30-byte UiBitmap subobject storage (dtor 0xdce00) */
typedef struct ScenarioItemUiBitmapLayout {
    unsigned char data[0x30];          /* +0x00..+0x2f */
} ScenarioItemUiBitmapLayout;          /* size 0x30 */

/*
 * Derived 0x1ac-byte ChatPlayerItem layout (ctor 0x126960, scalar deleting
 * dtor 0x14de20 tail-jumping to ??1ScenarioItem@@QAE@XZ at 0x14df30).
 */
typedef struct ScenarioItemChatPlayerLayout {
    ScenarioItemLayout base;               /* +0x00..+0x57 */
    ScenarioItemUiBitmapLayout slotBitmap0;/* +0x58..+0x87 */
    ScenarioItemUiBitmapLayout slotBitmap1;/* +0x88..+0xb7 */
    ScenarioItemUiBitmapLayout slotBitmap2;/* +0xb8..+0xe7 */
    ScenarioItemUiBitmapLayout slotBitmap3;/* +0xe8..+0x117 */
    unsigned int slotFlags;                /* +0x118..+0x11b */
    ScenarioItemUiBitmapLayout slotBitmap4;/* +0x11c..+0x14b */
    ScenarioItemUiBitmapLayout slotBitmap5;/* +0x14c..+0x17b */
    ScenarioItemUiBitmapLayout slotBitmap6;/* +0x17c..+0x1ab */
} ScenarioItemChatPlayerLayout;            /* size 0x1ac */

#define DR_SI_STATIC_ASSERT(name, cond) \
    typedef char dr_si_static_assert_##name[(cond) ? 1 : -1]

DR_SI_STATIC_ASSERT(base_size, sizeof(EdiEditorDirectoryItemLayout) == 0x44);
DR_SI_STATIC_ASSERT(scenario_item_size, sizeof(ScenarioItemLayout) == 0x58);
DR_SI_STATIC_ASSERT(scenario_item_selection_off, offsetof(ScenarioItemLayout, selectionTarget) == 0x44);
DR_SI_STATIC_ASSERT(scenario_item_value_off, offsetof(ScenarioItemLayout, itemValue) == 0x48);
DR_SI_STATIC_ASSERT(scenario_item_normal_font_off, offsetof(ScenarioItemLayout, normalFont) == 0x4c);
DR_SI_STATIC_ASSERT(scenario_item_selected_font_off, offsetof(ScenarioItemLayout, selectedFont) == 0x50);
DR_SI_STATIC_ASSERT(scenario_item_alignment_off, offsetof(ScenarioItemLayout, alignment) == 0x54);
DR_SI_STATIC_ASSERT(ui_bitmap_size, sizeof(ScenarioItemUiBitmapLayout) == 0x30);
DR_SI_STATIC_ASSERT(chat_player_item_size, sizeof(ScenarioItemChatPlayerLayout) == 0x1ac);
DR_SI_STATIC_ASSERT(chat_player_bitmap0_off, offsetof(ScenarioItemChatPlayerLayout, slotBitmap0) == 0x58);
DR_SI_STATIC_ASSERT(chat_player_flags_off, offsetof(ScenarioItemChatPlayerLayout, slotFlags) == 0x118);
DR_SI_STATIC_ASSERT(chat_player_bitmap4_off, offsetof(ScenarioItemChatPlayerLayout, slotBitmap4) == 0x11c);
DR_SI_STATIC_ASSERT(chat_player_bitmap6_off, offsetof(ScenarioItemChatPlayerLayout, slotBitmap6) == 0x17c);

#undef DR_SI_STATIC_ASSERT

#endif /* DR_SCENARIO_ITEM_LAYOUT_H */
