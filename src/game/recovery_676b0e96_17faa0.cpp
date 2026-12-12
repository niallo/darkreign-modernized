#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE [0x17faa0, 0x1810ff) (5727 bytes), profile vc42-squad.
// Queue symbol provenance: @Shell_OptionsDialogProc@24.
// Options screen RedWin dialog procedure: manages Load, Save, Delete, Quit to Main Menu,
// Quit to Win95, save-game listbox browsing, inline save-name editing, and quit confirmation.

#include <stdio.h>
#include <string.h>
#include "retail_strings.h"

struct EditBox {
    unsigned char raw[0x38];
};

struct ShellOptionsWindow {
#ifdef DR_PORT_LP64
    unsigned char pad00[0x88];
#else
    unsigned char pad00[0x60];
#endif
    int nextScreen; // +0x60
};

struct ShellOptionsControlNode {
    unsigned char pad00[0x0c];
    unsigned int classTag; // +0x0c ('TEXT' = 0x54455854)
    unsigned int pad10;    // +0x10
    unsigned int flags;    // +0x14
};

struct ShellOptionsSaveSettings {
    unsigned int raw00[4];          // +0x00..+0x0f
    unsigned short missionFlag;     // +0x10 (0x20c230 / 0x310858)
    unsigned short expansionFlag;   // +0x12 (0x20c232 / 0x31085a)
    unsigned int raw14;             // +0x14
    int progressionId;              // +0x18 (0x310860)
    unsigned int raw1c[3];          // +0x1c..+0x27
    int locationId;                 // +0x28 (0x310870)
    unsigned int raw2c[0xee - 11];  // +0x2c..+0x3b7 (total 0x3b8 = 0xee dwords)
};

extern "C" {

// Win32 import (0x3685ac)
__declspec(dllimport) int __stdcall DeleteFileA(const char *lpFileName);

// Existing claimed/bound callees and callback
void __fastcall Path_JoinParts(char *out, const char *baseDir, const char *drive,
    const char *subDir, const char *fileName, const char *ext);                       // 0x3f730
int __fastcall provisional_sub_40dd0(const char *key, char *out, int maxLen, int flags);   // 0x40dd0
void __fastcall provisional_sub_5a900(int x, int y, const char *text, int limit,
    int fontIndex, const unsigned char *palette, void *clip, void *a8);               // 0x5a900
void __fastcall EditBox_Init(EditBox *editBox, int left, int y, int width,
    unsigned char align, char *text, unsigned short maxChars, int cursorPos,
    int minPos, int color, int a11);                                                  // 0x71100
int __fastcall EditBox_HandleKey(EditBox *editBox, int scanCode,
    unsigned char keyChar, int modifiers);                                            // 0x711d0
void __fastcall EditBox_Draw(EditBox *editBox);                                       // 0x712a0
int __fastcall provisional_Save_c_routine_at_0x8f6b0(const char *path, int arg);      // 0x8f6b0
int __fastcall Save_ReadSettings(const char *path, ShellOptionsSaveSettings *out);    // 0x8fc30
void __fastcall Save_SetLastPath(const char *path);                                   // 0x90140
void *__fastcall Graph_GetDrawBitmap(void);                                           // 0x9cba0
void __fastcall Graph_FillBitmapRect(void *bmp, void *a2, void *a3,
    int x, int y, int w, int h, int color);                                           // 0x9d010
int __fastcall Shell_BaseWindowProc(ShellOptionsWindow *window, unsigned int msg,
    dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);                                  // 0x179540
void *__fastcall Redwin_CreateGraphicButton(ShellOptionsWindow *parent,
    int x, int y, int w, int h, int id, const char *label, const char *art,
    int artX, int artY);                                                              // 0x179cb0
void __fastcall Shell_CreateNavigationButtons(ShellOptionsWindow *parent,
    const char *top, const char *bottom, const char *left, const char *right);        // 0x17a1c0
int __fastcall Shell_HasSaveDirectory(const char *path);                              // 0x17b7b0
int __fastcall Redwin_SendMessage(void *control, unsigned long msg,
    dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);                                  // 0x188f80
void *__fastcall RedWin_CreateControl(unsigned int classTag, ShellOptionsWindow *parent,
    int flags, int x, int y, int w, int h, const char *text, dr_iptr font,
    dr_iptr a10, dr_iptr a11);                                                        // 0x18ae70

// Existing bound globals (reused without duplicate-RVA aliases)
extern int data_20bfd4; // 0x20bfd4: unsaved/in-game confirmation gate flag
extern int data_20c1c0, data_20c1c4, data_20c1c8; // 0x20c1c0..0x20c1c8: prompt text/editbox origin & width
extern int data_20c1cc, data_20c1d0, data_20c1d4, data_20c1d8; // 0x20c1cc..0x20c1d8: prompt clear rect
extern int data_20c1dc, data_20c1e0, data_20c1e4; // 0x20c1dc..0x20c1e4: progression/location label layout
extern char *g_shellTextCursor;                   // 0x20c210
extern ShellOptionsSaveSettings headerSettings;   // 0x20c220 (+0x10 = 0x20c230)
extern char g_shellTextBufferA[];                 // 0x312a18
extern char g_shellTextBufferB[];                 // 0x312dc0
extern int g_singleByteText;                      // 0x32bfe0
extern char g_saveDirectory[];                    // 0x34e300
extern char g_scenarioBaseName[];                 // 0x34e718
extern unsigned char g_paletteRemaps[];           // 0x36a000

// Existing bound .data strings (0x20deec..0x20df48)
extern const char g_shellSaveEmptyName[];         // 0x20deec ""
extern const char g_shellSaveDialogExtension[];   // 0x20def0 ".sav"
extern const char g_shellSaveEmptySubdirectory[]; // 0x20def8 ""
extern const char g_shellSaveEmptyDrive[];        // 0x20defc ""
extern const char g_shellQuitKeyLabel[];          // 0x20df00 "SS_REALLY_QUIT_KEY"
extern const char g_shellStringFormat[];          // 0x20df14 "%s"
extern const char g_shellQuitMessageLabel[];      // 0x20df18 "SS_REALLY_QUIT"
extern const char g_savePromptKey[];              // 0x20df28 "SS_SAVE_PROMPT"
extern const char g_saveNameFormat[];             // 0x20df38 "%s %s"
extern const char g_saveExtension[];              // 0x20df40 ".sav"
extern const char g_savePromptRepeatKey[];        // 0x20df48 "SS_SAVE_PROMPT"

// Bound .bss globals owned by the Options dialog TU (0x30ff90..0x312f70)
extern int g_shellOptionsQuitTargetScreen;                      // 0x30ff90
EditBox g_loadSaveEditBox = {};
EditBox g_shellOptionsEditBox = {};                           // 0x30ffd8
extern int g_shellOptionsEditMinPos;                            // 0x310010
extern void *g_shellOptionsSaveListControl;                     // 0x31003c
extern void *g_shellOptionsStatusTextControl;                   // 0x3100b0
extern char g_shellOptionsSavePattern[256];                     // 0x3100b8
ShellOptionsControlNode *g_shellOptionsSelectedItem = {};     // 0x310210
ShellOptionsSaveSettings g_shellOptionsSavedHeaderSettings = {}; // 0x310218
extern int g_shellOptionsEditingName;                           // 0x3106e0
extern void *g_shellOptionsProgressionTextControl;              // 0x31081c
ShellOptionsSaveSettings g_shellOptionsPreviewSettings = {};  // 0x310848
extern char g_shellOptionsSelectedSavePath[256];                // 0x310d68
extern char g_shellOptionsLookupKeyBuf[256];                    // 0x310e70
extern int g_shellOptionsQuitConfirmActive;                     // 0x310fd0
ShellOptionsControlNode *g_shellOptionsPendingItem = {};      // 0x311058
extern int g_shellOptionsHasValidSelection;                     // 0x3129f0
extern void *g_shellOptionsLocationTextControl;                 // 0x312b34
extern char g_shellOptionsEditBuffer[256];                      // 0x312c80
extern int g_shellOptionsLastKeyTick;                           // 0x312f70

// Bound .data string literals (0x20df58..0x20e17c)
extern const char g_strOptionsQuitKeyConfirm[];          // 0x20df58 "SS_REALLY_QUIT_KEY"
extern const char g_strOptionsQuitKeyFmt[];              // 0x20df6c "%s"
extern const char g_strOptionsTitle[];                   // 0x20df70 "SS_OPTIONS"
extern const char g_strOptionsStatusInitEmpty[];         // 0x20df7c ""
extern const char g_strOptionsLoadArt[];                 // 0x20df80 "o_btn1"
extern const char g_strOptionsLoadLabel[];               // 0x20df88 "SS_LOAD"
extern const char g_strOptionsSaveArt[];                 // 0x20df90 "o_btn2"
extern const char g_strOptionsSaveLabel[];               // 0x20df98 "SS_SAVE"
extern const char g_strOptionsDeleteArt[];               // 0x20dfa0 "o_btn3"
extern const char g_strOptionsDeleteLabel[];             // 0x20dfa8 "SS_DELETE"
extern const char g_strOptionsQuitMainArt[];             // 0x20dfb4 "o_quittm"
extern const char g_strOptionsQuitMainLabel[];           // 0x20dfc0 "SS_QUIT_TO_MAIN_MENU"
extern const char g_strOptionsQuitWinArt[];              // 0x20dfd8 "o_quitt95"
extern const char g_strOptionsQuitWinLabel[];            // 0x20dfe4 "SS_QUIT_TO_WIN95"
extern const char g_strOptionsAvailGamesSingle[];        // 0x20dff8 "SS_AVAILABLE_GAMES"
extern const char g_strOptionsAvailGamesMulti[];         // 0x20e00c "SS_AVAILABLE_GAMES"
extern const char g_strOptionsSaveLocSingle[];           // 0x20e020 "SS_SAVE_LOCATION"
extern const char g_strOptionsSaveLocMulti[];            // 0x20e034 "SS_SAVE_LOCATION"
extern const char g_strOptionsInitLocationDash[];        // 0x20e048 "--"
extern const char g_strOptionsMissionProgSingle[];       // 0x20e04c "SS_MISSION_PROGRESSION"
extern const char g_strOptionsMissionProgMulti[];        // 0x20e064 "SS_MISSION_PROGRESSION"
extern const char g_strOptionsInitProgDash[];            // 0x20e07c "--"
extern const char g_strOptionsInitListExtEmpty[];        // 0x20e080 ""
extern const char g_strOptionsInitListWildcard[];        // 0x20e084 "*.sav"
extern const char g_strOptionsInitListSubdirEmpty[];     // 0x20e08c ""
extern const char g_strOptionsInitListDriveEmpty[];      // 0x20e090 ""
extern const char g_strOptionsBackLabel[];               // 0x20e094 "SS_BACK"
extern const char g_strOptionsKeyListExtEmpty[];         // 0x20e09c ""
extern const char g_strOptionsKeyListWildcard[];         // 0x20e0a0 "*.sav"
extern const char g_strOptionsKeyListSubdirEmpty[];      // 0x20e0a8 ""
extern const char g_strOptionsKeyListDriveEmpty[];       // 0x20e0ac ""
extern const char g_strOptionsKeyResetProgDash[];        // 0x20e0b0 "--"
extern const char g_strOptionsKeyResetLocDash[];         // 0x20e0b4 "--"
extern const char g_strOptionsDeselectProgDash[];        // 0x20e0b8 "--"
extern const char g_strOptionsDeselectLocDash[];         // 0x20e0bc "--"
extern const char g_strOptionsSaveListExtEmpty[];        // 0x20e0c0 ""
extern const char g_strOptionsSaveListWildcard[];        // 0x20e0c4 "*.sav"
extern const char g_strOptionsSaveListSubdirEmpty[];     // 0x20e0cc ""
extern const char g_strOptionsSaveListDriveEmpty[];      // 0x20e0d0 ""
extern const char g_strOptionsSaveResetProgDash[];       // 0x20e0d4 "--"
extern const char g_strOptionsSaveResetLocDash[];        // 0x20e0d8 "--"
extern const char g_strOptionsNewSaveEmpty[];            // 0x20e0dc ""
extern const char g_strOptionsDelListExtEmpty[];         // 0x20e0e0 ""
extern const char g_strOptionsDelListWildcard[];         // 0x20e0e4 "*.sav"
extern const char g_strOptionsDelListSubdirEmpty[];      // 0x20e0ec ""
extern const char g_strOptionsDelListDriveEmpty[];       // 0x20e0f0 ""
extern const char g_strOptionsDelResetProgDash[];        // 0x20e0f4 "--"
extern const char g_strOptionsDelResetLocDash[];         // 0x20e0f8 "--"
extern const char g_strOptionsSelExtEmpty[];             // 0x20e0fc ""
extern const char g_strOptionsSelSubdirEmpty[];          // 0x20e100 ""
extern const char g_strOptionsSelDriveEmpty[];           // 0x20e104 ""
extern const char g_strOptionsProgKeyFmt[];              // 0x20e108 "SS_MISSION_PROGRESSION_%02d"
extern const char g_strOptionsMissionExpansion[];        // 0x20e124 "SS_MISSION_EXPANSION"
extern const char g_strOptionsMissionLocationCube[];     // 0x20e13c "SS_MISSION_LOCATION_CUBE"
extern const char g_strOptionsLocKeyStrFmt[];            // 0x20e158 "%s"
extern const char g_strOptionsLocKeyNumFmt[];            // 0x20e15c "SS_MISSION_LOCATION_%02d"
extern const char g_strOptionsReadErrProgDash[];         // 0x20e178 "--"
extern const char g_strOptionsReadErrLocDash[];          // 0x20e17c "--"

} // extern "C"

static inline char *Options_Localize(const char *key) {
    g_shellTextCursor = (g_shellTextCursor == g_shellTextBufferA)
        ? g_shellTextBufferB
        : g_shellTextBufferA;
    g_shellTextCursor[0] = '\0';
    provisional_sub_40dd0(key, g_shellTextCursor, 255, 1);
    return g_shellTextCursor;
}

static inline void Options_DrawQuitConfirmPrompt(void) {
    char keyBuf[100];
    char promptBuf[400];

    Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0,
        data_20c1cc, data_20c1d0, data_20c1d4, data_20c1d8, 0);
    sprintf(keyBuf, DR_STR(g_shellStringFormat, "%s"),
        Options_Localize(DR_STR(g_shellQuitKeyLabel, "SS_REALLY_QUIT_KEY")));
    keyBuf[1] = '\0';
    sprintf(promptBuf,
        Options_Localize(DR_STR(g_shellQuitMessageLabel, "SS_REALLY_QUIT")),
        keyBuf);
    provisional_sub_5a900(data_20c1c0, data_20c1c4, promptBuf, 0, 0, g_paletteRemaps, 0, 0);
}

static inline void Options_PrepareSaveNameEdit(const char *initialName) {
    g_shellOptionsEditingName = 1;
    sprintf(g_shellOptionsEditBuffer, DR_STR(g_saveNameFormat, "%s %s"),
        Options_Localize(DR_STR(g_savePromptKey, "SS_SAVE_PROMPT")), initialName);
    strlen(g_shellOptionsEditBuffer);
    if (!memcmp(g_shellOptionsEditBuffer + strlen(g_shellOptionsEditBuffer) - 4,
            DR_STR(g_saveExtension, ".sav"), 5)) {
        g_shellOptionsEditBuffer[strlen(g_shellOptionsEditBuffer) - 4] = '\0';
    }
    g_shellOptionsEditMinPos =
        strlen(Options_Localize(DR_STR(g_savePromptRepeatKey, "SS_SAVE_PROMPT"))) + 1;
    EditBox_Init(&g_shellOptionsEditBox, data_20c1c0, data_20c1c4, data_20c1c8,
        1, g_shellOptionsEditBuffer, 0xffff,
        strlen(g_shellOptionsEditBuffer), g_shellOptionsEditMinPos, 239, 0);
    Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0,
        data_20c1cc, data_20c1d0, data_20c1d4, data_20c1d8, 0);
    EditBox_Draw(&g_shellOptionsEditBox);
}

static inline void Options_CommitSaveEdit(void) {
    char savePath[260];
    char *enteredName = g_shellOptionsEditBuffer + g_shellOptionsEditMinPos;

    if (enteredName[0] == DR_STR(g_shellSaveEmptyName, "")[0]) {
        g_shellOptionsEditingName = 0;
    } else {
        Path_JoinParts(savePath, g_saveDirectory,
            DR_STR(g_shellSaveEmptyDrive, ""),
            DR_STR(g_shellSaveEmptySubdirectory, ""),
            enteredName,
            DR_STR(g_shellSaveDialogExtension, ".sav"));
        g_scenarioBaseName[0] = '\0';
        headerSettings.missionFlag = 1;
        provisional_Save_c_routine_at_0x8f6b0(savePath, 1);
        headerSettings.missionFlag = 0;
        g_shellOptionsEditingName = 0;
        data_20bfd4 = 0;
    }
}

extern "C" int __fastcall Shell_OptionsDialogProc(ShellOptionsWindow *window,
    unsigned int msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4) {
    if (g_shellOptionsQuitConfirmActive) {
        switch ((unsigned short)msg) {
        case 0x10: {
            int ret = Shell_BaseWindowProc(window, msg, p1, p2, p3, p4);
            Options_DrawQuitConfirmPrompt();
            return ret;
        }
        case 0x28:
        case 0x2a:
            g_shellOptionsQuitConfirmActive = 0;
            return 0;
        case 0x2c: {
            char quitKeyBuf[100];
            sprintf(quitKeyBuf, DR_STR(g_strOptionsQuitKeyFmt, "%s"),
                Options_Localize(DR_STR(g_strOptionsQuitKeyConfirm, "SS_REALLY_QUIT_KEY")));
            if ((char)p1 == quitKeyBuf[0]) {
                window->nextScreen = g_shellOptionsQuitTargetScreen;
            }
            g_shellOptionsQuitConfirmActive = 0;
            return 0;
        }
        default:
            return 0;
        }
    }

    switch ((unsigned short)msg) {
    case 0x01:
        g_shellOptionsSavedHeaderSettings = headerSettings;
        g_shellOptionsLastKeyTick = -1;

        RedWin_CreateControl(0x54455854, window, 0x20, 0x140, 0x14, 0, 0x1e,
            Options_Localize(DR_STR(g_strOptionsTitle, "SS_OPTIONS")), 5, 0, 0);
        g_shellOptionsStatusTextControl = RedWin_CreateControl(0x54455854, window,
            0x20, 0x140, 0x44, 0, 0x1e,
            DR_STR(g_strOptionsStatusInitEmpty, ""), 6, 0, 0);

        Redwin_CreateGraphicButton(window, 0x43, 0x156, 0x96, 0x20, 0xe5,
            Options_Localize(DR_STR(g_strOptionsLoadLabel, "SS_LOAD")),
            DR_STR(g_strOptionsLoadArt, "o_btn1"), 0x43, 0x156);
        Redwin_CreateGraphicButton(window, 0xda, 0x156, 0x96, 0x20, 0xe6,
            Options_Localize(DR_STR(g_strOptionsSaveLabel, "SS_SAVE")),
            DR_STR(g_strOptionsSaveArt, "o_btn2"), 0xda, 0x156);
        Redwin_CreateGraphicButton(window, 0x171, 0x156, 0x96, 0x20, 0xe7,
            Options_Localize(DR_STR(g_strOptionsDeleteLabel, "SS_DELETE")),
            DR_STR(g_strOptionsDeleteArt, "o_btn3"), 0x171, 0x156);
        Redwin_CreateGraphicButton(window, 0x3c, 0x17e, 0xee, 0x42, 0xe8,
            Options_Localize(DR_STR(g_strOptionsQuitMainLabel, "SS_QUIT_TO_MAIN_MENU")),
            DR_STR(g_strOptionsQuitMainArt, "o_quittm"), 0x30, 0x17e);
        Redwin_CreateGraphicButton(window, 0x12a, 0x199, 0xee, 0x42, 0xe9,
            Options_Localize(DR_STR(g_strOptionsQuitWinLabel, "SS_QUIT_TO_WIN95")),
            DR_STR(g_strOptionsQuitWinArt, "o_quitt95"), 0x11e, 0x199);

        if (g_singleByteText) {
            RedWin_CreateControl(0x54455854, window, 0, 0x4e, 0x74, 0, 0x1e,
                Options_Localize(DR_STR(g_strOptionsAvailGamesSingle, "SS_AVAILABLE_GAMES")),
                6, 0, 0);
        } else {
            RedWin_CreateControl(0x54455854, window, 0, 0x4e, 0x78, 0, 0x1e,
                Options_Localize(DR_STR(g_strOptionsAvailGamesMulti, "SS_AVAILABLE_GAMES")),
                6, 0, 0);
        }

        if (g_singleByteText) {
            RedWin_CreateControl(0x54455854, window, 0x20, data_20c1e4, 0x74, 0, 0x1e,
                Options_Localize(DR_STR(g_strOptionsSaveLocSingle, "SS_SAVE_LOCATION")),
                6, 0, 0);
        } else {
            RedWin_CreateControl(0x54455854, window, 0x20, data_20c1e4, 0x78, 0, 0x1e,
                Options_Localize(DR_STR(g_strOptionsSaveLocMulti, "SS_SAVE_LOCATION")),
                6, 0, 0);
        }

        g_shellOptionsLocationTextControl = RedWin_CreateControl(0x54455854, window,
            0x20, data_20c1e4, 0x92, 0, 0x1e,
            DR_STR(g_strOptionsInitLocationDash, "--"), 6, 0, 0);

        if (g_singleByteText) {
            RedWin_CreateControl(0x54455854, window, 0x20, data_20c1e4, data_20c1dc, 0, 0x1e,
                Options_Localize(DR_STR(g_strOptionsMissionProgSingle, "SS_MISSION_PROGRESSION")),
                6, 0, 0);
        } else {
            RedWin_CreateControl(0x54455854, window, 0x20, data_20c1e4, data_20c1dc + 4, 0, 0x1e,
                Options_Localize(DR_STR(g_strOptionsMissionProgMulti, "SS_MISSION_PROGRESSION")),
                6, 0, 0);
        }

        g_shellOptionsProgressionTextControl = RedWin_CreateControl(0x54455854, window,
            0x20, data_20c1e4, data_20c1e0, 0, 0x1e,
            DR_STR(g_strOptionsInitProgDash, "--"), 6, 0, 0);

        g_shellOptionsSavePattern[0] = '\0';
        g_shellOptionsSelectedSavePath[0] = '\0';
        g_shellOptionsQuitConfirmActive = 0;
        g_shellOptionsQuitTargetScreen = 0;

        g_shellOptionsSaveListControl = RedWin_CreateControl(0x4c424f58, window,
            0, 0x4b, 0x8e, 0x126, 0xc8, 0, 0, 0, 0);
        Path_JoinParts(g_shellOptionsSavePattern, g_saveDirectory,
            DR_STR(g_strOptionsInitListDriveEmpty, ""),
            DR_STR(g_strOptionsInitListSubdirEmpty, ""),
            DR_STR(g_strOptionsInitListWildcard, "*.sav"),
            DR_STR(g_strOptionsInitListExtEmpty, ""));
        Redwin_SendMessage(g_shellOptionsSaveListControl, 0x62,
            (dr_iptr)g_shellOptionsSavePattern, 2, (dr_iptr)Shell_HasSaveDirectory, 0);

        Shell_CreateNavigationButtons(window, 0, 0, 0,
            DR_STR(g_strOptionsBackLabel, "SS_BACK"));
        g_shellOptionsEditingName = 0;
        g_shellOptionsHasValidSelection = 0;
        return 0;

    case 0x10: {
        int ret = Shell_BaseWindowProc(window, msg, p1, p2, p3, p4);
        if (g_shellOptionsEditingName) {
            Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0,
                data_20c1cc, data_20c1d0, data_20c1d4, data_20c1d8, 0);
            EditBox_Draw(&g_shellOptionsEditBox);
        }
        return ret;
    }

    case 0x2b:
        g_shellOptionsEditingName = 0;
        // fall through
    case 0x29:
        if (g_shellOptionsSelectedItem != 0 && g_shellOptionsEditingName == 0) {
            g_shellOptionsSelectedItem->flags &= ~0xc;
            g_shellOptionsSavePattern[0] = '\0';
            g_shellOptionsSelectedSavePath[0] = '\0';
            g_shellOptionsHasValidSelection = 0;
            Redwin_SendMessage(g_shellOptionsProgressionTextControl, 0x70,
                (dr_iptr)DR_STR(g_strOptionsDeselectProgDash, "--"), -1, -1, -1);
            Redwin_SendMessage(g_shellOptionsLocationTextControl, 0x70,
                (dr_iptr)DR_STR(g_strOptionsDeselectLocDash, "--"), -1, -1, -1);
        }
        if (p1 < data_20c1cc || data_20c1cc + data_20c1d4 < p1 ||
            p2 < data_20c1d0 || data_20c1d0 + data_20c1d8 < p2) {
            g_shellOptionsEditingName = 0;
        }
        break;

    case 0x2c:
        if (g_shellOptionsEditingName) {
            if ((char)p1 == 0x0d) {
                Options_CommitSaveEdit();
                Redwin_SendMessage(g_shellOptionsSaveListControl, 0x61, 0, 0, 0, 0);
                Path_JoinParts(g_shellOptionsSavePattern, g_saveDirectory,
                    DR_STR(g_strOptionsKeyListDriveEmpty, ""),
                    DR_STR(g_strOptionsKeyListSubdirEmpty, ""),
                    DR_STR(g_strOptionsKeyListWildcard, "*.sav"),
                    DR_STR(g_strOptionsKeyListExtEmpty, ""));
                Redwin_SendMessage(g_shellOptionsSaveListControl, 0x62,
                    (dr_iptr)g_shellOptionsSavePattern, 2, (dr_iptr)Shell_HasSaveDirectory, 0);
                g_shellOptionsHasValidSelection = 0;
                g_shellOptionsSavePattern[0] = '\0';
                g_shellOptionsSelectedSavePath[0] = '\0';
                Redwin_SendMessage(g_shellOptionsProgressionTextControl, 0x70,
                    (dr_iptr)DR_STR(g_strOptionsKeyResetProgDash, "--"), -1, -1, -1);
                Redwin_SendMessage(g_shellOptionsLocationTextControl, 0x70,
                    (dr_iptr)DR_STR(g_strOptionsKeyResetLocDash, "--"), -1, -1, -1);
            } else if (p4 != g_shellOptionsLastKeyTick) {
                g_shellOptionsLastKeyTick = p4;
                EditBox_HandleKey(&g_shellOptionsEditBox, (unsigned char)p2,
                    (unsigned char)p1, p3);
            }
        }
        break;

    case 0x30:
        if (g_shellOptionsEditingName && p1 != 0xe6) {
            return 0;
        }
        switch (p1) {
        case 0x67:
            window->nextScreen = 9;
            headerSettings = g_shellOptionsSavedHeaderSettings;
            return 0;

        case 0xe5:
            g_shellOptionsEditingName = 0;
            if (g_shellOptionsSelectedSavePath[0] != '\0') {
                Save_ReadSettings(g_shellOptionsSelectedSavePath, &g_shellOptionsPreviewSettings);
                Save_SetLastPath(g_shellOptionsSelectedSavePath);
                data_20bfd4 = 0;
                if (g_shellOptionsPreviewSettings.missionFlag != 0) {
                    headerSettings = g_shellOptionsPreviewSettings;
                    window->nextScreen =
                        (g_shellOptionsPreviewSettings.expansionFlag != 0) ? 0x11 : 0x19;
                    headerSettings.missionFlag = 0;
                    return 0;
                }
                g_scenarioBaseName[0] = '\0';
                window->nextScreen = 8;
            }
            return 0;

        case 0xe6:
            if (g_shellOptionsEditingName) {
                Options_CommitSaveEdit();
                Redwin_SendMessage(g_shellOptionsSaveListControl, 0x61, 0, 0, 0, 0);
                Path_JoinParts(g_shellOptionsSavePattern, g_saveDirectory,
                    DR_STR(g_strOptionsSaveListDriveEmpty, ""),
                    DR_STR(g_strOptionsSaveListSubdirEmpty, ""),
                    DR_STR(g_strOptionsSaveListWildcard, "*.sav"),
                    DR_STR(g_strOptionsSaveListExtEmpty, ""));
                Redwin_SendMessage(g_shellOptionsSaveListControl, 0x62,
                    (dr_iptr)g_shellOptionsSavePattern, 2, (dr_iptr)Shell_HasSaveDirectory, 0);
                g_shellOptionsHasValidSelection = 0;
                g_shellOptionsSavePattern[0] = '\0';
                g_shellOptionsSelectedSavePath[0] = '\0';
                Redwin_SendMessage(g_shellOptionsProgressionTextControl, 0x70,
                    (dr_iptr)DR_STR(g_strOptionsSaveResetProgDash, "--"), -1, -1, -1);
                Redwin_SendMessage(g_shellOptionsLocationTextControl, 0x70,
                    (dr_iptr)DR_STR(g_strOptionsSaveResetLocDash, "--"), -1, -1, -1);
                return 0;
            }
            if (g_shellOptionsSelectedSavePath[0] != '\0' && g_shellOptionsHasValidSelection) {
                Options_PrepareSaveNameEdit(g_shellOptionsSavePattern);
                return 0;
            }
            Options_PrepareSaveNameEdit(DR_STR(g_strOptionsNewSaveEmpty, ""));
            return 0;

        case 0xe7:
            g_shellOptionsEditingName = 0;
            if (g_shellOptionsSelectedSavePath[0] != '\0') {
                DeleteFileA(g_shellOptionsSelectedSavePath);
                Redwin_SendMessage(g_shellOptionsSaveListControl, 0x61, 0, 0, 0, 0);
                Path_JoinParts(g_shellOptionsSavePattern, g_saveDirectory,
                    DR_STR(g_strOptionsDelListDriveEmpty, ""),
                    DR_STR(g_strOptionsDelListSubdirEmpty, ""),
                    DR_STR(g_strOptionsDelListWildcard, "*.sav"),
                    DR_STR(g_strOptionsDelListExtEmpty, ""));
                Redwin_SendMessage(g_shellOptionsSaveListControl, 0x62,
                    (dr_iptr)g_shellOptionsSavePattern, 2, (dr_iptr)Shell_HasSaveDirectory, 0);
                g_shellOptionsSavePattern[0] = '\0';
                g_shellOptionsSelectedSavePath[0] = '\0';
                Redwin_SendMessage(g_shellOptionsProgressionTextControl, 0x70,
                    (dr_iptr)DR_STR(g_strOptionsDelResetProgDash, "--"), -1, -1, -1);
                Redwin_SendMessage(g_shellOptionsLocationTextControl, 0x70,
                    (dr_iptr)DR_STR(g_strOptionsDelResetLocDash, "--"), -1, -1, -1);
            }
            return 0;

        case 0xe8:
            if (data_20bfd4 == 1) {
                g_shellOptionsEditingName = 0;
                g_shellOptionsQuitTargetScreen = 0x22;
                g_shellOptionsQuitConfirmActive = 1;
                Options_DrawQuitConfirmPrompt();
                window->nextScreen = 0;
                return 0;
            }
            window->nextScreen = 0x22;
            return 0;

        case 0xe9:
            if (data_20bfd4 == 1) {
                g_shellOptionsEditingName = 0;
                g_shellOptionsQuitTargetScreen = 0x23;
                g_shellOptionsQuitConfirmActive = 1;
                Options_DrawQuitConfirmPrompt();
                window->nextScreen = 0;
                return 0;
            }
            window->nextScreen = 0x23;
            return 0;

        default:
            break;
        }
        break;

    case 0x6b:
        g_shellOptionsPendingItem = (ShellOptionsControlNode *)(dr_iptr)p1;
        if (g_shellOptionsPendingItem == 0) {
            return 0;
        }
        if (g_shellOptionsEditingName) {
            g_shellOptionsPendingItem->flags &= ~0xc;
            return 0;
        }
        if (g_shellOptionsPendingItem != 0 &&
            g_shellOptionsPendingItem->classTag == 0x54455854) {
            g_shellOptionsSelectedItem = g_shellOptionsPendingItem;
            g_shellOptionsSavePattern[0] = '\0';
            g_shellOptionsSelectedSavePath[0] = '\0';
            Redwin_SendMessage(g_shellOptionsPendingItem, 0x71,
                (dr_iptr)g_shellOptionsSavePattern, 0, 0, 0);
            Path_JoinParts(g_shellOptionsSelectedSavePath, g_saveDirectory,
                DR_STR(g_strOptionsSelDriveEmpty, ""),
                DR_STR(g_strOptionsSelSubdirEmpty, ""),
                g_shellOptionsSavePattern,
                DR_STR(g_strOptionsSelExtEmpty, ""));
            g_shellOptionsHasValidSelection = 1;
            g_shellOptionsEditingName = 0;
            if (Save_ReadSettings(g_shellOptionsSelectedSavePath,
                    &g_shellOptionsPreviewSettings) == 0) {
                sprintf(g_shellOptionsLookupKeyBuf,
                    DR_STR(g_strOptionsProgKeyFmt, "SS_MISSION_PROGRESSION_%02d"),
                    g_shellOptionsPreviewSettings.progressionId - 200);
                Redwin_SendMessage(g_shellOptionsProgressionTextControl, 0x70,
                    (dr_iptr)Options_Localize(g_shellOptionsLookupKeyBuf), -1, -1, -1);

                if (g_shellOptionsPreviewSettings.missionFlag != 0) {
                    const char *locKey = (g_shellOptionsPreviewSettings.expansionFlag != 0)
                        ? DR_STR(g_strOptionsMissionExpansion, "SS_MISSION_EXPANSION")
                        : DR_STR(g_strOptionsMissionLocationCube, "SS_MISSION_LOCATION_CUBE");
                    sprintf(g_shellOptionsLookupKeyBuf,
                        DR_STR(g_strOptionsLocKeyStrFmt, "%s"), locKey);
                } else {
                    sprintf(g_shellOptionsLookupKeyBuf,
                        DR_STR(g_strOptionsLocKeyNumFmt, "SS_MISSION_LOCATION_%02d"),
                        g_shellOptionsPreviewSettings.locationId - 200);
                }
                Redwin_SendMessage(g_shellOptionsLocationTextControl, 0x70,
                    (dr_iptr)Options_Localize(g_shellOptionsLookupKeyBuf), -1, -1, -1);
            } else {
                g_shellOptionsSavePattern[0] = '\0';
                g_shellOptionsSelectedSavePath[0] = '\0';
                Redwin_SendMessage(g_shellOptionsProgressionTextControl, 0x70,
                    (dr_iptr)DR_STR(g_strOptionsReadErrProgDash, "--"), -1, -1, -1);
                Redwin_SendMessage(g_shellOptionsLocationTextControl, 0x70,
                    (dr_iptr)DR_STR(g_strOptionsReadErrLocDash, "--"), -1, -1, -1);
            }
        }
        break;

    default:
        break;
    }

    return Shell_BaseWindowProc(window, msg, p1, p2, p3, p4);
}
