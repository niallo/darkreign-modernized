#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x17c140, 0x17cb2b) (2539 bytes).
// Queue/binding symbol: @Shell_CustomGameDialogProc@24.
// Semantic name: Shell_CustomGameDialogProc.
// Resides in the Shell translation unit (Shell\shell.c); handles the custom
// mission selection dialog (control creation, mission/save list selection,
// scenario info updates, loading a custom mission or saved game, and deleting
// saved custom missions).

#include "retail_strings.h"
#include "shell.h"

struct ShellCustomSaveSettings {
    unsigned char reserved00[0x0c];
    int gameType;                   // +0x0c (RVA 0x20c22c in headerSettings)
    unsigned short missionFlag;     // +0x10 (RVA 0x20c230 in headerSettings, 0x311070 in temp)
    unsigned char reserved12[0x1e];
    char scenarioName[0x388];       // +0x30 (RVA 0x311090 in temp)
};

DR_I386_SIZE_CHECK(DrShellCustomSaveSettingsSizeCheck, sizeof(ShellCustomSaveSettings) == 0x3b8);

struct ShellControlNode {
    void *prevOrLink;               // +0x00
    ShellControlNode *parent;       // +0x04
    void *reserved08;               // +0x08
    unsigned int classTag;          // +0x0c ('TEXT' = 0x54455854)
    unsigned int reserved10;        // +0x10
    unsigned int flags;             // +0x14 (cleared with ~0xc on deselect)
};

extern "C" {
// Win32 import: RVA 0x3685ac (__imp__DeleteFileA@4)
__declspec(dllimport) int __stdcall DeleteFileA(const char *fileName);

// Existing claimed callees
void __fastcall Scenario_SetDirectoryKind(int kind);                         // RVA 0xcd00
void __fastcall Tactics_SetScenarioPaths(const char *scenarioName);          // RVA 0x102c0
void __fastcall Path_JoinParts(
    char *outPath,
    const char *baseDir,
    const char *subDir,
    const char *subSubDir,
    const char *fileName,
    const char *ext);                                                        // RVA 0x3f730
int __fastcall provisional_sub_40dd0(
    const char *key, char *outBuffer, int maxLength, int flags);             // RVA 0x40dd0
int __fastcall Save_ReadSettings(
    const char *path, ShellCustomSaveSettings *settings);                    // RVA 0x8fc30
void __fastcall Save_SetLastPath(const char *path);                          // RVA 0x90140
int __fastcall Save_HasNamedSaveDirectory(const char *saveName);             // RVA 0x17b770
void __fastcall Shell_UpdateScenarioInfo(
    const char *scenarioName,
    const char *categoryDir,
    void *sideControl,
    void *sizeControl,
    void *playersControl);                                                   // RVA 0x17bad0
int __fastcall Redwin_SendMessage(
    void *control, unsigned long msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);       // RVA 0x188f80
void *__fastcall RedWin_CreateControl(
    unsigned int classTag, void *parent, int style,
    int x, int y, int w, int h,
    dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);                                         // RVA 0x18ae70

// Existing bound globals (reusing canonical symbols from config/bindings.json)
extern int data_20bfdc;                       // RVA 0x20bfdc (button width, 100)
extern int data_20c07c;                       // RVA 0x20c07c (Load Mission X, 240)
extern int data_20c080;                       // RVA 0x20c080 (Load Mission Y, 403)
extern int data_20c084;                       // RVA 0x20c084 (Previous Menu X)
extern int data_20c088;                       // RVA 0x20c088 (Previous Menu Y, 412)
extern int data_20c08c;                       // RVA 0x20c08c (Side label/value X, 470)
extern int data_20c090;                       // RVA 0x20c090 (Side label Y, 100)
extern int data_20c094;                       // RVA 0x20c094 (Side value Y, 103)
extern int data_20c098;                       // RVA 0x20c098 (Map Size label/value X, 555)
extern int data_20c09c;                       // RVA 0x20c09c (Map Size label Y, 103)
extern int data_20c0a0;                       // RVA 0x20c0a0 (Map Size value Y, 103)
extern int data_20c0a4;                       // RVA 0x20c0a4 (Enemies label/value X, 515)
extern int data_20c0a8;                       // RVA 0x20c0a8 (Enemies label Y, 141)
extern int data_20c0ac;                       // RVA 0x20c0ac (Enemies value Y, 157)
extern int data_20c0b0;                       // RVA 0x20c0b0 (Delete button X, 120)
extern int data_20c0b4;                       // RVA 0x20c0b4 (Delete button Y, 411)
extern char *g_shellTextCursor;               // RVA 0x20c210
extern ShellCustomSaveSettings headerSettings;// RVA 0x20c220
extern char g_shellTextBufferA[];             // RVA 0x312a18
extern char g_shellTextBufferB[];             // RVA 0x312dc0
extern int g_singleByteText;                  // RVA 0x32bfe0
extern int g_hasExpansionCd;                  // RVA 0x34d6f8
extern char g_scenarioTypeDirectory[];        // RVA 0x34e0f8
extern char g_saveDirectory[];                // RVA 0x34e300

// Proposed new BSS data bindings
extern void *g_shellCustomMapSizeControl;     // RVA 0x310014
ShellControlNode *g_shellCustomSelectedItem = {}; // RVA 0x310038
extern void *g_shellCustomSideControl;        // RVA 0x310070
extern void *g_shellCustomSavedList;          // RVA 0x310d64
extern void *g_shellCustomActiveList;         // RVA 0x310fd8
ShellCustomSaveSettings g_shellCustomSaveSettings = {}; // RVA 0x311060
extern char g_shellCustomSavePath[];          // RVA 0x311418
extern void *g_shellCustomMissionsList;       // RVA 0x312b1c
extern char g_shellCustomSelectedName[];      // RVA 0x312b50
extern void *g_shellCustomEnemiesControl;     // RVA 0x312f6c

// Proposed new string literal bindings (.rdata / .data)
extern const char g_strSingleCategory[];            // RVA 0x1b20d5 ("SINGLE")
extern const char g_strSsCustomMissionSelection[];  // RVA 0x20d87c ("SS_CUSTOM_MISSION_SELECTION")
extern const char g_strSsCustomMissionsSingle[];    // RVA 0x20d898 ("SS_CUSTOM_MISSIONS")
extern const char g_strSsCustomMissionsMulti[];     // RVA 0x20d8ac ("SS_CUSTOM_MISSIONS")
extern const char g_strSsSavedCustomMissionsSingle[]; // RVA 0x20d8c0 ("SS_SAVED_CUSTOM_MISSIONS")
extern const char g_strSsSavedCustomMissionsMulti[];  // RVA 0x20d8dc ("SS_SAVED_CUSTOM_MISSIONS")
extern const char g_strSsSide[];                    // RVA 0x20d8f8 ("SS_SIDE")
extern const char g_strCustomSideDash[];            // RVA 0x20d900 ("--")
extern const char g_strSsMapSize[];                 // RVA 0x20d904 ("SS_MAP_SIZE")
extern const char g_strCustomMapSizeDash[];         // RVA 0x20d910 ("--")
extern const char g_strSsNumberOfEnemies[];         // RVA 0x20d914 ("SS_NUMBER_OF_ENEMIES")
extern const char g_strCustomEnemiesDash[];         // RVA 0x20d92c ("--")
extern const char g_strSsPreviousMenu[];            // RVA 0x20d930 ("SS_PREVIOUS_MENU")
extern const char g_strSsLoadMission[];             // RVA 0x20d944 ("SS_LOAD_MISSION")
extern const char g_strSsDelete[];                  // RVA 0x20d954 ("SS_DELETE")
extern const char g_strCustomMissionExtEmpty[];     // RVA 0x20d960 ("")
extern const char g_strCustomMissionWildcard[];     // RVA 0x20d964 ("*.*")
extern const char g_strCustomMissionDir2Empty[];    // RVA 0x20d968 ("")
extern const char g_strCustomMissionDir1Empty[];    // RVA 0x20d96c ("")
extern const char g_strCustomSaveExtEmpty[];        // RVA 0x20d970 ("")
extern const char g_strCustomSaveWildcard[];        // RVA 0x20d974 ("*.sav")
extern const char g_strCustomSaveDir2Empty[];       // RVA 0x20d97c ("")
extern const char g_strCustomSaveDir1Empty[];       // RVA 0x20d980 ("")
extern const char g_strCustomSelectSaveExtEmpty[];  // RVA 0x20d984 ("")
extern const char g_strCustomSelectSaveDir2Empty[]; // RVA 0x20d988 ("")
extern const char g_strCustomSelectSaveDir1Empty[]; // RVA 0x20d98c ("")
extern const char g_strCustomInvalidMapSizeDash[];  // RVA 0x20d990 ("--")
extern const char g_strCustomInvalidEnemiesDash[];  // RVA 0x20d994 ("--")
extern const char g_strCustomInvalidSideDash[];     // RVA 0x20d998 ("--")
extern const char g_strCustomDeleteExtEmpty[];      // RVA 0x20d99c ("")
extern const char g_strCustomDeleteWildcard[];      // RVA 0x20d9a0 ("*.sav")
extern const char g_strCustomDeleteDir2Empty[];     // RVA 0x20d9a8 ("")
extern const char g_strCustomDeleteDir1Empty[];     // RVA 0x20d9ac ("")
extern const char g_strCustomDeleteMapSizeDash[];   // RVA 0x20d9b0 ("--")
extern const char g_strCustomDeleteEnemiesDash[];   // RVA 0x20d9b4 ("--")
extern const char g_strCustomDeleteSideDash[];      // RVA 0x20d9b8 ("--")
}

// Inline copy of Shell_LookupText (out-of-line at RVA 0x178f90 in Shell\shell.c).
static inline char *__fastcall Shell_LookupCustomText(const char *key) {
    g_shellTextCursor = (g_shellTextCursor == g_shellTextBufferA)
        ? g_shellTextBufferB
        : g_shellTextBufferA;
    g_shellTextCursor[0] = '\0';
    provisional_sub_40dd0(key, g_shellTextCursor, 255, 1);
    return g_shellTextCursor;
}

// Inline copy of Shell_CreateAltTextButton (out-of-line at RVA 0x179bf0).
static inline void *__fastcall Shell_CreateCustomButton(
    void *parent,
    int x,
    int y,
    int width,
    int height,
    int buttonId,
    const char *labelText) {
    void *button = RedWin_CreateControl(
        0x4254544e, parent, 0, x, y, width, height, buttonId, 0, 0, 0);
    if (button) {
        RedWin_CreateControl(
            0x54455854, button, 0xa3, 0, 0, width, height, (dr_iptr)labelText, 10, 11, 12);
    }
    return button;
}

extern "C" int __fastcall Shell_CustomGameDialogProc(
    ShellDialogWindow *window,
    unsigned long message,
    dr_iptr p1,
    dr_iptr p2,
    dr_iptr p3,
    dr_iptr p4) {
    switch (message & 0xffff) {
    case 1: {
        g_shellCustomActiveList = 0;
        g_shellCustomSelectedItem = 0;
        headerSettings.gameType = 0xed;

        char *titleText = Shell_LookupCustomText(
            DR_STR(g_strSsCustomMissionSelection, "SS_CUSTOM_MISSION_SELECTION"));
        RedWin_CreateControl(
            0x54455854, window, 0x20, 0x140, 0, 0, 0x1e, (dr_iptr)titleText, 0xd, 0, 0);

        if (g_singleByteText) {
            char *missionsTitle = Shell_LookupCustomText(
                DR_STR(g_strSsCustomMissionsSingle, "SS_CUSTOM_MISSIONS"));
            RedWin_CreateControl(
                0x54455854, window, 0, 0x3e, 0x50, 0, 0x1e, (dr_iptr)missionsTitle, 0xd, 0, 0);
        } else {
            char *missionsTitle = Shell_LookupCustomText(
                DR_STR(g_strSsCustomMissionsMulti, "SS_CUSTOM_MISSIONS"));
            RedWin_CreateControl(
                0x54455854, window, 0, 0x3e, 0x52, 0, 0x1e, (dr_iptr)missionsTitle, 0xd, 0, 0);
        }

        if (g_singleByteText) {
            char *savedTitle = Shell_LookupCustomText(
                DR_STR(g_strSsSavedCustomMissionsSingle, "SS_SAVED_CUSTOM_MISSIONS"));
            RedWin_CreateControl(
                0x54455854, window, 0, 0x3e, 0xe6, 0, 0x1e, (dr_iptr)savedTitle, 0xd, 0, 0);
        } else {
            char *savedTitle = Shell_LookupCustomText(
                DR_STR(g_strSsSavedCustomMissionsMulti, "SS_SAVED_CUSTOM_MISSIONS"));
            RedWin_CreateControl(
                0x54455854, window, 0, 0x3e, 0xe8, 0, 0x1e, (dr_iptr)savedTitle, 0xd, 0, 0);
        }

        char *sideLabel = Shell_LookupCustomText(DR_STR(g_strSsSide, "SS_SIDE"));
        RedWin_CreateControl(
            0x54455854, window, 0x20, data_20c08c, data_20c090, 0, 0x1e, (dr_iptr)sideLabel, 0xd, 0, 0);
        g_shellCustomSideControl = RedWin_CreateControl(
            0x54455854, window, 0x20, data_20c08c, data_20c094, 0, 0x1e,
            (dr_iptr)DR_STR(g_strCustomSideDash, "--"), 6, 0, 0);

        char *mapSizeLabel = Shell_LookupCustomText(DR_STR(g_strSsMapSize, "SS_MAP_SIZE"));
        RedWin_CreateControl(
            0x54455854, window, 0x20, data_20c098, data_20c09c, 0, 0x1e, (dr_iptr)mapSizeLabel, 0xd, 0, 0);
        g_shellCustomMapSizeControl = RedWin_CreateControl(
            0x54455854, window, 0x20, data_20c098, data_20c0a0, 0, 0x1e,
            (dr_iptr)DR_STR(g_strCustomMapSizeDash, "--"), 6, 0, 0);

        char *enemiesLabel = Shell_LookupCustomText(
            DR_STR(g_strSsNumberOfEnemies, "SS_NUMBER_OF_ENEMIES"));
        RedWin_CreateControl(
            0x54455854, window, 0x20, data_20c0a4, data_20c0a8, 0, 0x1e, (dr_iptr)enemiesLabel, 0xd, 0, 0);
        g_shellCustomEnemiesControl = RedWin_CreateControl(
            0x54455854, window, 0x20, data_20c0a4, data_20c0ac, 0, 0x1e,
            (dr_iptr)DR_STR(g_strCustomEnemiesDash, "--"), 6, 0, 0);

        Shell_CreateCustomButton(
            window, data_20c084, data_20c088, data_20bfdc, 0x1e, 0xa,
            Shell_LookupCustomText(DR_STR(g_strSsPreviousMenu, "SS_PREVIOUS_MENU")));

        Shell_CreateCustomButton(
            window, data_20c07c, data_20c080, data_20bfdc, 0x1e, 0x5,
            Shell_LookupCustomText(DR_STR(g_strSsLoadMission, "SS_LOAD_MISSION")));

        Shell_CreateCustomButton(
            window, data_20c0b0, data_20c0b4, data_20bfdc, 0x1e, 0xe2,
            Shell_LookupCustomText(DR_STR(g_strSsDelete, "SS_DELETE")));

        g_shellCustomSavedList = RedWin_CreateControl(
            0x4c424f58, window, 0, 0x3c, 0xfd, 0x15a, 0x84, 8, 0, 0, 0);
        g_shellCustomMissionsList = RedWin_CreateControl(
            0x4c424f58, window, 0, 0x3c, 0x66, 0x15a, 0x76, 8, 0, 0, 0);

        Scenario_SetDirectoryKind(1);

        Path_JoinParts(
            g_shellCustomSelectedName,
            g_scenarioTypeDirectory,
            DR_STR(g_strCustomMissionDir1Empty, ""),
            DR_STR(g_strCustomMissionDir2Empty, ""),
            DR_STR(g_strCustomMissionWildcard, "*.*"),
            DR_STR(g_strCustomMissionExtEmpty, ""));
        Redwin_SendMessage(
            g_shellCustomMissionsList, 0x62, (dr_iptr)g_shellCustomSelectedName, 4, 0, 0);

        g_shellCustomSelectedName[0] = '\0';
        Path_JoinParts(
            g_shellCustomSelectedName,
            g_saveDirectory,
            DR_STR(g_strCustomSaveDir1Empty, ""),
            DR_STR(g_strCustomSaveDir2Empty, ""),
            DR_STR(g_strCustomSaveWildcard, "*.sav"),
            DR_STR(g_strCustomSaveExtEmpty, ""));
        Redwin_SendMessage(
            g_shellCustomSavedList,
            0x62,
            (dr_iptr)g_shellCustomSelectedName,
            2,
            (dr_iptr)&Save_HasNamedSaveDirectory,
            0);

        g_shellCustomSelectedName[0] = '\0';
        return 0;
    }

    case 0x30:
        switch (p1) {
        case 5:
            if (g_shellCustomMissionsList == g_shellCustomActiveList) {
                if (g_shellCustomSelectedName[0] == '\0') {
                    return 0;
                }
                Tactics_SetScenarioPaths(g_shellCustomSelectedName);
                break;
            }
            if (g_shellCustomActiveList == g_shellCustomSavedList) {
                if (g_shellCustomSavePath[0] != '\0') {
                    Save_ReadSettings(g_shellCustomSavePath, &g_shellCustomSaveSettings);
                    Save_SetLastPath(g_shellCustomSavePath);
                    if (g_shellCustomSaveSettings.missionFlag != 0) {
                        headerSettings = g_shellCustomSaveSettings;
                        window->nextScreen = g_hasExpansionCd ? 0x11 : 0x19;
                        headerSettings.missionFlag = 0;
                        return 0;
                    }
                    window->nextScreen = 8;
                }
                return 0;
            }
            break;

        case 0xe2:
            if (g_shellCustomSavePath[0] != '\0' &&
                g_shellCustomActiveList == g_shellCustomSavedList) {
                DeleteFileA(g_shellCustomSavePath);
                Redwin_SendMessage(g_shellCustomSavedList, 0x61, 0, 0, 0, 0);
                Path_JoinParts(
                    g_shellCustomSelectedName,
                    g_saveDirectory,
                    DR_STR(g_strCustomDeleteDir1Empty, ""),
                    DR_STR(g_strCustomDeleteDir2Empty, ""),
                    DR_STR(g_strCustomDeleteWildcard, "*.sav"),
                    DR_STR(g_strCustomDeleteExtEmpty, ""));
                Redwin_SendMessage(
                    g_shellCustomSavedList,
                    0x62,
                    (dr_iptr)g_shellCustomSelectedName,
                    2,
                    (dr_iptr)&Save_HasNamedSaveDirectory,
                    0);
                g_shellCustomSelectedName[0] = '\0';
                g_shellCustomSavePath[0] = '\0';
                Redwin_SendMessage(
                    g_shellCustomMapSizeControl,
                    0x70,
                    (dr_iptr)DR_STR(g_strCustomDeleteMapSizeDash, "--"),
                    -1,
                    -1,
                    -1);
                Redwin_SendMessage(
                    g_shellCustomEnemiesControl,
                    0x70,
                    (dr_iptr)DR_STR(g_strCustomDeleteEnemiesDash, "--"),
                    -1,
                    -1,
                    -1);
                Redwin_SendMessage(
                    g_shellCustomSideControl,
                    0x70,
                    (dr_iptr)DR_STR(g_strCustomDeleteSideDash, "--"),
                    -1,
                    -1,
                    -1);
            }
            return 0;

        default:
            break;
        }
        break;

    case 0x6b: {
        ShellControlNode *item = (ShellControlNode *)(dr_iptr)p1;
        if (item && item->parent && item->parent->parent) {
            void *grandParent = item->parent->parent;
            if (g_shellCustomMissionsList == grandParent &&
                item->classTag == 0x54455854 &&
                item != g_shellCustomSelectedItem) {
                if (g_shellCustomSelectedItem) {
                    g_shellCustomSelectedItem->flags &= ~0xcu;
                }
                g_shellCustomActiveList = g_shellCustomMissionsList;
                g_shellCustomSelectedItem = item;
                g_shellCustomSelectedName[0] = '\0';
                Redwin_SendMessage(item, 0x71, (dr_iptr)g_shellCustomSelectedName, 0, 0, 0);
                Shell_UpdateScenarioInfo(
                    g_shellCustomSelectedName,
                    DR_STR(g_strSingleCategory, "SINGLE"),
                    g_shellCustomSideControl,
                    g_shellCustomMapSizeControl,
                    g_shellCustomEnemiesControl);
            } else if (g_shellCustomSavedList == grandParent &&
                       item->classTag == 0x54455854 &&
                       item != g_shellCustomSelectedItem) {
                if (g_shellCustomSelectedItem) {
                    g_shellCustomSelectedItem->flags &= ~0xcu;
                }
                g_shellCustomSelectedItem = item;
                g_shellCustomActiveList = g_shellCustomSavedList;
                g_shellCustomSelectedName[0] = '\0';
                g_shellCustomSavePath[0] = '\0';
                Redwin_SendMessage(item, 0x71, (dr_iptr)g_shellCustomSelectedName, 0, 0, 0);
                Path_JoinParts(
                    g_shellCustomSavePath,
                    g_saveDirectory,
                    DR_STR(g_strCustomSelectSaveDir1Empty, ""),
                    DR_STR(g_strCustomSelectSaveDir2Empty, ""),
                    g_shellCustomSelectedName,
                    DR_STR(g_strCustomSelectSaveExtEmpty, ""));
                if (Save_ReadSettings(g_shellCustomSavePath, &g_shellCustomSaveSettings) == 0) {
                    Shell_UpdateScenarioInfo(
                        g_shellCustomSaveSettings.scenarioName,
                        DR_STR(g_strSingleCategory, "SINGLE"),
                        g_shellCustomSideControl,
                        g_shellCustomMapSizeControl,
                        g_shellCustomEnemiesControl);
                } else {
                    g_shellCustomSelectedName[0] = '\0';
                    g_shellCustomSavePath[0] = '\0';
                    Redwin_SendMessage(
                        g_shellCustomMapSizeControl,
                        0x70,
                        (dr_iptr)DR_STR(g_strCustomInvalidMapSizeDash, "--"),
                        -1,
                        -1,
                        -1);
                    Redwin_SendMessage(
                        g_shellCustomEnemiesControl,
                        0x70,
                        (dr_iptr)DR_STR(g_strCustomInvalidEnemiesDash, "--"),
                        -1,
                        -1,
                        -1);
                    Redwin_SendMessage(
                        g_shellCustomSideControl,
                        0x70,
                        (dr_iptr)DR_STR(g_strCustomInvalidSideDash, "--"),
                        -1,
                        -1,
                        -1);
                }
            }
        }
        break;
    }

    default:
        break;
    }

    int result = Shell_BaseWindowProc(
        window, message, p1, p2, p3, p4);
    if (message != 2) {
        if (window->nextScreen == 5 && g_shellCustomActiveList == 0) {
            window->nextScreen = 0;
        }
    }
    return result;
}
