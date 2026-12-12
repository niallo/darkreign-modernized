#ifndef DR_ME_MENU_FILE_LAYOUT_H
#define DR_ME_MENU_FILE_LAYOUT_H

#include "dr_types.h"
/*
 * Canonical MeMenuFile / MapEditor scenario-file subsystem layout and callback
 * declarations (GOG 2.1.0.46 DKREIGN.EXE).
 *
 * Reconciles verified field offsets across admitted MeMenuFile TUs
 * (src/recovery_eefa0.cpp, src/recovery_eefc0.cpp, src/recovery_ef150.cpp,
 * src/recovery_f3680.cpp, src/recovery_f3730.cpp, src/editor_helper_f69f0.cpp,
 * src/memenu_compute_checksum.cpp, src/memenu_f7800.cpp, src/me_10ee10.cpp)
 * and the eight held memenufile units:
 *   - 0xef250 (@MeMenuFile_GetScenarioTitle@4)
 *   - 0xef2e0 (@Me_FormatPlayerCount@4)
 *   - 0xef380 (@MeMenuFile_BuildFileLayerPanels@4)
 *   - 0xf3640 (@MeMenuFile_OnCreateCommand@12; legacy alias @MeMenuFile_OnOpenCommand@12)
 *   - 0xf3660 (@MeMenuFile_OnDeleteCommand@12; legacy alias @MeMenuFile_SaveAsButtonCallback@12)
 *   - 0xf3af0 (@MeMenuFile_LoadScenario@4)
 *   - 0xf5450 (@MeMenuFile_SaveScenario@4)
 *   - 0xf5850 (?DeleteScenario@MenuEditor@@QAEXXZ)
 *
 * Declarations here establish verified shared ownership, field offsets, and
 * canonical callback/method signatures without modifying admitted TU bodies or
 * inventing unverified virtual inheritance.
 */

#include <stddef.h>
#include "editor_string.h"
#include "map_editor_layout.h"

/*
 * Intrusive scenario-directory list entry walked by @MeMenuFile_OnScenarioSelect@12
 * (RVA 0xeee50):
 *   +0x00: next entry pointer
 *   +0x28: directory/scenario name EditorString (assigned to _g_meSelectedDirectoryString)
 */
struct MeDirectoryListNodeLayout {
    MeDirectoryListNodeLayout *next; /* +0x00 */
    unsigned char unknown04[0x24];   /* +0x04..+0x27 */
    EditorString scenarioName;       /* +0x28..+0x33 */
};

/*
 * Directory list box panel pointed to by _g_meDirectoryPanel (RVA 0x30e944,
 * i.e. g_mapEditor + 0x1c).
 *   +0x50: selectedIndex (read by 0xeee50)
 *   +0x94: itemsHead (walked by 0xeee50)
 *   vtable +0x5c: RefreshView() (called by 0xef150)
 */
struct MeDirectoryListPanelLayout : MePanelLayout {
    unsigned char unknown48[0x08];       /* +0x48..+0x4f */
    int selectedIndex;                   /* +0x50 */
    unsigned char unknown54[0x40];       /* +0x54..+0x93 */
    MeDirectoryListNodeLayout *itemsHead;/* +0x94 */
    unsigned char unknown98[0x0c];       /* +0x98..+0xa3 */
};

/*
 * Active-team summary block at _g_meStatsOutstandingList (RVA 0x30ecc8).
 * Passed in ECX to @Me_CountActiveTeams@4 (RVA 0x10ee10, src/me_10ee10.cpp);
 * activeTeamCount (+0x04, RVA 0x30eccc) is read directly by
 * @Me_FormatPlayerCount@4 (RVA 0xef2e0).
 */
struct MeTeamCountSummaryLayout {
    void *teamListHead;   /* +0x00 (RVA 0x30ecc8) */
    int activeTeamCount;  /* +0x04 (RVA 0x30eccc) */
};

/*
 * Canonical MeMenuFile / MapEditor singleton fields (g_mapEditor at RVA 0x30e928).
 *
 * Verified offsets relative to 0x30e928:
 *   +0x1c (0x30e944): directoryPanel (_g_meDirectoryPanel; 0xeee50, 0xef150, 0xef380)
 *   +0x20 (0x30e948): selectedDirectoryString (_g_meSelectedDirectoryString; 0xeee50)
 *   +0x284 (0x30ebac): savedChecksum (0xf69f0, 0xf74d0, 0xf7800)
 *   +0x288 (0x30ebb0): displayFlags (_g_meDisplayFlags; bit 0 = isDirty, bit 1 = hasLoaded)
 *   +0x294 (0x30ebbc): scenarioDirState / hasExistingScenario (0xf3af0, 0xf5450, 0xf5850)
 */
struct MeMenuFileSingletonLayout {
    const void **vtable;                            /* +0x00 */
    MeUiManagerLayout *uiManager;                   /* +0x04 */
    MePanelLinkLayout *rootPanel;                   /* +0x08 */
    MeUiRadioGroupLayout *mainMenu;                 /* +0x0c */
    MeUiRadioGroupLayout *teamMenu;                 /* +0x10 */
    unsigned char unknown14[0x08];                  /* +0x14..+0x1b */
    MeDirectoryListPanelLayout *directoryPanel;     /* +0x1c (0x30e944) */
    EditorString selectedDirectoryString;           /* +0x20..+0x2b (0x30e948) */
    unsigned char unknown2c[0x284 - 0x2c];          /* +0x2c..+0x283 */
    unsigned long savedChecksum;                    /* +0x284 (0x30ebac) */
    unsigned int isDirty : 1;                       /* +0x288 bit 0 (0x30ebb0) */
    unsigned int hasLoaded : 1;                     /* +0x288 bit 1 (0x30ebb0) */
    unsigned int reservedFlags : 30;
    unsigned char unknown28c[0x294 - 0x28c];        /* +0x28c..+0x293 */
    int hasExistingScenario;                        /* +0x294 (0x30ebbc) */
};

/*
 * Canonical MeMenuFile callback and helper signatures (GOG 2.1.0.46 RVAs).
 * Button callbacks in @MeMenuFile_BuildFileLayerPanels@4 (0xef380) use 3-arg
 * __fastcall(void* control, int eventCode, int param) (ret 4):
 *   - 0xeee50: @MeMenuFile_OnScenarioSelect@12 (ScenarioList)
 *   - 0xef150: ?MeDirectoryKind_OnEvent@@YIHPAXHH@Z (ScenarioType)
 *   - 0xf3640: @MeMenuFile_OnCreateCommand@12 (Create -> 0xf5d80 @MeMenuFile_CreateScenario@4)
 *   - 0xf3660: @MeMenuFile_OnDeleteCommand@12 (FileDelete -> 0xf5850 ?DeleteScenario@MenuEditor@@QAEXXZ)
 *   - 0xf3680: @MeMenuFile_OnLoad@12 (Load -> 0xf3af0 @MeMenuFile_LoadScenario@4)
 *   - 0xf3730: @MeMenuFile_SaveButtonCallback@12 (Save -> 0xf5450 @MeMenuFile_SaveScenario@4)
 *   - 0xeefa0: @MeMenuFile_OnSaveAsCommand@12 (SaveAs -> 0xf6b80 @MeMenuFile_SaveScenarioAs@4)
 *   - 0xeefc0: @MeMenuFile_OnExit@12 (Launch / exit)
 *   - 0xef090: @MeMenu_OnMenuButton@12 (Menu)
 *   - 0xeeee0: @MeMenu_OnQuitButton@12 (Quit)
 */

/* Compile-time size and offset assertions matching GOG 2.1.0.46 DKREIGN.EXE. */
DR_I386_SIZE_CHECK(DrMeDirListNodeNameOffCheck, offsetof(MeDirectoryListNodeLayout, scenarioName) == 0x28);
DR_I386_SIZE_CHECK(DrMeDirListPanelSizeCheck, sizeof(MeDirectoryListPanelLayout) == 0xa4);
DR_I386_SIZE_CHECK(DrMeDirListPanelSelIdxOffCheck, offsetof(MeDirectoryListPanelLayout, selectedIndex) == 0x50);
DR_I386_SIZE_CHECK(DrMeDirListPanelHeadOffCheck, offsetof(MeDirectoryListPanelLayout, itemsHead) == 0x94);
DR_I386_SIZE_CHECK(DrMeTeamCountSummaryOffCheck, offsetof(MeTeamCountSummaryLayout, activeTeamCount) == 0x04);
DR_I386_SIZE_CHECK(DrMeMenuFileDirPanelOffCheck, offsetof(MeMenuFileSingletonLayout, directoryPanel) == 0x1c);
DR_I386_SIZE_CHECK(DrMeMenuFileSelStrOffCheck, offsetof(MeMenuFileSingletonLayout, selectedDirectoryString) == 0x20);
DR_I386_SIZE_CHECK(DrMeMenuFileChecksumOffCheck, offsetof(MeMenuFileSingletonLayout, savedChecksum) == 0x284);
DR_I386_SIZE_CHECK(DrMeMenuFileHasExistOffCheck, offsetof(MeMenuFileSingletonLayout, hasExistingScenario) == 0x294);

#endif /* DR_ME_MENU_FILE_LAYOUT_H */
