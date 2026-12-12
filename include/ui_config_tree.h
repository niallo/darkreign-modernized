#ifndef DR_UI_CONFIG_TREE_H
#define DR_UI_CONFIG_TREE_H

#include "dr_types.h"
/*
 * Canonical UiConfigNode and UiConfigTree layout declarations
 * (GOG 2.1.0.46 DKREIGN.EXE).
 *
 * Reconciles verified field offsets, subobject sizes, vtable addresses,
 * and method ABIs across admitted UiConfigTree anchor TUs:
 *   - src/ui_1a4850.cpp                  (0x1a4850, ?NextToken@UiConfigTree@@QAEPADXZ, 343 B matching)
 *   - src/ui_list_box_draw.cpp           (0x1a49b0, ?Load@UiConfigTree@@QAEXXZ, 858 B behavioral)
 *   - src/recovery_d1d6a960_standby05.cpp(0x1a5060, ?LeaveSection@UiConfigTree@@QAEXXZ, 14 B exact)
 *   - src/recovery_0bc93323_lane14.cpp   (0x1a5070, _UiConfig_IgnoreValue@4, 3 B matching)
 *   - src/recovery_19f940.cpp            (0x19f940, ?LoadConfig@UiRect@@QAEHPAVUiConfigTree@@PBD@Z, 106 B matching)
 *   - src/recovery_19f9b0.cpp            (0x19f9b0, ?SaveConfig@UiRect@@QAEHPAVUiConfigTree@@PBD@Z, 106 B matching)
 *   - src/uicontrol_load_config.cpp      (0x19fc10, ?LoadConfig@UiControl@@UAEHPAVUiConfigTree@@PBD@Z, 446 B matching)
 *   - src/ui_panel_parse_button_flags.cpp(0x19fdd0, ?SaveConfig@UiControl@@UAEHPAVUiConfigTree@@PBD@Z, 372 B matching)
 *   - src/recovery_1a9d90.cpp            (0x1a9d90, ?LoadConfig@UiBitmapButton@@UAEHPAVUiConfigTree@@PBD@Z, 130 B matching)
 *   - src/recovery_1a9e20.cpp            (0x1a9e20, ?SaveConfig@UiBitmapButton@@UAEHPAVUiConfigTree@@PBD@Z, 134 B matching)
 * and the five held uiconfigtree vc42-cxx-eh units:
 *   - 0x1a4ea0 (?EnterSection@UiConfigTree@@QAEXPBD@Z, full EH extent 448 B [0x1a4ea0, 0x1a5060), FuncInfo 0x1bffc0)
 *   - 0x1a50c0 (?ExchangeInt@UiConfigTree@@QAEXPBDPAH@Z, full EH extent 572 B [0x1a50c0, 0x1a52fc), FuncInfo 0x1c0010)
 *   - 0x1a5300 (?WriteInt@UiConfigTree@@QAEXPBDPAH@Z, full EH extent 444 B [0x1a5300, 0x1a54bc), FuncInfo 0x1c0068)
 *   - 0x1a54c0 (?FindOrAddEntry@UiConfigTree@@QAEXPBDAAUEditorString@@@Z, full EH extent 670 B [0x1a54c0, 0x1a575e), FuncInfo 0x1c00b8)
 *   - 0x1a5760 (?SetValue@UiConfigTree@@QAEXPBDABUEditorString@@@Z, full EH extent 538 B [0x1a5760, 0x1a597a), FuncInfo 0x1c0128)
 * and the UiBitmapConfig config-serialization consumers:
 *   - 0x1a6e30 (?LoadConfig@UiBitmapConfig@@QAEHPAVUiConfigTree@@PBD@Z, 75 B [0x1a6e30, 0x1a6e7b))
 *   - 0x1a6e80 (?SaveConfig@UiBitmapConfig@@QAEHPAVUiConfigTree@@PBD@Z, 75 B [0x1a6e80, 0x1a6ecb))
 * and the UiRepeatConfig config-serialization consumers:
 *   - 0x1afee0 (?LoadRepeatConfig@UiRepeatConfig@@QAEXXZ, 71 B [0x1afee0, 0x1aff27))
 *   - 0x1aff30 (?SaveRepeatConfig@UiRepeatConfig@@QAEXXZ, 71 B [0x1aff30, 0x1aff77))
 */

#include <stddef.h>
#include "editor_string.h"

/*
 * Note on EditorString comparison helpers used by UiConfigTree methods:
 *   - 0x1a06b0  int EditorString::CompareNoCase(const char *rhs) const;
 *               (?CompareNoCase@EditorString@@QBEHPBD@Z, src/ti_1a06b0.cpp)
 *   - 0x1a0740  int EditorString::CompareICase(const EditorString &rhs) const;
 *               (?CompareICase@EditorString@@QBEHABU1@@Z, src/editor_string_compare_icase.cpp)
 *
 * include/editor_string.h is intentionally preserved unchanged because adding
 * member declarations to struct EditorString shifts VC4.2's internal compiler
 * EH label counter ($L* / $T*) in admitted vc42-cxx-eh anchor
 * src/ui_list_box_draw.cpp (0x1a49b0, ?Load@UiConfigTree@@QAEXXZ).
 * UiConfigTree TUs calling CompareNoCase should declare it via a local
 * forward/derived helper or in a dedicated TU-scoped declaration matching
 * ?CompareNoCase@EditorString@@QBEHPBD@Z.
 */

extern "C" {
extern const void *g_panelLinkVtable[];          /* RVA 0x1b27e8 (_g_panelLinkVtable) */
extern const void *g_uiConfigNodeVtable[];       /* RVA 0x1b34dc (_g_uiConfigNodeVtable) */
extern char g_uiConfigReadMode[];                /* RVA 0x212b58 (_g_uiConfigReadMode: "r") */
extern char g_uiConfigEmptyString[];             /* RVA 0x212b5c (_g_uiConfigEmptyString: "") */
extern char g_uiConfigNullToken[];               /* RVA 0x212b60 (_g_uiConfigNullToken: "(null)") */
extern char g_uiConfigIntegerInitialFormat[];    /* RVA 0x212ba8 (_g_uiConfigIntegerInitialFormat: "%d") */
extern char g_uiConfigIntegerDefaultFormat[];    /* RVA 0x212bac (_g_uiConfigIntegerDefaultFormat: "%d") */
extern char g_uiConfigIntFormat[];               /* RVA 0x212bb0 (_g_uiConfigIntFormat: "%d") */
extern char g_uiBitmapConfigLoadSection[];       /* RVA 0x212c00 (_g_uiBitmapConfigLoadSection: "Bitmap") */
extern char g_uiBitmapConfigLoadKeyFile[];       /* RVA 0x212c08 (_g_uiBitmapConfigLoadKeyFile: "File") */
extern char g_uiBitmapConfigSaveSection[];       /* RVA 0x212c10 (_g_uiBitmapConfigSaveSection: "Bitmap") */
extern char g_uiBitmapConfigSaveKeyFile[];       /* RVA 0x212c18 (_g_uiBitmapConfigSaveKeyFile: "File") */
extern char g_strUiRepeatDelayInitialLoad[];     /* RVA 0x213154 (_g_strUiRepeatDelayInitialLoad: "RepeatDelayInitial") */
extern char g_strUiRepeatDelayLoad[];            /* RVA 0x213168 (_g_strUiRepeatDelayLoad: "RepeatDelay") */
extern char g_strUiRepeatDelayInitialSave[];     /* RVA 0x213174 (_g_strUiRepeatDelayInitialSave: "RepeatDelayInitial") */
extern char g_strUiRepeatDelaySave[];            /* RVA 0x213188 (_g_strUiRepeatDelaySave: "RepeatDelay") */
}

/*
 * Intrusive tree link base (size 0x10).
 *   vtable: _g_panelLinkVtable (RVA 0x1b27e8)
 *   dtor:   ??1PanelLink@@QAE@XZ (RVA 0xe6180)
 */
struct UiConfigPanelLinkLayout {
    const void **vtable;                 /* +0x00 */
    UiConfigPanelLinkLayout *nextSibling;/* +0x04 */
    UiConfigPanelLinkLayout *firstChild; /* +0x08 */
    UiConfigPanelLinkLayout *parent;     /* +0x0c */
};

/*
 * Hierarchical UI configuration node (size 0x34, derived from PanelLink).
 *   vtable: _g_uiConfigNodeVtable (RVA 0x1b34dc)
 *   scalar deleting dtor: 0x1a5980 (?ScalarDeletingDtor@UiConfigNode@@QAEPAXI@Z, held)
 */
struct UiConfigNodeLayout : UiConfigPanelLinkLayout {
    EditorString key;                    /* +0x10..+0x1b */
    EditorString value;                  /* +0x1c..+0x27 */
    EditorString comment;                /* +0x28..+0x33 */
};

/*
 * UI configuration tree reader/writer (size 0x2c).
 *
 * Verified methods:
 *   0x1a4850  ?NextToken@UiConfigTree@@QAEPADXZ
 *   0x1a49b0  ?Load@UiConfigTree@@QAEXXZ
 *   0x1a4ea0  ?EnterSection@UiConfigTree@@QAEXPBD@Z                      (held, 448 B)
 *   0x1a5060  ?LeaveSection@UiConfigTree@@QAEXXZ
 *   0x1a50c0  ?ExchangeInt@UiConfigTree@@QAEXPBDPAH@Z                    (held, 572 B)
 *   0x1a5300  ?WriteInt@UiConfigTree@@QAEXPBDPAH@Z                       (held, 444 B)
 *   0x1a54c0  ?FindOrAddEntry@UiConfigTree@@QAEXPBDAAUEditorString@@@Z   (held, 670 B)
 *   0x1a5760  ?SetValue@UiConfigTree@@QAEXPBDABUEditorString@@@Z         (held, 538 B)
 */
struct UiConfigTreeLayout {
    const void **vtable;                 /* +0x00 */
    UiConfigNodeLayout *rootNode;        /* +0x04 */
    int nodeCount;                       /* +0x08 */
    UiConfigNodeLayout *currentNode;     /* +0x0c */
    EditorString filename;               /* +0x10..+0x1b */
    char *lineBuf;                       /* +0x1c */
    char *cursor;                        /* +0x20 */
    char *tokenBuf;                      /* +0x24 */
    void *file;                          /* +0x28 (FILE *) */
};

/* Compile-time size and offset assertions matching GOG 2.1.0.46 DKREIGN.EXE. */
DR_I386_SIZE_CHECK(DrUiConfigPanelLinkSizeCheck, sizeof(UiConfigPanelLinkLayout) == 0x10);
DR_I386_SIZE_CHECK(DrUiConfigPanelLinkParentOffCheck, offsetof(UiConfigPanelLinkLayout, parent) == 0x0c);
DR_I386_SIZE_CHECK(DrUiConfigNodeSizeCheck, sizeof(UiConfigNodeLayout) == 0x34);
DR_I386_SIZE_CHECK(DrUiConfigNodeKeyOffCheck, offsetof(UiConfigNodeLayout, key) == 0x10);
DR_I386_SIZE_CHECK(DrUiConfigNodeValueOffCheck, offsetof(UiConfigNodeLayout, value) == 0x1c);
DR_I386_SIZE_CHECK(DrUiConfigNodeCommentOffCheck, offsetof(UiConfigNodeLayout, comment) == 0x28);
DR_I386_SIZE_CHECK(DrUiConfigTreeSizeCheck, sizeof(UiConfigTreeLayout) == 0x2c);
DR_I386_SIZE_CHECK(DrUiConfigTreeRootOffCheck, offsetof(UiConfigTreeLayout, rootNode) == 0x04);
DR_I386_SIZE_CHECK(DrUiConfigTreeCountOffCheck, offsetof(UiConfigTreeLayout, nodeCount) == 0x08);
DR_I386_SIZE_CHECK(DrUiConfigTreeCurrentOffCheck, offsetof(UiConfigTreeLayout, currentNode) == 0x0c);
DR_I386_SIZE_CHECK(DrUiConfigTreeFilenameOffCheck, offsetof(UiConfigTreeLayout, filename) == 0x10);
DR_I386_SIZE_CHECK(DrUiConfigTreeLineBufOffCheck, offsetof(UiConfigTreeLayout, lineBuf) == 0x1c);
DR_I386_SIZE_CHECK(DrUiConfigTreeCursorOffCheck, offsetof(UiConfigTreeLayout, cursor) == 0x20);
DR_I386_SIZE_CHECK(DrUiConfigTreeTokenBufOffCheck, offsetof(UiConfigTreeLayout, tokenBuf) == 0x24);
DR_I386_SIZE_CHECK(DrUiConfigTreeFileOffCheck, offsetof(UiConfigTreeLayout, file) == 0x28);

#endif /* DR_UI_CONFIG_TREE_H */
