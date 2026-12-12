#ifndef DR_ME_RELATION_EDITOR_LAYOUT_H
#define DR_ME_RELATION_EDITOR_LAYOUT_H

#include "dr_types.h"
/*
 * Canonical MeRelationEditor, MapEditorRecordPanel, MeScriptControls,
 * MeAiControls, and MapEditorFsm layout declarations (GOG 2.1.0.46 DKREIGN.EXE).
 *
 * Reconciles verified field offsets, subobject sizes, and vtable slots across
 * admitted MeRelationEditor anchor TUs:
 *   - src/me_relation_editor_refresh_controls.cpp  (0xdac80)
 *   - src/me_relation_editor_apply_team_value.cpp  (0xdae70)
 *   - src/me_relation_refresh.cpp                  (0xdad80)
 *   - src/editor_refresh_dbd60.cpp                 (0xdbd60)
 *   - src/entry_dbd60_ctor.cpp                     (0xeb8f0)
 *   - src/mefsm_fe810.cpp                          (0xfe810)
 *   - src/editor_10d0b0.cpp                        (0x10d0b0)
 *   - src/editor_part324_update.cpp                (0x10d240)
 *   - src/editor_behavior_controls_refresh.cpp     (0x10d120)
 *   - src/recovered_da7c0.cpp                      (0xda7c0)
 *   - src/recovery_fe1c0.cpp                       (0xfe1c0)
 * and the six held merelationeditor vc42-cxx-eh units:
 *   - 0xdaed0 (?PopulateRecordList@MapEditorRecordPanel@@QAEXXZ, 221 B)
 *   - 0xdba70 (?RefreshSideLists@MeRelationEditor@@QAEXXZ, 744 B)
 *   - 0xf4e00 (?SelectFile@MeRelationEditor@@QAEHPBD0PAUEditorString@@0@Z, 1604 B)
 *   - 0xfe200 (?Refresh@MeScriptControls@@QAEXHPAUEditorReference@@@Z, 776 B)
 *   - 0xfe510 (?Refresh@MeAiControls@@QAEXHPAUEditorReference@@@Z, 761 B)
 *   - 0xfe990 (?SelectFsm@MapEditorFsm@@QAEHHHH@Z, 310 B)
 *
 * Existing interface header include/me_relation_editor.h remains untouched so
 * admitted anchor TUs preserve exact/verified codegen. Declarations here
 * establish verified shared ownership, field offsets, item allocation sizes,
 * and canonical vtable/method RVAs without admitting held vc42-cxx-eh bodies.
 */

#include <stddef.h>
#include "editor_string.h"
#include "map_editor_layout.h"
#include "me_relation_editor.h"

/*
 * EditorReference / font-and-palette table owner (size 0x0c, Allocated-derived).
 *   ctor/dtor anchor: src/recovered_da7c0.cpp (0xda7c0, matching)
 *   +0x00: unsigned char *table (data buffer / palette table)
 *   +0x04: unsigned int count   (entry count)
 *   +0x08: int fontId           (read at 0x4fe40e in 0xfe200 and 0x4fe70f in 0xfe510;
 *                                passed to @Font_WrapAlternateLine@24)
 */
struct EditorReferenceLayout {
    unsigned char *table; /* +0x00 */
    unsigned int count;   /* +0x04 */
    int fontId;           /* +0x08 */
};

/*
 * Text box widget owned by MeScriptControls (+0x00) and MeAiControls (+0x00).
 * Verified in 0xfe200 (?Refresh@MeScriptControls@@QAEXHPAUEditorReference@@@Z)
 * and 0xfe510 (?Refresh@MeAiControls@@QAEXHPAUEditorReference@@@Z):
 *   vtable +0x20: Refresh(int)
 *   +0x4c: EditorString *labelString (or text field assigned via ??4EditorString@@QAEAAU0@PBD@Z)
 *   +0x50: char *textBuffer          (cleared to '\0' when empty, else copied)
 *   +0x5c: int cursorPos             (reset to 0 before Refresh(1))
 */
struct MeScriptTextBoxLayout : MePanelLayout {
    unsigned char unknown48[0x04]; /* +0x48..+0x4b */
    EditorString *labelString;     /* +0x4c */
    char *textBuffer;              /* +0x50 */
    unsigned char unknown54[0x08]; /* +0x54..+0x5b */
    int cursorPos;                 /* +0x5c */
};

/*
 * Summary list box widget owned by MeScriptControls (+0x08) and MeAiControls (+0x08).
 * Inherits MePanelLayout (width at +0x1c, flags at +0x24):
 *   vtable +0x20: Refresh(int)
 *   vtable +0x4c: AddItem(void *item)
 *   vtable +0x60: Clear()
 *   +0x1c: width (inherited from MeUiBoundsLayout; passed as wrap width - 4 to @Font_WrapAlternateLine@24)
 *   +0x24: flags (inherited from MePanelLayout; bit 0x200 set after populating items)
 */
struct MeScriptListBoxLayout : MePanelLayout {
};

/*
 * Embedded MeAiControls subobject at MeRelationEditor + 0x388 (size 0x0c).
 * Verified across 0xfe510 (?Refresh@MeAiControls@@QAEXHPAUEditorReference@@@Z)
 * and 0xfe810 (?SelectEndCondition@MeRelationEditor@@QAEHIII@Z):
 *   +0x00: MeScriptTextBoxLayout *nameBox       (end-condition name display)
 *   +0x04: EditorString *endCondition           (accessed via [editor + 0x38c] in 0xfe810)
 *   +0x08: MeScriptListBoxLayout *summaryListBox (wrapped end-condition summary lines)
 */
struct MeAiControlsLayout {
    MeScriptTextBoxLayout *nameBox;       /* +0x00 */
    EditorString *endCondition;           /* +0x04 */
    MeScriptListBoxLayout *summaryListBox;/* +0x08 */
};

/*
 * Embedded MeScriptControls subobject at MeRelationEditor + 0x394 (size 0x14).
 * Verified across 0xfe200 (?Refresh@MeScriptControls@@QAEXHPAUEditorReference@@@Z)
 * and 0xfe990 (?SelectFsm@MapEditorFsm@@QAEHHHH@Z):
 *   +0x00: MeScriptTextBoxLayout *nameBox        (FSM script name display)
 *   +0x04: EditorString *scriptPath              (selected script/FSM path)
 *   +0x08: MeScriptListBoxLayout *summaryListBox (wrapped script summary lines)
 *   +0x0c..+0x13: reserved/additional script control state
 */
struct MeScriptControlsLayout {
    MeScriptTextBoxLayout *nameBox;       /* +0x00 */
    EditorString *scriptPath;             /* +0x04 */
    MeScriptListBoxLayout *summaryListBox;/* +0x08 */
    unsigned char reserved0c[0x08];       /* +0x0c..+0x13 */
};

/*
 * Canonical MeRelationEditor singleton layout (_g_mapEditor at RVA 0x30e928).
 *
 * Reconciles verified offsets across include/me_relation_editor.h,
 * include/map_editor_layout.h, and the six held merelationeditor units:
 *   +0x04: frame              (MeFrame *; notified in 0xdac80, 0xdae70)
 *   +0x34: unitListPanel      (populated in 0xdba70 ?RefreshSideLists@MeRelationEditor@@QAEXXZ)
 *   +0x38: buildingListPanel  (populated in 0xdba70 ?RefreshSideLists@MeRelationEditor@@QAEXXZ)
 *   +0x3c: overlayListPanel   (populated in 0xdba70 ?RefreshSideLists@MeRelationEditor@@QAEXXZ)
 *   +0x40: recordListPanel    (MapEditorRecordPanel *; 0xdaed0 ?PopulateRecordList@MapEditorRecordPanel@@QAEXXZ)
 *   +0x54: dialogFontPalette  (EditorReferenceLayout *; passed in 0xf4e00 ?SelectFile@MeRelationEditor@@...)
 *   +0x58: reference          (EditorReferenceLayout *; passed to 0xfe200, 0xfe510, 0xf4e00)
 *   +0x5c: reference5c        (EditorReferenceLayout *)
 *   +0x60: reference60        (EditorReferenceLayout *)
 *   +0x288: flags             (bit 1 = map loaded; checked in 0xdac80, 0xdba70)
 *   +0x324: valueControls     (EditorValueControls, size 0x64; 0x10d0b0, 0x10d240)
 *   +0x388: aiControls        (MeAiControlsLayout, size 0x0c; 0xfe510, 0xfe810)
 *   +0x394: scriptControls    (MeScriptControlsLayout, size 0x14; 0xfe200, 0xfe990)
 *   +0x3a8: team              (active team index)
 *   +0x3ac: side              (active side index)
 *   +0x3b4: sideWidget        (MeControl *)
 *   +0x40c: relations[8]      (MeRelationEntry[8], size 0xa0)
 *   +0x4cc: valuePanel        (MeValuePanel *)
 */
struct MeRelationEditorLayout {
    const void **vtable;                            /* +0x00 */
    MeFrame *frame;                                 /* +0x04 */
    unsigned char unknown08[0x34 - 0x08];           /* +0x08..+0x33 */
    MePanelLayout *unitListPanel;                   /* +0x34 */
    MePanelLayout *buildingListPanel;               /* +0x38 */
    MePanelLayout *overlayListPanel;                /* +0x3c */
    MePanelLayout *recordListPanel;                 /* +0x40 */
    unsigned char unknown44[0x54 - 0x44];           /* +0x44..+0x53 */
    EditorReferenceLayout *dialogFontPalette;       /* +0x54 */
    EditorReferenceLayout *reference;               /* +0x58 */
    EditorReferenceLayout *reference5c;             /* +0x5c */
    EditorReferenceLayout *reference60;             /* +0x60 */
    unsigned char unknown64[0x288 - 0x64];          /* +0x64..+0x287 */
    unsigned int flags;                             /* +0x288 */
    unsigned char unknown28c[0x324 - 0x28c];        /* +0x28c..+0x323 */
    EditorValueControls valueControls;              /* +0x324..+0x387 */
    MeAiControlsLayout aiControls;                  /* +0x388..+0x393 */
    MeScriptControlsLayout scriptControls;          /* +0x394..+0x3a7 */
    int team;                                       /* +0x3a8 */
    int side;                                       /* +0x3ac */
    unsigned int unknown3b0;                        /* +0x3b0 */
    MeControl *sideWidget;                          /* +0x3b4 */
    unsigned char unknown3b8[0x40c - 0x3b8];        /* +0x3b8..+0x40b */
    MeRelationEntry relations[8];                   /* +0x40c..+0x4ab */
    unsigned char unknown4ac[0x4cc - 0x4ac];        /* +0x4ac..+0x4cb */
    MeValuePanel *valuePanel;                       /* +0x4cc */
};

/*
 * Verified retail heap allocation sizes for list items constructed in the
 * held merelationeditor vc42-cxx-eh units:
 *   - EntryDbd60 (constructed in 0xdaed0 via ??0EntryDbd60@@QAE@PBDH@Z): 0x38 bytes
 *   - EditorDirectoryItem (constructed in 0xfe200 and 0xfe510 via ??0EditorDirectoryItem@@QAE@PBD@Z): 0x44 bytes
 */
enum MeRelationEditorItemSizes {
    kMeEntryDbd60Size = 0x38,
    kMeEditorDirectoryItemSize = 0x44
};

/* Compile-time size and offset assertions matching GOG 2.1.0.46 DKREIGN.EXE. */
DR_I386_SIZE_CHECK(DrEditorRefSizeCheck, sizeof(EditorReferenceLayout) == 0x0c);
DR_I386_SIZE_CHECK(DrEditorRefFontOffCheck, offsetof(EditorReferenceLayout, fontId) == 0x08);
DR_I386_SIZE_CHECK(DrMeTextBoxLabelOffCheck, offsetof(MeScriptTextBoxLayout, labelString) == 0x4c);
DR_I386_SIZE_CHECK(DrMeTextBoxBufOffCheck, offsetof(MeScriptTextBoxLayout, textBuffer) == 0x50);
DR_I386_SIZE_CHECK(DrMeTextBoxCursorOffCheck, offsetof(MeScriptTextBoxLayout, cursorPos) == 0x5c);
DR_I386_SIZE_CHECK(DrMeListBoxWidthOffCheck, offsetof(MeScriptListBoxLayout, width) == 0x1c);
DR_I386_SIZE_CHECK(DrMeListBoxFlagsOffCheck, offsetof(MeScriptListBoxLayout, flags) == 0x24);
DR_I386_SIZE_CHECK(DrMeAiControlsSizeCheck, sizeof(MeAiControlsLayout) == 0x0c);
DR_I386_SIZE_CHECK(DrMeAiControlsEndCondOffCheck, offsetof(MeAiControlsLayout, endCondition) == 0x04);
DR_I386_SIZE_CHECK(DrMeAiControlsSummaryOffCheck, offsetof(MeAiControlsLayout, summaryListBox) == 0x08);
DR_I386_SIZE_CHECK(DrMeScriptControlsSizeCheck, sizeof(MeScriptControlsLayout) == 0x14);
DR_I386_SIZE_CHECK(DrMeScriptControlsPathOffCheck, offsetof(MeScriptControlsLayout, scriptPath) == 0x04);
DR_I386_SIZE_CHECK(DrMeScriptControlsSummaryOffCheck, offsetof(MeScriptControlsLayout, summaryListBox) == 0x08);
DR_I386_SIZE_CHECK(DrMeRelEdFrameOffCheck, offsetof(MeRelationEditorLayout, frame) == 0x04);
DR_I386_SIZE_CHECK(DrMeRelEdUnitListOffCheck, offsetof(MeRelationEditorLayout, unitListPanel) == 0x34);
DR_I386_SIZE_CHECK(DrMeRelEdRecordListOffCheck, offsetof(MeRelationEditorLayout, recordListPanel) == 0x40);
DR_I386_SIZE_CHECK(DrMeRelEdFontPaletteOffCheck, offsetof(MeRelationEditorLayout, dialogFontPalette) == 0x54);
DR_I386_SIZE_CHECK(DrMeRelEdRefOffCheck, offsetof(MeRelationEditorLayout, reference) == 0x58);
DR_I386_SIZE_CHECK(DrMeRelEdFlagsOffCheck, offsetof(MeRelationEditorLayout, flags) == 0x288);
DR_I386_SIZE_CHECK(DrMeRelEdValueCtrlOffCheck, offsetof(MeRelationEditorLayout, valueControls) == 0x324);
DR_I386_SIZE_CHECK(DrMeRelEdAiCtrlOffCheck, offsetof(MeRelationEditorLayout, aiControls) == 0x388);
DR_I386_SIZE_CHECK(DrMeRelEdScriptCtrlOffCheck, offsetof(MeRelationEditorLayout, scriptControls) == 0x394);
DR_I386_SIZE_CHECK(DrMeRelEdTeamOffCheck, offsetof(MeRelationEditorLayout, team) == 0x3a8);
DR_I386_SIZE_CHECK(DrMeRelEdSideOffCheck, offsetof(MeRelationEditorLayout, side) == 0x3ac);
DR_I386_SIZE_CHECK(DrMeRelEdSideWidgetOffCheck, offsetof(MeRelationEditorLayout, sideWidget) == 0x3b4);
DR_I386_SIZE_CHECK(DrMeRelEdRelationsOffCheck, offsetof(MeRelationEditorLayout, relations) == 0x40c);
DR_I386_SIZE_CHECK(DrMeRelEdValuePanelOffCheck, offsetof(MeRelationEditorLayout, valuePanel) == 0x4cc);

#endif /* DR_ME_RELATION_EDITOR_LAYOUT_H */
