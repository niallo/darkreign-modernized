#ifndef DR_ME_STATS_LAYOUT_H
#define DR_ME_STATS_LAYOUT_H

#include "dr_types.h"
/*
 * Canonical MeStats / MapEditor statistics-panel subsystem layout and callback
 * declarations (GOG 2.1.0.46 DKREIGN.EXE).
 *
 * Reconciles verified field offsets across admitted MeStats TUs
 * (src/mestats.cpp, src/me_10ee10.cpp, src/me_stats_layer_event.cpp,
 * src/recovery_10d740.cpp..src/recovery_10d8b0.cpp,
 * src/recovery_894ef925_lane12.cpp, src/editor_directory_item_ctor.cpp)
 * and the six held mestats units:
 *   - 0x10d860 (@MeStats_FormatTeamScore@4, 65 B)
 *   - 0x10d900 (@MeStats_FormatDirtyFlag@4, 46 B)
 *   - 0x10d9b0 (@MeStats_HandleTechLevelEvent@12, 122 B)
 *   - 0x10da30 (@MeStats_BuildStatsLayerPanels@4, 4459 B, vc42-cxx-eh)
 *   - 0x10eba0 (@MeStats_BuildInfoAndMiniMapPanels@4, 615 B, vc42-cxx-eh)
 *   - 0x10ee40 (@MeStats_UpdateOutstandingList@4, 707 B, vc42-cxx-eh)
 *
 * Declarations here establish verified shared ownership, field offsets, and
 * canonical callback/formatter signatures without modifying admitted TU bodies
 * or inventing unverified virtual inheritance.
 */

#include <stddef.h>
#include "map_editor_layout.h"
#include "me_menu_file_layout.h"

/*
 * Per-team editor statistics record (9 entries at _g_editorTeamCounts,
 * RVA 0x30ed3c..0x30edf0, stride 0x14 bytes).
 *
 * Note on existing bindings:
 *   - 0x30ed3c (_g_editorTeamCounts): base of teamCounts[9]
 *   - 0x30ed44 (_g_meScoreEntries): &teamCounts[0].worth (+0x08)
 *   - 0x30eddc (end-pointer in @MeStats_UpdateOutstandingList@4):
 *       &teamCounts[8] (0x30ed3c + 8 * 0x14), intentionally unbound.
 */
struct MeStatsTeamCountsLayout {
    int buildings;      /* +0x00 (0x30ed3c) */
    int units;          /* +0x04 (0x30ed40) */
    int worth;          /* +0x08 (0x30ed44; aliased by _g_meScoreEntries) */
    int unknown0c[2];   /* +0x0c..+0x13 */
};

/*
 * Per-team start-point descriptor table at _g_meStartPointTable (RVA 0x3613ec),
 * iterated across teams 0..7 in @MeStats_UpdateOutstandingList@4 (0x10ee40)
 * with stride 0x274 bytes.
 */
struct MeStatsStartPointEntryLayout {
    unsigned char raw[0x274];
};

/*
 * Verified virtual dispatch offsets on the outstanding-items list widget
 * stored at _g_meStatsOutstandingList + 0x00 (RVA 0x30ecc8; g_mapEditor + 0x3a0),
 * invoked by @MeStats_UpdateOutstandingList@4 (0x10ee40):
 *   - vtable +0x50: AppendItem(EditorDirectoryItem *) (4 call sites)
 *   - vtable +0x5c: RefreshView() (1 call site at VA 0x50f084)
 *   - vtable +0x60: ClearItems() (1 call site at VA 0x50ee99)
 *
 * Concrete virtual base ownership and EditorDirectoryItem (0x44 B,
 * src/editor_directory_item_ctor.cpp) consolidation remain gated under
 * shared-MeStats-canonical-types-virtual-ABI-and-EH.
 */
enum MeStatsOutstandingListVtableOffsets {
    kMeStatsListVtableAppendItem = 0x50,
    kMeStatsListVtableRefreshView = 0x5c,
    kMeStatsListVtableClearItems = 0x60
};

/*
 * Canonical MeStats fields within the MapEditor singleton (g_mapEditor at
 * RVA 0x30e928):
 *   +0x58  (0x30e980): foregroundFont (_g_editorForegroundFont)
 *   +0x5c  (0x30e984): headingFont
 *   +0x26c (0x30eb94): statsTechBuffer (_statsBuffer; 0x10d570, 0x10d9b0)
 *   +0x270 (0x30eb98): techLevelEditControl (written by 0x10da30 at VA 0x50e800)
 *   +0x318 (0x30ec40): miniMapPanel (written by 0x10eba0 at VA 0x50eda6)
 *   +0x3a0 (0x30ecc8): outstandingSummary (_g_meStatsOutstandingList; 0x10da30, 0x10ee10, 0x10ee40)
 *   +0x3a8 (0x30ecd0): currentTeam (_me_currentTeam; 0x10d7a0, 0x10d800, 0x10d860)
 *   +0x414 (0x30ed3c): teamCounts[9] (_g_editorTeamCounts)
 *   +0x4d8 (0x30ee00): overlayEntryCount (_statsEntryCount; 0x10d570, 0x10d780)
 *   +0x4dc (0x30ee04): waterCount (_statsCount184; 0x10d570, 0x10d740, 0x10ee40)
 *   +0x4e0 (0x30ee08): crystalCount (_statsCount1a4; 0x10d570, 0x10d760, 0x10ee40)
 */
struct MeStatsSingletonLayout {
    const void **vtable;                         /* +0x00 */
    MeUiManagerLayout *uiManager;                /* +0x04 */
    MePanelLinkLayout *rootPanel;                /* +0x08 */
    MeUiRadioGroupLayout *mainMenu;              /* +0x0c */
    MeUiRadioGroupLayout *teamMenu;              /* +0x10 */
    unsigned char unknown14[0x58 - 0x14];        /* +0x14..+0x57 */
    void *foregroundFont;                        /* +0x58 (0x30e980) */
    void *headingFont;                           /* +0x5c (0x30e984) */
    unsigned char unknown60[0x26c - 0x60];       /* +0x60..+0x26b */
    void *statsTechBuffer;                       /* +0x26c (0x30eb94, _statsBuffer) */
    void *techLevelEditControl;                  /* +0x270 (0x30eb98) */
    unsigned char unknown274[0x318 - 0x274];     /* +0x274..+0x317 */
    void *miniMapPanel;                          /* +0x318 (0x30ec40) */
    unsigned char unknown31c[0x3a0 - 0x31c];     /* +0x31c..+0x39f */
    MeTeamCountSummaryLayout outstandingSummary; /* +0x3a0..+0x3a7 (0x30ecc8) */
    int currentTeam;                             /* +0x3a8 (0x30ecd0, _me_currentTeam) */
    unsigned char unknown3ac[0x414 - 0x3ac];     /* +0x3ac..+0x413 */
    MeStatsTeamCountsLayout teamCounts[9];       /* +0x414..+0x4c7 (0x30ed3c..0x30edf0) */
    unsigned char unknown4c8[0x4d8 - 0x4c8];     /* +0x4c8..+0x4d7 */
    int overlayEntryCount;                       /* +0x4d8 (0x30ee00, _statsEntryCount) */
    int waterCount;                              /* +0x4dc (0x30ee04, _statsCount184) */
    int crystalCount;                            /* +0x4e0 (0x30ee08, _statsCount1a4) */
};

/*
 * Canonical MeStats formatter and callback signatures (GOG 2.1.0.46 RVAs):
 *   - 0x10d860: void __fastcall MeStats_FormatTeamScore(char *buffer) (65 B, vc42-squad)
 *   - 0x10d900: void __fastcall MeStats_FormatDirtyFlag(char *buffer) (46 B, vc42-squad)
 *   - 0x10d9b0: int  __fastcall MeStats_HandleTechLevelEvent(void *control, int eventCode, int param) (122 B, ret 4, vc42-squad)
 *   - 0x10da30: void __fastcall MeStats_BuildStatsLayerPanels(MeStatsSingletonLayout *editor) (4459 B, vc42-cxx-eh)
 *   - 0x10eba0: void __fastcall MeStats_BuildInfoAndMiniMapPanels(MeStatsSingletonLayout *editor) (615 B, vc42-cxx-eh)
 *   - 0x10ee40: void __fastcall MeStats_UpdateOutstandingList(MeTeamCountSummaryLayout *summary) (707 B, vc42-cxx-eh)
 */

/* Compile-time size and offset assertions matching GOG 2.1.0.46 DKREIGN.EXE. */
DR_I386_SIZE_CHECK(DrMeStatsTeamCountsSizeCheck, sizeof(MeStatsTeamCountsLayout) == 0x14);
DR_I386_SIZE_CHECK(DrMeStatsTeamCountsWorthOffCheck, offsetof(MeStatsTeamCountsLayout, worth) == 0x08);
DR_I386_SIZE_CHECK(DrMeStatsStartPointSizeCheck, sizeof(MeStatsStartPointEntryLayout) == 0x274);
DR_I386_SIZE_CHECK(DrMeStatsForegroundFontOffCheck, offsetof(MeStatsSingletonLayout, foregroundFont) == 0x58);
DR_I386_SIZE_CHECK(DrMeStatsHeadingFontOffCheck, offsetof(MeStatsSingletonLayout, headingFont) == 0x5c);
DR_I386_SIZE_CHECK(DrMeStatsTechBufOffCheck, offsetof(MeStatsSingletonLayout, statsTechBuffer) == 0x26c);
DR_I386_SIZE_CHECK(DrMeStatsTechCtrlOffCheck, offsetof(MeStatsSingletonLayout, techLevelEditControl) == 0x270);
DR_I386_SIZE_CHECK(DrMeStatsMiniMapOffCheck, offsetof(MeStatsSingletonLayout, miniMapPanel) == 0x318);
DR_I386_SIZE_CHECK(DrMeStatsOutstandingOffCheck, offsetof(MeStatsSingletonLayout, outstandingSummary) == 0x3a0);
DR_I386_SIZE_CHECK(DrMeStatsCurrentTeamOffCheck, offsetof(MeStatsSingletonLayout, currentTeam) == 0x3a8);
DR_I386_SIZE_CHECK(DrMeStatsTeamCountsOffCheck, offsetof(MeStatsSingletonLayout, teamCounts) == 0x414);
DR_I386_SIZE_CHECK(DrMeStatsOverlayCountOffCheck, offsetof(MeStatsSingletonLayout, overlayEntryCount) == 0x4d8);
DR_I386_SIZE_CHECK(DrMeStatsWaterCountOffCheck, offsetof(MeStatsSingletonLayout, waterCount) == 0x4dc);
DR_I386_SIZE_CHECK(DrMeStatsCrystalCountOffCheck, offsetof(MeStatsSingletonLayout, crystalCount) == 0x4e0);

#endif /* DR_ME_STATS_LAYOUT_H */
