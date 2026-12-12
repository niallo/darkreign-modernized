#include "state_views.h"
#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x17cd60, 0x17df5c) (4604 bytes).
// Queue/binding symbol: @Shell_LoadSaveDialogProc@24.
// Semantic name: Shell_LoadSaveDialogProc.
// Resides in the Shell translation unit (Shell\shell.c); handles the Load/Save
// fixed-mission dialog (control creation, paint with inline save-name edit box,
// keyboard input for save-name editing, Load/Save/Delete button actions, and
// list-box selection metadata display).

#include <string.h>

#include "graph_draw.h"
#include "redwin_control.h"
#include "retail_strings.h"

struct ShellDialogWindow {
    RedwinControl control;          // +0x00 .. +0x4f
    unsigned char shellState[0x10]; // +0x50 .. +0x5f
    int nextScreen;                 // +0x60
};

DR_I386_SIZE_CHECK(DrShellDialogWindowSizeCheck, sizeof(ShellDialogWindow) == 0x64);

struct ShellControlNode {
    void *prevOrLink;               // +0x00
    ShellControlNode *parent;       // +0x04
    void *reserved08;               // +0x08
    unsigned int classTag;          // +0x0c ('TEXT' = 0x54455854)
};

struct LoadSaveSettings {
    unsigned char reserved00[0x10]; // +0x00 .. +0x0f
    unsigned short missionFlag;     // +0x10 (RVA 0x30fbe8 in g_loadSaveSettings)
    unsigned short isExpansion;     // +0x12 (RVA 0x30fbea in g_loadSaveSettings)
    unsigned char reserved14[0x04]; // +0x14 .. +0x17
    int progressionId;              // +0x18 (RVA 0x30fbf0 in g_loadSaveSettings)
    unsigned char reserved1c[0x06]; // +0x1c .. +0x21
    unsigned short xeniteMission;   // +0x22 (RVA 0x30fbfa in g_loadSaveSettings)
    unsigned char reserved24[0x02]; // +0x24 .. +0x25
    unsigned short shadowhandMission; // +0x26 (RVA 0x30fbfe in g_loadSaveSettings)
    int locationId;                 // +0x28 (RVA 0x30fc00 in g_loadSaveSettings)
    unsigned char reserved2c[0x38c];// +0x2c .. +0x3b7
};

DR_I386_SIZE_CHECK(DrLoadSaveSettingsSizeCheck, sizeof(LoadSaveSettings) == 0x3b8);

struct EditBox;

extern "C" {
// Win32 / CRT imports
int __stdcall DeleteFileA(const char *fileName); // RVA 0x3685ac
int __cdecl sprintf(char *buf, const char *fmt, ...); // RVA 0x368704

// Existing claimed/bound callees
void __fastcall Path_JoinParts(
    char *outPath,
    const char *baseDir,
    const char *subDir,
    const char *subSubDir,
    const char *fileName,
    const char *ext);                                                  // RVA 0x3f730
int __fastcall provisional_sub_40dd0(
    const char *key, char *outBuffer, int maxLength, int flags);       // RVA 0x40dd0
void __fastcall EditBox_Init(
    EditBox *editBox, int left, int top, int width, int fontIndex,
    char *textBuf, int maxWidthOrColor, int cursorPos, int minCursorPos,
    int maxChars, int align);                                          // RVA 0x71100
int __fastcall EditBox_HandleKey(
    EditBox *editBox, int scanCode, unsigned char keyChar,
    int modifiers);                                                    // RVA 0x711d0
void __fastcall EditBox_Draw(EditBox *editBox);                        // RVA 0x712a0
int __fastcall provisional_Save_c_routine_at_0x8f6b0(
    const char *savePath, int flags);                                  // RVA 0x8f6b0
int __fastcall Save_ReadSettings(
    const char *path, LoadSaveSettings *settings);                     // RVA 0x8fc30
void __fastcall Save_SetLastPath(const char *path);                    // RVA 0x90140
void __fastcall Graph_FillBitmapRect(
    GraphBitmap *bitmap, const GraphClipRect *clip, int flags,
    int x, int y, int width, int height, int color);                   // RVA 0x9d010
int __fastcall Shell_BaseWindowProc(
    void *window, unsigned int msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);   // RVA 0x179540
int __fastcall Shell_HasSaveDirectory(const char *saveName);           // RVA 0x17b7b0
int __fastcall Redwin_SendMessage(
    void *control, dr_uptr msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4); // RVA 0x188f80
void *__fastcall RedWin_CreateControl(
    unsigned int classTag, void *parent, int style,
    int x, int y, int w, int h,
    dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);                                   // RVA 0x18ae70

// Existing bound .data globals (reusing canonical names from config/bindings.json)
extern int data_20bfd4;                     // RVA 0x20bfd4
extern int data_20bfdc;                     // RVA 0x20bfdc (button width)
extern int g_loadSavePrevMenuBtnX;          // RVA 0x20c0c8
extern int g_loadSavePrevMenuBtnY;          // RVA 0x20c0cc
extern int g_loadSaveLoadBtnX;              // RVA 0x20c0d0
extern int g_loadSaveLoadBtnY;              // RVA 0x20c0d4
extern int g_loadSaveSaveBtnX;              // RVA 0x20c0d8
extern int g_loadSaveSaveBtnY;              // RVA 0x20c0dc
extern int g_loadSaveDeleteBtnX;            // RVA 0x20c0e0
extern int g_loadSaveDeleteBtnY;            // RVA 0x20c0e4
extern int g_loadSaveListBoxX;              // RVA 0x20c0e8
extern int g_loadSaveListBoxY;              // RVA 0x20c0ec
extern int g_loadSaveListBoxW;              // RVA 0x20c0f0
extern int g_loadSaveListBoxH;              // RVA 0x20c0f4
extern int g_loadSaveListTitleX;            // RVA 0x20c0f8
extern int g_loadSaveListTitleY;            // RVA 0x20c0fc
extern int g_loadSaveLocationX;             // RVA 0x20c100
extern int g_loadSaveLocationLabelY;        // RVA 0x20c104
extern int g_loadSaveLocationValueY;        // RVA 0x20c108
extern int g_loadSaveProgX;                 // RVA 0x20c10c
extern int g_loadSaveProgLabelY;            // RVA 0x20c110
extern int g_loadSaveProgLine1Y;            // RVA 0x20c114
extern int g_loadSaveProgLine2Y;            // RVA 0x20c118
extern int g_loadSaveProgLine3Y;            // RVA 0x20c11c
extern int g_loadSaveSelectedNameX;         // RVA 0x20c120
extern int g_loadSaveSelectedNameY;         // RVA 0x20c124
extern int g_saveEditLeft;                  // RVA 0x20c128
extern int g_saveEditTop;                   // RVA 0x20c12c
extern int g_saveEditWidth;                 // RVA 0x20c130
extern int g_saveClearLeft;                 // RVA 0x20c134
extern int g_saveClearTop;                  // RVA 0x20c138
extern int g_saveClearWidth;                // RVA 0x20c13c
extern int g_saveClearHeight;               // RVA 0x20c140
extern char *g_shellTextCursor;             // RVA 0x20c210
extern LoadSaveSettings headerSettings;     // RVA 0x20c220

// Existing bound .bss globals
LoadSaveSettings g_loadSaveSettings = {}; // RVA 0x30fbd8
extern EditBox g_loadSaveEditBox;           // RVA 0x3101d8
extern int g_loadSaveEditActive;            // RVA 0x3105d0
extern void *g_loadSaveNameText;            // RVA 0x3105f8
extern char g_loadSaveEditText[];           // RVA 0x3106e8
extern int g_loadSaveLastKeyStamp;          // RVA 0x3107e8
extern char g_loadSaveSelectedPath[];       // RVA 0x310c00
extern int g_loadSavePromptOffset;          // RVA 0x310d24
extern void *g_loadSaveLocationText;        // RVA 0x310d2c
extern char g_loadSaveWorkBuf[];            // RVA 0x311560
extern void *g_loadSaveSelectedOwner;       // RVA 0x311660
extern char g_shellTextBufferA[];           // RVA 0x312a18
extern void *g_loadSaveXeniteText;          // RVA 0x312b20
extern void *g_loadSaveProgText;            // RVA 0x312b24
extern void *g_loadSaveListBox;             // RVA 0x312b2c
extern int g_loadSaveHasValidHeader;        // RVA 0x312db0
extern char g_shellTextBufferB[];           // RVA 0x312dc0
extern void *g_loadSaveShadowhandText;      // RVA 0x312f40
extern int g_hasExpansionCd;                // RVA 0x34d6f8
extern char g_saveDirectory[];              // RVA 0x34e300
extern char g_scenarioBaseName[];           // RVA 0x34e718

// Existing bound .data string literals (reusing canonical names from config/bindings.json)
extern const char g_saveEmptyName[];               // RVA 0x20d9bc ("")
extern const char g_shellSaveExtension[];          // RVA 0x20d9c0 (".sav")
extern const char g_saveFirstPart[];               // RVA 0x20d9c8 ("")
extern const char g_saveSecondPart[];              // RVA 0x20d9cc ("")
extern const char g_savePromptName[];              // RVA 0x20d9d0 ("SS_SAVE_PROMPT")
extern const char g_savePromptFormat[];            // RVA 0x20d9e0 ("%s %s")
extern const char g_saveFileSuffix[];              // RVA 0x20d9e8 (".sav")
extern const char g_savePromptLengthName[];        // RVA 0x20d9f0 ("SS_SAVE_PROMPT")
extern const char g_strLoadSaveTitle[];            // RVA 0x20da00 ("SS_LOAD_SAVED_GAME")
extern const char g_strSsSavedFixedMissions[];     // RVA 0x20da14 ("SS_SAVED_FIXED_MISSIONS")
extern const char g_strSsSaveLocation[];           // RVA 0x20da2c ("SS_SAVE_LOCATION")
extern const char g_strLoadSaveDashInitLoc[];      // RVA 0x20da40 ("--")
extern const char g_strSsMissionProgression[];     // RVA 0x20da44 ("SS_MISSION_PROGRESSION")
extern const char g_strLoadSaveDashInitProg[];     // RVA 0x20da5c ("--")
extern const char g_strLoadSaveDashInitXenite[];   // RVA 0x20da60 ("--")
extern const char g_strLoadSaveDashInitShadow[];   // RVA 0x20da64 ("--")
extern const char g_strLoadSaveDashInitName[];     // RVA 0x20da68 ("--")
extern const char g_strLoadSavePrevMenu[];         // RVA 0x20da6c ("SS_PREVIOUS_MENU")
extern const char g_strLoadSaveLoadMission[];      // RVA 0x20da80 ("SS_LOAD_MISSION")
extern const char g_strLoadSaveDelete[];           // RVA 0x20da90 ("SS_DELETE")
extern const char g_strSsSaveMission[];            // RVA 0x20da9c ("SS_SAVE_MISSION")
extern const char g_strLoadSaveInitExt[];          // RVA 0x20daac ("")
extern const char g_strLoadSaveInitWildcard[];     // RVA 0x20dab0 ("*.sav")
extern const char g_strLoadSaveInitSubDir2[];      // RVA 0x20dab8 ("")
extern const char g_strLoadSaveInitSubDir1[];      // RVA 0x20dabc ("")
extern const char g_strLoadSaveSelExt[];           // RVA 0x20dac0 ("")
extern const char g_strLoadSaveSelSubDir2[];       // RVA 0x20dac4 ("")
extern const char g_strLoadSaveSelSubDir1[];       // RVA 0x20dac8 ("")
extern const char g_strSsMissionProgressionFmt[];  // RVA 0x20dacc ("SS_MISSION_PROGRESSION_%02d")
extern const char g_strSsMissionXeniteFmt[];       // RVA 0x20dae8 ("SS_MISSION_XENITE_%02d")
extern const char g_strSsMissionShadowhandFmt[];   // RVA 0x20db00 ("SS_MISSION_SHADOWHAND_%02d")
extern const char g_strSsMissionLocationExp[];     // RVA 0x20db1c ("SS_MISSION_LOCATION_EXP")
extern const char g_strSsMissionLocationCube[];    // RVA 0x20db34 ("SS_MISSION_LOCATION_CUBE")
extern const char g_strLoadSavePlainStrFmt[];      // RVA 0x20db50 ("%s")
extern const char g_strSsMissionLocationFmt[];     // RVA 0x20db54 ("SS_MISSION_LOCATION_%02d")
extern const char g_strLoadSaveDashFailProg[];     // RVA 0x20db70 ("--")
extern const char g_strLoadSaveDashFailXenite[];   // RVA 0x20db74 ("--")
extern const char g_strLoadSaveDashFailShadow[];   // RVA 0x20db78 ("--")
extern const char g_strLoadSaveDashFailLoc[];      // RVA 0x20db7c ("--")
extern const char g_strLoadSaveDashFailName[];     // RVA 0x20db80 ("--")
extern const char g_strLoadSaveKeyExt[];           // RVA 0x20db84 ("")
extern const char g_strLoadSaveKeyWildcard[];      // RVA 0x20db88 ("*.sav")
extern const char g_strLoadSaveKeySubDir2[];       // RVA 0x20db90 ("")
extern const char g_strLoadSaveKeySubDir1[];       // RVA 0x20db94 ("")
extern const char g_strLoadSaveDashKeyProg[];      // RVA 0x20db98 ("--")
extern const char g_strLoadSaveDashKeyXenite[];    // RVA 0x20db9c ("--")
extern const char g_strLoadSaveDashKeyShadow[];    // RVA 0x20dba0 ("--")
extern const char g_strLoadSaveDashKeyLoc[];       // RVA 0x20dba4 ("--")
extern const char g_strLoadSaveDashKeyName[];      // RVA 0x20dba8 ("--")
extern const char g_strLoadSaveDelExt[];           // RVA 0x20dbac ("")
extern const char g_strLoadSaveDelWildcard[];      // RVA 0x20dbb0 ("*.sav")
extern const char g_strLoadSaveDelSubDir2[];       // RVA 0x20dbb8 ("")
extern const char g_strLoadSaveDelSubDir1[];       // RVA 0x20dbbc ("")
extern const char g_strLoadSaveDashDelProg[];      // RVA 0x20dbc0 ("--")
extern const char g_strLoadSaveDashDelXenite[];    // RVA 0x20dbc4 ("--")
extern const char g_strLoadSaveDashDelShadow[];    // RVA 0x20dbc8 ("--")
extern const char g_strLoadSaveDashDelLoc[];       // RVA 0x20dbcc ("--")
extern const char g_strLoadSaveDashDelName[];      // RVA 0x20dbd0 ("--")
extern const char g_strLoadSaveBtnExt[];           // RVA 0x20dbd4 ("")
extern const char g_strLoadSaveBtnWildcard[];      // RVA 0x20dbd8 ("*.sav")
extern const char g_strLoadSaveBtnSubDir2[];       // RVA 0x20dbe0 ("")
extern const char g_strLoadSaveBtnSubDir1[];       // RVA 0x20dbe4 ("")
extern const char g_strLoadSaveDashBtnProg[];      // RVA 0x20dbe8 ("--")
extern const char g_strLoadSaveDashBtnXenite[];    // RVA 0x20dbec ("--")
extern const char g_strLoadSaveDashBtnShadow[];    // RVA 0x20dbf0 ("--")
extern const char g_strLoadSaveDashBtnLoc[];       // RVA 0x20dbf4 ("--")
extern const char g_strLoadSaveDashBtnName[];      // RVA 0x20dbf8 ("--")
extern const char g_strLoadSaveEmptySeed[];        // RVA 0x20dbfc ("")
}

// Inline copy of Shell_LookupText (out-of-line at RVA 0x178f90 in Shell\shell.c).
static inline char *__fastcall Shell_LookupLoadSaveText(const char *key) {
    g_shellTextCursor = (g_shellTextCursor == g_shellTextBufferA)
        ? g_shellTextBufferB
        : g_shellTextBufferA;
    g_shellTextCursor[0] = '\0';
    provisional_sub_40dd0(key, g_shellTextCursor, 255, 1);
    return g_shellTextCursor;
}

// Inline copy of Shell_CreateAltTextButton (out-of-line at RVA 0x179bf0).
static inline void __fastcall Shell_CreateLoadSaveButton(
    void *parent,
    int x,
    int y,
    int width,
    int height,
    int buttonId,
    const char *labelText) {
    void *button = RedWin_CreateControl(
        0x4254544e, parent, 0, x, y, width, height, buttonId, 0, 0, 0);
    if (button != 0) {
        RedWin_CreateControl(
            0x54455854, button, 0xa3, 0, 0, width, height,
            (dr_iptr)labelText, 10, 11, 12);
    }
}

static inline void Shell_CommitLoadSaveEdit(char *savePathBuf) {
    char *saveName = &g_loadSaveEditText[g_loadSavePromptOffset];
    if (saveName[0] == DR_STR(g_saveEmptyName, "")[0]) {
        g_loadSaveEditActive = 0;
    } else {
        Path_JoinParts(
            savePathBuf,
            g_saveDirectory,
            DR_STR(g_saveSecondPart, ""),
            DR_STR(g_saveFirstPart, ""),
            saveName,
            DR_STR(g_shellSaveExtension, ".sav"));
        g_scenarioBaseName[0] = '\0';
        g_shellPendingTransition = 1;
        provisional_Save_c_routine_at_0x8f6b0(savePathBuf, 1);
        g_shellPendingTransition = 0;
        g_loadSaveEditActive = 0;
        data_20bfd4 = 0;
    }
}

static inline void Shell_BeginLoadSaveEdit(const char *seedName) {
    // The first real key in a fresh process has sequence number zero.
    g_loadSaveLastKeyStamp = -1;
    g_loadSaveEditActive = 1;
    sprintf(
        g_loadSaveEditText,
        DR_STR(g_savePromptFormat, "%s %s"),
        Shell_LookupLoadSaveText(DR_STR(g_savePromptName, "SS_SAVE_PROMPT")),
        seedName);
    if (strcmp(&g_loadSaveEditText[strlen(g_loadSaveEditText) - 4],
               DR_STR(g_saveFileSuffix, ".sav")) == 0) {
        g_loadSaveEditText[strlen(g_loadSaveEditText) - 4] = '\0';
    }
    g_loadSavePromptOffset =
        (int)strlen(Shell_LookupLoadSaveText(
            DR_STR(g_savePromptLengthName, "SS_SAVE_PROMPT"))) + 1;
    EditBox_Init(
        &g_loadSaveEditBox,
        g_saveEditLeft,
        g_saveEditTop,
        g_saveEditWidth,
        1,
        g_loadSaveEditText,
        0xffff,
        (int)strlen(g_loadSaveEditText),
        g_loadSavePromptOffset,
        0xef,
        0);
    Graph_FillBitmapRect(
        Graph_GetDrawBitmap(),
        0,
        0,
        g_saveClearLeft,
        g_saveClearTop,
        g_saveClearWidth,
        g_saveClearHeight,
        0);
    EditBox_Draw(&g_loadSaveEditBox);
}

extern "C" int __fastcall Shell_LoadSaveDialogProc(
    void *window, unsigned int msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4) {
    ShellDialogWindow *dialog = (ShellDialogWindow *)window;
    char savePath[260];

    switch ((unsigned short)msg) {
    case 1:
        g_loadSaveSelectedOwner = 0;
        RedWin_CreateControl(
            0x54455854, window, 0x20, 0x140, 0, 0, 0x1e,
            (dr_iptr)Shell_LookupLoadSaveText(
                DR_STR(g_strLoadSaveTitle, "SS_LOAD_SAVED_GAME")),
            0xd, 0, 0);
        RedWin_CreateControl(
            0x54455854, window, 0x20,
            g_loadSaveListTitleX, g_loadSaveListTitleY, 0, 0x1e,
            (dr_iptr)Shell_LookupLoadSaveText(
                DR_STR(g_strSsSavedFixedMissions, "SS_SAVED_FIXED_MISSIONS")),
            0xd, 0, 0);
        RedWin_CreateControl(
            0x54455854, window, 0x20,
            g_loadSaveLocationX, g_loadSaveLocationLabelY, 0, 0x1e,
            (dr_iptr)Shell_LookupLoadSaveText(
                DR_STR(g_strSsSaveLocation, "SS_SAVE_LOCATION")),
            0xd, 0, 0);
        g_loadSaveLocationText = RedWin_CreateControl(
            0x54455854, window, 0x20,
            g_loadSaveLocationX, g_loadSaveLocationValueY, 0, 0x1e,
            (dr_iptr)DR_STR(g_strLoadSaveDashInitLoc, "--"),
            6, 0, 0);
        RedWin_CreateControl(
            0x54455854, window, 0x20,
            g_loadSaveProgX, g_loadSaveProgLabelY, 0, 0x1e,
            (dr_iptr)Shell_LookupLoadSaveText(
                DR_STR(g_strSsMissionProgression, "SS_MISSION_PROGRESSION")),
            0xd, 0, 0);
        g_loadSaveProgText = RedWin_CreateControl(
            0x54455854, window, 0x20,
            g_loadSaveProgX, g_loadSaveProgLine1Y, 0, 0x1e,
            (dr_iptr)DR_STR(g_strLoadSaveDashInitProg, "--"),
            6, 0, 0);
        g_loadSaveXeniteText = RedWin_CreateControl(
            0x54455854, window, 0x20,
            g_loadSaveProgX, g_loadSaveProgLine2Y, 0, 0x1e,
            (dr_iptr)DR_STR(g_strLoadSaveDashInitXenite, "--"),
            6, 0, 0);
        g_loadSaveShadowhandText = RedWin_CreateControl(
            0x54455854, window, 0x20,
            g_loadSaveProgX, g_loadSaveProgLine3Y, 0, 0x1e,
            (dr_iptr)DR_STR(g_strLoadSaveDashInitShadow, "--"),
            6, 0, 0);
        g_loadSaveNameText = RedWin_CreateControl(
            0x54455854, window, 0x20,
            g_loadSaveSelectedNameX, g_loadSaveSelectedNameY, 0, 0x1e,
            (dr_iptr)DR_STR(g_strLoadSaveDashInitName, "--"),
            6, 0, 0);

        Shell_CreateLoadSaveButton(
            window, g_loadSavePrevMenuBtnX, g_loadSavePrevMenuBtnY,
            data_20bfdc, 0x1e, 9,
            Shell_LookupLoadSaveText(
                DR_STR(g_strLoadSavePrevMenu, "SS_PREVIOUS_MENU")));
        Shell_CreateLoadSaveButton(
            window, g_loadSaveLoadBtnX, g_loadSaveLoadBtnY,
            data_20bfdc, 0x1e, 5,
            Shell_LookupLoadSaveText(
                DR_STR(g_strLoadSaveLoadMission, "SS_LOAD_MISSION")));
        Shell_CreateLoadSaveButton(
            window, g_loadSaveDeleteBtnX, g_loadSaveDeleteBtnY,
            data_20bfdc, 0x1e, 0xe4,
            Shell_LookupLoadSaveText(
                DR_STR(g_strLoadSaveDelete, "SS_DELETE")));
        if (g_hasExpansionCd != 0) {
            Shell_CreateLoadSaveButton(
                window, g_loadSaveSaveBtnX, g_loadSaveSaveBtnY,
                data_20bfdc, 0x1e, 0xe3,
                Shell_LookupLoadSaveText(
                    DR_STR(g_strSsSaveMission, "SS_SAVE_MISSION")));
        }

        g_loadSaveListBox = RedWin_CreateControl(
            0x4c424f58, window, 0,
            g_loadSaveListBoxX, g_loadSaveListBoxY,
            g_loadSaveListBoxW, g_loadSaveListBoxH,
            8, 0, 0, 0);
        Path_JoinParts(
            g_loadSaveWorkBuf,
            g_saveDirectory,
            DR_STR(g_strLoadSaveInitSubDir1, ""),
            DR_STR(g_strLoadSaveInitSubDir2, ""),
            DR_STR(g_strLoadSaveInitWildcard, "*.sav"),
            DR_STR(g_strLoadSaveInitExt, ""));
        Redwin_SendMessage(
            g_loadSaveListBox, 0x62, (dr_iptr)g_loadSaveWorkBuf, 2,
            (dr_iptr)&Shell_HasSaveDirectory, 0);
        g_loadSaveWorkBuf[0] = '\0';
        g_loadSaveEditActive = 0;
        g_loadSaveHasValidHeader = 0;
        return 0;

    case 16: {
        int result = Shell_BaseWindowProc(window, msg, p1, p2, p3, p4);
        if (g_loadSaveEditActive != 0) {
            Graph_FillBitmapRect(
                Graph_GetDrawBitmap(),
                0,
                0,
                g_saveClearLeft,
                g_saveClearTop,
                g_saveClearWidth,
                g_saveClearHeight,
                0);
            EditBox_Draw(&g_loadSaveEditBox);
        }
        return result;
    }

    case 44:
        if (g_loadSaveEditActive != 0) {
            if ((char)p1 == '\r') {
                Shell_CommitLoadSaveEdit(savePath);
                Redwin_SendMessage(g_loadSaveListBox, 0x61, 0, 0, 0, 0);
                Path_JoinParts(
                    g_loadSaveWorkBuf,
                    g_saveDirectory,
                    DR_STR(g_strLoadSaveKeySubDir1, ""),
                    DR_STR(g_strLoadSaveKeySubDir2, ""),
                    DR_STR(g_strLoadSaveKeyWildcard, "*.sav"),
                    DR_STR(g_strLoadSaveKeyExt, ""));
                Redwin_SendMessage(
                    g_loadSaveListBox, 0x62, (dr_iptr)g_loadSaveWorkBuf, 2,
                    (dr_iptr)&Shell_HasSaveDirectory, 0);
                g_loadSaveHasValidHeader = 0;
                g_loadSaveWorkBuf[0] = '\0';
                g_loadSaveSelectedPath[0] = '\0';
                Redwin_SendMessage(
                    g_loadSaveProgText, 0x70,
                    (dr_iptr)DR_STR(g_strLoadSaveDashKeyProg, "--"), -1, -1, -1);
                Redwin_SendMessage(
                    g_loadSaveXeniteText, 0x70,
                    (dr_iptr)DR_STR(g_strLoadSaveDashKeyXenite, "--"), -1, -1, -1);
                Redwin_SendMessage(
                    g_loadSaveShadowhandText, 0x70,
                    (dr_iptr)DR_STR(g_strLoadSaveDashKeyShadow, "--"), -1, -1, -1);
                Redwin_SendMessage(
                    g_loadSaveLocationText, 0x70,
                    (dr_iptr)DR_STR(g_strLoadSaveDashKeyLoc, "--"), -1, -1, -1);
                Redwin_SendMessage(
                    g_loadSaveNameText, 0x70,
                    (dr_iptr)DR_STR(g_strLoadSaveDashKeyName, "--"), -1, -1, -1);
            } else if (g_loadSaveLastKeyStamp != p4) {
                g_loadSaveLastKeyStamp = p4;
                return EditBox_HandleKey(
                    &g_loadSaveEditBox, (unsigned char)p2,
                    (unsigned char)p1, p3);
            }
        }
        break;

    case 48:
        if (p1 == 5) {
            if (g_loadSaveSelectedOwner == 0) {
                dialog->nextScreen = 0;
                return 0;
            }
            if (g_loadSaveSelectedOwner != g_loadSaveListBox) {
                break;
            }
            if (g_loadSaveSelectedPath[0] != '\0') {
                Save_ReadSettings(g_loadSaveSelectedPath, &g_loadSaveSettings);
                data_20bfd4 = 0;
                Save_SetLastPath(g_loadSaveSelectedPath);
                if (g_loadSaveSettings.missionFlag != 0) {
                    headerSettings = g_loadSaveSettings;
                    dialog->nextScreen =
                        (g_loadSaveSettings.isExpansion != 0) ? 0x11 : 0x19;
                    g_shellPendingTransition = 0;
                    return 0;
                }
                dialog->nextScreen = 8;
            }
            return 0;
        } else if (p1 == 0xe3) {
            if (g_loadSaveEditActive != 0) {
                Shell_CommitLoadSaveEdit(savePath);
                Redwin_SendMessage(g_loadSaveListBox, 0x61, 0, 0, 0, 0);
                Path_JoinParts(
                    g_loadSaveWorkBuf,
                    g_saveDirectory,
                    DR_STR(g_strLoadSaveBtnSubDir1, ""),
                    DR_STR(g_strLoadSaveBtnSubDir2, ""),
                    DR_STR(g_strLoadSaveBtnWildcard, "*.sav"),
                    DR_STR(g_strLoadSaveBtnExt, ""));
                Redwin_SendMessage(
                    g_loadSaveListBox, 0x62, (dr_iptr)g_loadSaveWorkBuf, 2,
                    (dr_iptr)&Shell_HasSaveDirectory, 0);
                g_loadSaveHasValidHeader = 0;
                g_loadSaveWorkBuf[0] = '\0';
                g_loadSaveSelectedPath[0] = '\0';
                Redwin_SendMessage(
                    g_loadSaveProgText, 0x70,
                    (dr_iptr)DR_STR(g_strLoadSaveDashBtnProg, "--"), -1, -1, -1);
                Redwin_SendMessage(
                    g_loadSaveXeniteText, 0x70,
                    (dr_iptr)DR_STR(g_strLoadSaveDashBtnXenite, "--"), -1, -1, -1);
                Redwin_SendMessage(
                    g_loadSaveShadowhandText, 0x70,
                    (dr_iptr)DR_STR(g_strLoadSaveDashBtnShadow, "--"), -1, -1, -1);
                Redwin_SendMessage(
                    g_loadSaveLocationText, 0x70,
                    (dr_iptr)DR_STR(g_strLoadSaveDashBtnLoc, "--"), -1, -1, -1);
                Redwin_SendMessage(
                    g_loadSaveNameText, 0x70,
                    (dr_iptr)DR_STR(g_strLoadSaveDashBtnName, "--"), -1, -1, -1);
                return 0;
            }
            if (g_loadSaveSelectedPath[0] != '\0' &&
                g_loadSaveHasValidHeader != 0) {
                Shell_BeginLoadSaveEdit(g_loadSaveWorkBuf);
            } else {
                Shell_BeginLoadSaveEdit(
                    DR_STR(g_strLoadSaveEmptySeed, ""));
            }
            return 0;
        } else if (p1 == 0xe4) {
            if (g_loadSaveSelectedPath[0] != '\0' &&
                g_loadSaveSelectedOwner == g_loadSaveListBox) {
                DeleteFileA(g_loadSaveSelectedPath);
                Redwin_SendMessage(g_loadSaveListBox, 0x61, 0, 0, 0, 0);
                Path_JoinParts(
                    g_loadSaveWorkBuf,
                    g_saveDirectory,
                    DR_STR(g_strLoadSaveDelSubDir1, ""),
                    DR_STR(g_strLoadSaveDelSubDir2, ""),
                    DR_STR(g_strLoadSaveDelWildcard, "*.sav"),
                    DR_STR(g_strLoadSaveDelExt, ""));
                Redwin_SendMessage(
                    g_loadSaveListBox, 0x62, (dr_iptr)g_loadSaveWorkBuf, 2,
                    (dr_iptr)&Shell_HasSaveDirectory, 0);
                g_loadSaveWorkBuf[0] = '\0';
                g_loadSaveSelectedPath[0] = '\0';
                Redwin_SendMessage(
                    g_loadSaveProgText, 0x70,
                    (dr_iptr)DR_STR(g_strLoadSaveDashDelProg, "--"), -1, -1, -1);
                Redwin_SendMessage(
                    g_loadSaveXeniteText, 0x70,
                    (dr_iptr)DR_STR(g_strLoadSaveDashDelXenite, "--"), -1, -1, -1);
                Redwin_SendMessage(
                    g_loadSaveShadowhandText, 0x70,
                    (dr_iptr)DR_STR(g_strLoadSaveDashDelShadow, "--"), -1, -1, -1);
                Redwin_SendMessage(
                    g_loadSaveLocationText, 0x70,
                    (dr_iptr)DR_STR(g_strLoadSaveDashDelLoc, "--"), -1, -1, -1);
                Redwin_SendMessage(
                    g_loadSaveNameText, 0x70,
                    (dr_iptr)DR_STR(g_strLoadSaveDashDelName, "--"), -1, -1, -1);
            }
            return 0;
        }
        break;

    case 107: {
        ShellControlNode *item = (ShellControlNode *)(dr_iptr)p1;
        if (item == 0 || item->parent == 0 || item->parent->parent == 0) {
            break;
        }
        if (item->parent->parent != g_loadSaveListBox ||
            item->classTag != 0x54455854) {
            break;
        }
        g_loadSaveSelectedOwner = g_loadSaveListBox;
        g_loadSaveWorkBuf[0] = '\0';
        g_loadSaveSelectedPath[0] = '\0';
        Redwin_SendMessage(item, 0x71, (dr_iptr)g_loadSaveWorkBuf, 0, 0, 0);
        Path_JoinParts(
            g_loadSaveSelectedPath,
            g_saveDirectory,
            DR_STR(g_strLoadSaveSelSubDir1, ""),
            DR_STR(g_strLoadSaveSelSubDir2, ""),
            g_loadSaveWorkBuf,
            DR_STR(g_strLoadSaveSelExt, ""));
        if (Save_ReadSettings(g_loadSaveSelectedPath, &g_loadSaveSettings) == 0) {
            Redwin_SendMessage(
                g_loadSaveNameText, 0x70, (dr_iptr)g_loadSaveWorkBuf, -1, -1, -1);

            sprintf(
                g_loadSaveWorkBuf,
                DR_STR(g_strSsMissionProgressionFmt,
                       "SS_MISSION_PROGRESSION_%02d"),
                g_loadSaveSettings.progressionId - 200);
            Redwin_SendMessage(
                g_loadSaveProgText, 0x70,
                (dr_iptr)Shell_LookupLoadSaveText(g_loadSaveWorkBuf), -1, -1, -1);

            sprintf(
                g_loadSaveWorkBuf,
                DR_STR(g_strSsMissionXeniteFmt, "SS_MISSION_XENITE_%02d"),
                (unsigned int)g_loadSaveSettings.xeniteMission);
            Redwin_SendMessage(
                g_loadSaveXeniteText, 0x70,
                (dr_iptr)Shell_LookupLoadSaveText(g_loadSaveWorkBuf), -1, -1, -1);

            sprintf(
                g_loadSaveWorkBuf,
                DR_STR(g_strSsMissionShadowhandFmt,
                       "SS_MISSION_SHADOWHAND_%02d"),
                (unsigned int)g_loadSaveSettings.shadowhandMission);
            Redwin_SendMessage(
                g_loadSaveShadowhandText, 0x70,
                (dr_iptr)Shell_LookupLoadSaveText(g_loadSaveWorkBuf), -1, -1, -1);

            if (g_loadSaveSettings.missionFlag != 0) {
                const char *locKey =
                    (g_loadSaveSettings.isExpansion != 0)
                        ? DR_STR(g_strSsMissionLocationExp,
                                 "SS_MISSION_LOCATION_EXP")
                        : DR_STR(g_strSsMissionLocationCube,
                                 "SS_MISSION_LOCATION_CUBE");
                sprintf(
                    g_loadSaveWorkBuf,
                    DR_STR(g_strLoadSavePlainStrFmt, "%s"),
                    locKey);
            } else {
                sprintf(
                    g_loadSaveWorkBuf,
                    DR_STR(g_strSsMissionLocationFmt,
                           "SS_MISSION_LOCATION_%02d"),
                    g_loadSaveSettings.locationId - 200);
            }
            Redwin_SendMessage(
                g_loadSaveLocationText, 0x70,
                (dr_iptr)Shell_LookupLoadSaveText(g_loadSaveWorkBuf), -1, -1, -1);
        } else {
            g_loadSaveWorkBuf[0] = '\0';
            g_loadSaveSelectedPath[0] = '\0';
            Redwin_SendMessage(
                g_loadSaveProgText, 0x70,
                (dr_iptr)DR_STR(g_strLoadSaveDashFailProg, "--"), -1, -1, -1);
            Redwin_SendMessage(
                g_loadSaveXeniteText, 0x70,
                (dr_iptr)DR_STR(g_strLoadSaveDashFailXenite, "--"), -1, -1, -1);
            Redwin_SendMessage(
                g_loadSaveShadowhandText, 0x70,
                (dr_iptr)DR_STR(g_strLoadSaveDashFailShadow, "--"), -1, -1, -1);
            Redwin_SendMessage(
                g_loadSaveLocationText, 0x70,
                (dr_iptr)DR_STR(g_strLoadSaveDashFailLoc, "--"), -1, -1, -1);
            Redwin_SendMessage(
                g_loadSaveNameText, 0x70,
                (dr_iptr)DR_STR(g_strLoadSaveDashFailName, "--"), -1, -1, -1);
        }
        break;
    }

    default:
        break;
    }

    return Shell_BaseWindowProc(window, msg, p1, p2, p3, p4);
}
