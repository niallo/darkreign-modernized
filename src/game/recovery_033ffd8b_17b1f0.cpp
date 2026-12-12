#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x17b1f0, 0x17b743) (1363 bytes;
// jump table at [0x17b744, 0x17b762), total 1394 bytes).
// Semantic name: Shell_SinglePlayerDialogProc (@Shell_SinglePlayerDialogProc@24).
// Source unit: Shell\shell.c (neighboring Shell_DrawCdEnforceMessage @ 0x17a630
// and Shell_MainDialogProc @ 0x17a840).

#include "retail_strings.h"
#include "shell.h"

extern "C" {
// RVA 0xd100 (@Media_CheckCdUnchanged@0)
int __fastcall provisional_sub_d100(void);

// RVA 0x40dd0 (@TextTable_Lookup@16)
int __fastcall provisional_sub_40dd0(const char *key, char *outBuffer, int maxLength, int flags);

// RVA 0x18ae70 (@RedWin_CreateControl@44)
void *__fastcall RedWin_CreateControl(
    unsigned int classTag, void *parent, int style,
    int x, int y, int w, int h,
    dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);

// Single-player menu button coordinates (.data, RVAs 0x20c03c..0x20c060).
extern int data_20c03c; // RVA 0x20c03c (initial 240, Expansion Pack X)
extern int data_20c040; // RVA 0x20c040 (initial 136, Expansion Pack Y)
extern int data_20c044; // RVA 0x20c044 (initial 240, Start New Game X)
extern int data_20c048; // RVA 0x20c048 (initial 188, Start New Game Y)
extern int data_20c04c; // RVA 0x20c04c (initial 240, Load Saved Game X)
extern int data_20c050; // RVA 0x20c050 (initial 238, Load Saved Game Y)
extern int data_20c054; // RVA 0x20c054 (initial 240, Play Custom Mission X)
extern int data_20c058; // RVA 0x20c058 (initial 288, Play Custom Mission Y)
extern int data_20c05c; // RVA 0x20c05c (initial 240, Previous Menu X)
extern int data_20c060; // RVA 0x20c060 (initial 412, Previous Menu Y)

// Shared Shell ping-pong localization text buffers.
extern char *g_shellTextCursor;    // RVA 0x20c210
extern char g_shellTextBufferA[];  // RVA 0x312a18
extern char g_shellTextBufferB[];  // RVA 0x312dc0

// Localization keys (.data, RVAs 0x20d714..0x20d784).
extern const char g_strSsSinglePlayerOptions[]; // RVA 0x20d714 ("SS_SINGLE_PLAYER_OPTIONS")
extern const char g_strSsExpansionPack[];       // RVA 0x20d730 ("SS_EXPANSION_PACK")
extern const char g_strSsStartNewGame[];        // RVA 0x20d744 ("SS_START_NEW_GAME")
extern const char g_strSsLoadSavedGame[];       // RVA 0x20d758 ("SS_LOAD_SAVED_GAME")
extern const char g_strSsPlayCustomMission[];   // RVA 0x20d76c ("SS_PLAY_CUSTOM_MISSION")
extern const char g_strSinglePlayerSsPreviousMenu[]; // RVA 0x20d784 ("SS_PREVIOUS_MENU")

// Single-player dialog CD-enforcement state (.bss, RVA 0x310818).
extern int g_shellSinglePlayerCdEnforceState;

// CD presence flags (.bss, RVAs 0x34d6f8..0x34d700).
extern int g_hasExpansionCd; // RVA 0x34d6f8
extern int g_hasOriginalCd;  // RVA 0x34d6fc
extern int g_hasAnyCd;       // RVA 0x34d700
}

static __inline char *Shell_LookupSinglePlayerText(const char *labelKey) {
    g_shellTextCursor = (g_shellTextCursor == g_shellTextBufferA)
        ? g_shellTextBufferB
        : g_shellTextBufferA;
    g_shellTextCursor[0] = '\0';
    provisional_sub_40dd0(labelKey, g_shellTextCursor, 255, 1);
    return g_shellTextCursor;
}

static __inline void Shell_CreateSinglePlayerButton(
    void *parentWindow, int x, int y, int buttonId, const char *label) {
    void *button = RedWin_CreateControl(
        0x4254544e, parentWindow, 0, x, y, 0xa0, 0x1e, buttonId, 0, 0, 0);
    if (button) {
        RedWin_CreateControl(
            0x54455854, button, 0xa3, 0, 0, 0xa0, 0x1e, (dr_iptr)label, 0xa, 0xb, 0xc);
    }
}

extern "C" int __fastcall Shell_SinglePlayerDialogProc(
    ShellDialogWindow *window,
    unsigned long msg,
    dr_iptr p1,
    dr_iptr p2,
    dr_iptr p3,
    dr_iptr p4) {
    switch (msg & 0xffffu) {
    case 1:
        g_shellSinglePlayerCdEnforceState = 0;
        RedWin_CreateControl(
            0x54455854,
            window,
            0x20,
            0x140,
            0,
            0,
            0x1e,
            (dr_iptr)Shell_LookupSinglePlayerText(
                DR_STR(g_strSsSinglePlayerOptions, "SS_SINGLE_PLAYER_OPTIONS")),
            0xd,
            0,
            0);
        {
            const char *label = Shell_LookupSinglePlayerText(
                DR_STR(g_strSsExpansionPack, "SS_EXPANSION_PACK"));
            // GOG's main MlstrnEx.cfg blanks SS_EXPANSION_PACK ("") to hide it
            // under its separate base-game launcher; fall back to the retail label.
            if (label[0] == '\0') {
                label = "DARK REIGN EXPANSION";
            }
            Shell_CreateSinglePlayerButton(window, data_20c03c, data_20c040, 0x12, label);
        }
        {
            const char *label = Shell_LookupSinglePlayerText(
                DR_STR(g_strSsStartNewGame, "SS_START_NEW_GAME"));
            // GOG's addon MlstrnEx.cfg blanks SS_START_NEW_GAME ("") to hide it
            // under its separate expansion launcher; fall back to the retail label.
            if (label[0] == '\0') {
                label = "DARK REIGN";
            }
            Shell_CreateSinglePlayerButton(window, data_20c044, data_20c048, 0x18, label);
        }
        {
            char *label = Shell_LookupSinglePlayerText(
                DR_STR(g_strSsLoadSavedGame, "SS_LOAD_SAVED_GAME"));
            Shell_CreateSinglePlayerButton(window, data_20c04c, data_20c050, 0x0f, label);
        }
        {
            char *label = Shell_LookupSinglePlayerText(
                DR_STR(g_strSsPlayCustomMission, "SS_PLAY_CUSTOM_MISSION"));
            Shell_CreateSinglePlayerButton(window, data_20c054, data_20c058, 0x10, label);
        }
        {
            char *label = Shell_LookupSinglePlayerText(
                DR_STR(g_strSinglePlayerSsPreviousMenu, "SS_PREVIOUS_MENU"));
            Shell_CreateSinglePlayerButton(window, data_20c05c, data_20c060, 0x03, label);
        }
        return 0;

    case 0x10: {
        int result = Shell_BaseWindowProc(window, msg, p1, p2, p3, p4);
        if (g_shellSinglePlayerCdEnforceState) {
            Shell_DrawCdEnforceMessage(g_shellSinglePlayerCdEnforceState);
        }
        return result;
    }

    case 0x30:
        switch (p1) {
        case 0x0f:
            if (g_hasAnyCd && provisional_sub_d100()) {
                window->nextScreen = 0x0f;
            } else {
                if (g_hasOriginalCd) {
                    g_shellSinglePlayerCdEnforceState = 4;
                } else if (g_hasExpansionCd) {
                    g_shellSinglePlayerCdEnforceState = 5;
                } else {
                    g_shellSinglePlayerCdEnforceState = 1;
                }
                Shell_DrawCdEnforceMessage(g_shellSinglePlayerCdEnforceState);
                window->nextScreen = 0;
            }
            return 0;

        case 0x10:
            if (g_hasAnyCd && provisional_sub_d100()) {
                window->nextScreen = 0x10;
            } else {
                if (g_hasOriginalCd) {
                    g_shellSinglePlayerCdEnforceState = 4;
                } else if (g_hasExpansionCd) {
                    g_shellSinglePlayerCdEnforceState = 5;
                } else {
                    g_shellSinglePlayerCdEnforceState = 1;
                }
                Shell_DrawCdEnforceMessage(g_shellSinglePlayerCdEnforceState);
                window->nextScreen = 0;
            }
            return 0;

        case 0x12:
            if (g_hasExpansionCd && provisional_sub_d100()) {
                window->nextScreen = 0x12;
            } else {
                if (g_hasExpansionCd) {
                    g_shellSinglePlayerCdEnforceState = 5;
                } else {
                    g_shellSinglePlayerCdEnforceState = 3;
                }
                Shell_DrawCdEnforceMessage(g_shellSinglePlayerCdEnforceState);
                window->nextScreen = 0;
            }
            return 0;

        case 0x18:
            if (g_hasOriginalCd && provisional_sub_d100()) {
                window->nextScreen = 0x18;
            } else {
                if (g_hasOriginalCd) {
                    g_shellSinglePlayerCdEnforceState = 4;
                } else {
                    g_shellSinglePlayerCdEnforceState = 2;
                }
                Shell_DrawCdEnforceMessage(g_shellSinglePlayerCdEnforceState);
                window->nextScreen = 0;
            }
            return 0;
        }
        break;
    }

    return Shell_BaseWindowProc(window, msg, p1, p2, p3, p4);
}
