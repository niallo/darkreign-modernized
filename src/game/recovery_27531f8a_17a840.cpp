#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x17a840, 0x17b1e9) (2473 bytes;
// code [0x17a840, 0x17b0dc) + switch jump/index tables [0x17b0dc, 0x17b1e9);
// followed by 7-byte alignment NOP 8d a4 24 00 00 00 00 at [0x17b1e9, 0x17b1f0)).
// Semantic name: Shell_MainDialogProc (@Shell_MainDialogProc@24).
// Source unit: Shell\shell.c (neighboring Shell_DrawCdEnforceMessage @ 0x17a630
// and Shell_SinglePlayerDialogProc @ 0x17b1f0).

#include "retail_strings.h"
#include "shell.h"
#include "redwin.h"

extern "C" {
// RVA 0xd100 (@Media_CheckCdUnchanged@0)
int __fastcall provisional_sub_d100(void);

// RVA 0x14ab0 (@Video_SetPaletteIntensity@4)
void __fastcall Video_SetPaletteIntensity(int intensity);

// RVA 0x14ae0 (@Video_GetPaletteIntensity@0)
int __fastcall Video_GetPaletteIntensity(void);

// RVA 0x40dd0 (@TextTable_Lookup@16)
int __fastcall provisional_sub_40dd0(const char *key, char *outBuffer, int maxLength, int flags);

// RVA 0x18ae70 (@RedWin_CreateControl@44)
void *__fastcall RedWin_CreateControl(
    unsigned int classTag, void *parent, int style,
    int x, int y, int w, int h,
    dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);

int __fastcall Redwin_SendMessage(void *control, dr_uptr message,
    dr_uptr param1, dr_uptr param2, dr_uptr param3, dr_uptr param4);

// Credits alternate mode flag (.data, RVA 0x20bfd0).
extern int g_shellCreditsAlternateMode;

// Main-menu button coordinates (.data, RVAs 0x20bfec..0x20c038;
// g_shellMainCreditsBtnX/Y and g_shellMainAddonCreditsBtnX/Y declared in shell.h).
extern int data_20bfec; // RVA 0x20bfec (initial 240, Single Player X)
extern int data_20bff0; // RVA 0x20bff0 (initial 90, Single Player Y)
extern int data_20bff4; // RVA 0x20bff4 (initial 240, Multi Player X)
extern int data_20bff8; // RVA 0x20bff8 (initial 135, Multi Player Y)
extern int data_20bffc; // RVA 0x20bffc (initial 240, Instant Action X)
extern int data_20c000; // RVA 0x20c000 (initial 188, Instant Action Y)
extern int data_20c004; // RVA 0x20c004 (initial 240, Construction Kit X)
extern int data_20c008; // RVA 0x20c008 (initial 238, Construction Kit Y)
extern int data_20c00c; // RVA 0x20c00c (initial 240, Replay Intro X)
extern int data_20c010; // RVA 0x20c010 (initial 290, Replay Intro Y)
extern int data_20c024; // RVA 0x20c024 (initial 240, Quit X)
extern int data_20c028; // RVA 0x20c028 (initial 403, Quit Y)
extern int data_20c02c; // RVA 0x20c02c (initial 240, Bright X)
extern int data_20c030; // RVA 0x20c030 (initial 411, Bright Y)
extern int data_20c034; // RVA 0x20c034 (initial 434, Dark X)
extern int data_20c038; // RVA 0x20c038 (initial 411, Dark Y)

// Shared Shell ping-pong localization text buffers.
extern char *g_shellTextCursor;    // RVA 0x20c210
extern char g_shellTextBufferA[];  // RVA 0x312a18
extern char g_shellTextBufferB[];  // RVA 0x312dc0

// Localization keys (.data, RVAs 0x20d64c..0x20d708).
extern const char g_strShellMainMenu[];      // RVA 0x20d64c ("SS_MAIN_MENU")
extern const char g_strSsSinglePlayer[];     // RVA 0x20d65c ("SS_SINGLE_PLAYER")
extern const char g_strSsMultiPlayer[];      // RVA 0x20d670 ("SS_MULTI_PLAYER")
extern const char g_strSsInstantAction[];    // RVA 0x20d680 ("SS_INSTANT_ACTION")
extern const char g_strSsConstructionKit[];  // RVA 0x20d694 ("SS_CONSTRUCTION_KIT")
extern const char g_strSsReplayIntro[];      // RVA 0x20d6a8 ("SS_REPLAY_INTRO")
extern const char g_strSsCredits[];          // RVA 0x20d6b8 ("SS_CREDITS")
extern const char g_strSsAddonCredits[];     // RVA 0x20d6c4 ("SS_ADDON_CREDITS")
extern const char g_strSsCreditsAlt[];       // RVA 0x20d6d8 ("SS_CREDITS")
extern const char g_strSsAddonCreditsAlt[];  // RVA 0x20d6e4 ("SS_ADDON_CREDITS")
extern const char g_strShellMainQuit[];      // RVA 0x20d6f8 ("SS_QUIT")
extern const char g_strSsDark[];             // RVA 0x20d700 ("SS_DARK")
extern const char g_strSsBright[];           // RVA 0x20d708 ("SS_BRIGHT")

// Localization single-byte text mode flag (.bss, RVA 0x32bfe0).
extern int g_singleByteText;

// CD presence flags (.bss, RVAs 0x34d6f8..0x34d700).
extern int g_hasExpansionCd; // RVA 0x34d6f8
extern int g_hasOriginalCd;  // RVA 0x34d6fc
extern int g_hasAnyCd;       // RVA 0x34d700
}

static __inline char *Shell_LookupMainText(const char *labelKey) {
    g_shellTextCursor = (g_shellTextCursor == g_shellTextBufferA)
        ? g_shellTextBufferB
        : g_shellTextBufferA;
    g_shellTextCursor[0] = '\0';
    provisional_sub_40dd0(labelKey, g_shellTextCursor, 255, 1);
    return g_shellTextCursor;
}

static __inline void *Shell_CreateMainButtonInline(
    void *parentWindow, int x, int y, int width, int height, int buttonId, const char *label) {
    void *button = RedWin_CreateControl(
        0x4254544e, parentWindow, 0, x, y, width, height, buttonId, 0, 0, 0);
    if (button) {
        RedWin_CreateControl(
            0x54455854, button, 0xa3, 0, 0, width, height, (dr_iptr)label, 0xa, 0xb, 0xc);
    }
    return button;
}

static void Shell_CreateGameOptionsButton(void *window) {
    void *button = Shell_CreateMainButtonInline(window, 240, 35, 160, 30, 0xf3, "GAME OPTIONS");
    // The menu artwork contains the empty button frames. Borrow the Single Player
    // frame for all three button states, one row above its original position.
    const dr_uptr background = static_cast<RedwinControlBase *>(window)->fontHandle;
    if (button && background) {
        const int frameX = 202, frameY = 79;
        const int source = (frameY << 16) | frameX;
        Redwin_SendMessage(button, REDWIN_CORE_MSG_SET_APPEAR, background, source, source, source);
        Redwin_SendMessage(button, REDWIN_CORE_MSG_SET_CLIP_RECT, frameX, frameY - 51, 232, 44);
    }
}

extern "C" int __fastcall Shell_MainDialogProc(
    void *window,
    dr_uptr msg,
    dr_iptr p1,
    dr_iptr p2,
    dr_iptr p3,
    dr_iptr p4) {
    ShellDialogWindow *dialog = (ShellDialogWindow *)window;

    switch (msg & 0xffffu) {
    case 1:
        Shell_CreateGameOptionsButton(window);
        g_shellMainCdEnforceState = 0;
        RedWin_CreateControl(
            0x54455854,
            window,
            0x20,
            0x140,
            0,
            0,
            0x1e,
            (dr_iptr)Shell_LookupMainText(DR_STR(g_strShellMainMenu, "SS_MAIN_MENU")),
            0xd,
            0,
            0);
        {
            char *label = Shell_LookupMainText(DR_STR(g_strSsSinglePlayer, "SS_SINGLE_PLAYER"));
            Shell_CreateMainButtonInline(window, data_20bfec, data_20bff0, 0xa0, 0x1e, 0x0a, label);
        }
        {
            char *label = Shell_LookupMainText(DR_STR(g_strSsMultiPlayer, "SS_MULTI_PLAYER"));
            Shell_CreateMainButtonInline(window, data_20bff4, data_20bff8, 0xa0, 0x1e, 0x0b, label);
        }
        {
            char *label = Shell_LookupMainText(DR_STR(g_strSsInstantAction, "SS_INSTANT_ACTION"));
            Shell_CreateMainButtonInline(window, data_20bffc, data_20c000, 0xa0, 0x1e, 0x0c, label);
        }
        {
            char *label = Shell_LookupMainText(DR_STR(g_strSsConstructionKit, "SS_CONSTRUCTION_KIT"));
            Shell_CreateMainButtonInline(window, data_20c004, data_20c008, 0xa0, 0x1e, 0x06, label);
        }
        {
            char *label = Shell_LookupMainText(DR_STR(g_strSsReplayIntro, "SS_REPLAY_INTRO"));
            Shell_CreateMainButtonInline(window, data_20c00c, data_20c010, 0xa0, 0x1e, 0x02, label);
        }
        if (g_singleByteText) {
            {
                char *label = Shell_LookupMainText(DR_STR(g_strSsCredits, "SS_CREDITS"));
                Shell_CreateMainButtonInline(
                    window, g_shellMainCreditsBtnX, g_shellMainCreditsBtnY, 0x50, 0x1e, 0xef, label);
            }
            {
                char *label = Shell_LookupMainText(DR_STR(g_strSsAddonCredits, "SS_ADDON_CREDITS"));
                Shell_CreateMainButtonInline(
                    window, g_shellMainAddonCreditsBtnX, g_shellMainAddonCreditsBtnY, 0x50, 0x1e, 0xf0, label);
            }
        } else {
            {
                char *label = Shell_LookupMainText(DR_STR(g_strSsCreditsAlt, "SS_CREDITS"));
                Shell_CreateMainButtonInline(
                    window, g_shellMainCreditsBtnX - 9, g_shellMainCreditsBtnY, 0x50, 0x1e, 0xef, label);
            }
            {
                char *label = Shell_LookupMainText(DR_STR(g_strSsAddonCreditsAlt, "SS_ADDON_CREDITS"));
                Shell_CreateMainButtonInline(
                    window, g_shellMainAddonCreditsBtnX + 5, g_shellMainAddonCreditsBtnY, 0x50, 0x1e, 0xf0, label);
            }
        }
        {
            char *label = Shell_LookupMainText(DR_STR(g_strShellMainQuit, "SS_QUIT"));
            Shell_CreateMainTextButton(window, data_20c024, data_20c028, 0xa0, 0x1e, 0x04, label);
        }
        {
            char *label = Shell_LookupMainText(DR_STR(g_strSsDark, "SS_DARK"));
            Shell_CreateMainTextButton(window, data_20c034, data_20c038, 0xa0, 0x1e, 0xf2, label);
        }
        {
            char *label = Shell_LookupMainText(DR_STR(g_strSsBright, "SS_BRIGHT"));
            Shell_CreateMainTextButton(window, data_20c02c, data_20c030, 0xa0, 0x1e, 0xf1, label);
        }
        return 0;

    case 0x10: {
        int result = Shell_BaseWindowProc(window, msg, p1, p2, p3, p4);
        if (g_shellMainCdEnforceState) {
            Shell_DrawCdEnforceMessage(g_shellMainCdEnforceState);
        }
        return result;
    }

    case 0x30:
        switch (p1) {
        case 0xf3:
            dialog->nextScreen = 0xf3;
            return 0;
        case 0x06:
            if (g_hasAnyCd && provisional_sub_d100()) {
                dialog->nextScreen = 0x06;
            } else {
                if (g_hasOriginalCd) {
                    g_shellMainCdEnforceState = 4;
                } else if (g_hasExpansionCd) {
                    g_shellMainCdEnforceState = 5;
                } else {
                    g_shellMainCdEnforceState = 1;
                }
                Shell_DrawCdEnforceMessage(g_shellMainCdEnforceState);
                dialog->nextScreen = 0;
            }
            return 0;

        case 0x0a:
            if (g_hasAnyCd && provisional_sub_d100()) {
                dialog->nextScreen = 0x0a;
            } else {
                if (g_hasOriginalCd) {
                    g_shellMainCdEnforceState = 4;
                } else if (g_hasExpansionCd) {
                    g_shellMainCdEnforceState = 5;
                } else {
                    g_shellMainCdEnforceState = 1;
                }
                Shell_DrawCdEnforceMessage(g_shellMainCdEnforceState);
                dialog->nextScreen = 0;
            }
            return 0;

        case 0x0c:
            if (g_hasAnyCd && provisional_sub_d100()) {
                dialog->nextScreen = 0x0c;
            } else {
                if (g_hasOriginalCd) {
                    g_shellMainCdEnforceState = 4;
                } else if (g_hasExpansionCd) {
                    g_shellMainCdEnforceState = 5;
                } else {
                    g_shellMainCdEnforceState = 1;
                }
                Shell_DrawCdEnforceMessage(g_shellMainCdEnforceState);
                dialog->nextScreen = 0;
            }
            return 0;

        case 0xef:
            dialog->nextScreen = 0x0e;
            g_shellCreditsAlternateMode = 0;
            return 0;

        case 0xf0:
            dialog->nextScreen = 0x0e;
            g_shellCreditsAlternateMode = 1;
            return 0;

        case 0xf1:
            Video_SetPaletteIntensity(Video_GetPaletteIntensity() + 1);
            return 0;

        case 0xf2:
            Video_SetPaletteIntensity(Video_GetPaletteIntensity() - 1);
            return 0;
        }
        break;
    }

    return Shell_BaseWindowProc(window, msg, p1, p2, p3, p4);
}
