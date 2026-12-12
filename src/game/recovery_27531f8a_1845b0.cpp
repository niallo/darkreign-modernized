#include "state_views.h"
#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1845b0, 0x185250) (3232 bytes;
// body [0x1845b0, 0x185182), switch jump table at [0x185184, 0x185194) and
// index table at [0x185194, 0x18524e)).
// Queue symbol: @Shell_ExpansionMissionsDialogProc@24.
// Semantic name: Shell_ExpansionMissionsDialogProc.

#include "retail_strings.h"

struct ShellExpansionDialogWindow {
#ifdef DR_PORT_LP64
    unsigned char pad00[0x88];
#else
    unsigned char pad00[0x60];
#endif
    int nextScreen;
};

struct ExpansionMissionControl {
#ifdef DR_PORT_LP64
    unsigned char pad00[0x20];
#else
    unsigned char pad00[0x14];
#endif
    unsigned int flags;
};

extern "C" {
// RVA 0x40dd0 (@TextTable_Lookup@16)
int __fastcall provisional_sub_40dd0(const char *key, char *outBuffer, int maxLength, int flags);

// RVA 0x179540 (@Shell_BaseWindowProc@24)
int __fastcall Shell_BaseWindowProc(
    void *window, unsigned long msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);

// RVA 0x179940 (@Shell_SelectMission@8)
void __fastcall Shell_SelectMission(int missionIndex, int sideId);

// RVA 0x179c50 (@Shell_CreateMainTextButton@28)
ExpansionMissionControl *__fastcall Shell_CreateMainTextButton(
    void *parent, int x, int y, int w, int h, int buttonId, const char *label);

// RVA 0x18ae70 (@RedWin_CreateControl@44)
void *__fastcall RedWin_CreateControl(
    unsigned int classTag, void *parent, int style,
    int x, int y, int w, int h,
    dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);

// Existing bound globals
extern int data_20bfdc;                               // RVA 0x20bfdc (_data_20bfdc, standard button width 100)
extern char *g_shellTextCursor;                       // RVA 0x20c210 (_g_shellTextCursor)
extern char g_shellTextBufferA[];                     // RVA 0x312a18 (_g_shellTextBufferA)
extern char g_shellTextBufferB[];                     // RVA 0x312dc0 (_g_shellTextBufferB)

// Proposed new data bindings (button positions and dialog state)
extern int g_shellExpLaunchBtnX;                              // RVA 0x20c1e8 (270)
extern int g_shellExpLaunchBtnY;                              // RVA 0x20c1ec (190)
extern int g_shellExpPrevMenuBtnX;                            // RVA 0x20c1f0 (75)
extern int g_shellExpPrevMenuBtnY;                            // RVA 0x20c1f4 (413)
extern int g_shellExpMainMenuBtnX;                            // RVA 0x20c1f8 (186)
extern int g_shellExpMainMenuBtnY;                            // RVA 0x20c1fc (413)
extern int g_shellExpLoadSaveBtnX;                            // RVA 0x20c200 (355)
extern int g_shellExpLoadSaveBtnY;                            // RVA 0x20c204 (413)
extern int g_shellExpQuitBtnX;                                // RVA 0x20c208 (270)
extern int g_shellExpQuitBtnY;                                // RVA 0x20c20c (448)
ExpansionMissionControl *g_shellExpansionMissionButtons[14] = {}; // RVA 0x310078
ExpansionMissionControl *g_shellExpansionSelectedButton = {};     // RVA 0x310d58
extern int g_shellExpansionDialogState;                       // RVA 0x310d60

// Proposed new string literal bindings
extern const char g_strSsExpExpansionPack[]; // RVA 0x20e694 ("SS_EXPANSION_PACK")
extern const char g_strSsExpImperium[];     // RVA 0x20e6a8 ("SS_EXP_IMPERIUM")
extern const char g_strSsExpShadowhand[];   // RVA 0x20e6b8 ("SS_EXP_SHADOWHAND")
extern const char g_strSsExpFreedomguard[]; // RVA 0x20e6cc ("SS_EXP_FREEDOMGUARD")
extern const char g_strSsExpXenite[];       // RVA 0x20e6e0 ("SS_EXP_XENITE")
extern const char g_strSsExpPreviousMenu[]; // RVA 0x20e6f0 ("SS_PREVIOUS_MENU")
extern const char g_strSsExpMainMenu[];     // RVA 0x20e704 ("SS_MAIN_MENU")
extern const char g_strSsExpLoadSave[];     // RVA 0x20e714 ("SS_LOADSAVE")
extern const char g_strSsExpQuit[];         // RVA 0x20e720 ("SS_QUIT")
extern const char g_strSsExpLaunch[];       // RVA 0x20e728 ("SS_LAUNCH")
extern const char g_strSsShadowhand1[];     // RVA 0x20e734 ("SS_SHADOWHAND_1")
extern const char g_strSsShadowhand2[];     // RVA 0x20e744 ("SS_SHADOWHAND_2")
extern const char g_strSsShadowhand3[];     // RVA 0x20e754 ("SS_SHADOWHAND_3")
extern const char g_strSsShadowhand4[];     // RVA 0x20e764 ("SS_SHADOWHAND_4")
extern const char g_strSsShadowhand5[];     // RVA 0x20e774 ("SS_SHADOWHAND_5")
extern const char g_strSsShadowhand6[];     // RVA 0x20e784 ("SS_SHADOWHAND_6")
extern const char g_strSsShadowhand7[];     // RVA 0x20e794 ("SS_SHADOWHAND_7")
extern const char g_strSsXenite1[];         // RVA 0x20e7a4 ("SS_XENITE_1")
extern const char g_strSsXenite2[];         // RVA 0x20e7b0 ("SS_XENITE_2")
extern const char g_strSsXenite3[];         // RVA 0x20e7bc ("SS_XENITE_3")
extern const char g_strSsXenite4[];         // RVA 0x20e7c8 ("SS_XENITE_4")
extern const char g_strSsXenite5[];         // RVA 0x20e7d4 ("SS_XENITE_5")
extern const char g_strSsXenite6[];         // RVA 0x20e7e0 ("SS_XENITE_6")
extern const char g_strSsXenite7[];         // RVA 0x20e7ec ("SS_XENITE_7")
}

static inline char *Shell_LookupText(const char *labelKey) {
    g_shellTextCursor = (g_shellTextCursor == g_shellTextBufferA)
        ? g_shellTextBufferB
        : g_shellTextBufferA;
    g_shellTextCursor[0] = '\0';
    provisional_sub_40dd0(labelKey, g_shellTextCursor, 255, 1);
    return g_shellTextCursor;
}

static inline ExpansionMissionControl *Shell_CreateMainTextButtonInline(
    void *parent, int x, int y, int w, int h, int buttonId, const char *label) {
    void *button = RedWin_CreateControl(
        0x4254544e, parent, 0, x, y, w, h, buttonId, 0, 0, 0);
    if (button != 0) {
        button = RedWin_CreateControl(
            0x54455854, button, 0xa3, 0, 0, w, h, (dr_iptr)label, 10, 11, 12);
    }
    return (ExpansionMissionControl *)button;
}

extern "C" int __fastcall Shell_ExpansionMissionsDialogProc(
    ShellExpansionDialogWindow *window,
    unsigned long msg,
    dr_iptr p1,
    dr_iptr p2,
    dr_iptr p3,
    dr_iptr p4) {
    switch (msg & 0xffffu) {
    case 1:
        g_shellExpansionDialogState = 0;
        g_shellSelectedMissionId = 0;

        {
            const char *expTitle = Shell_LookupText(
                DR_STR(g_strSsExpExpansionPack, "SS_EXPANSION_PACK"));
            // GOG's main MlstrnEx.cfg blanks SS_EXPANSION_PACK (""); fall back to retail label.
            if (expTitle[0] == '\0') {
                expTitle = "DARK REIGN EXPANSION";
            }
            RedWin_CreateControl(
                0x54455854, window, 0x20, 320, 0, 0, 30,
                (dr_iptr)expTitle,
                13, 0, 0);
        }
        RedWin_CreateControl(
            0x54455854, window, 0x20, 202, 140, 0, 30,
            (dr_iptr)Shell_LookupText(DR_STR(g_strSsExpImperium, "SS_EXP_IMPERIUM")),
            13, 0, 0);
        RedWin_CreateControl(
            0x54455854, window, 0x20, 202, 155, 0, 30,
            (dr_iptr)Shell_LookupText(DR_STR(g_strSsExpShadowhand, "SS_EXP_SHADOWHAND")),
            13, 0, 0);
        RedWin_CreateControl(
            0x54455854, window, 0x20, 437, 140, 0, 30,
            (dr_iptr)Shell_LookupText(DR_STR(g_strSsExpFreedomguard, "SS_EXP_FREEDOMGUARD")),
            13, 0, 0);
        RedWin_CreateControl(
            0x54455854, window, 0x20, 437, 155, 0, 30,
            (dr_iptr)Shell_LookupText(DR_STR(g_strSsExpXenite, "SS_EXP_XENITE")),
            13, 0, 0);

        Shell_CreateMainTextButtonInline(
            window, g_shellExpPrevMenuBtnX, g_shellExpPrevMenuBtnY, data_20bfdc, 30, 10,
            Shell_LookupText(DR_STR(g_strSsExpPreviousMenu, "SS_PREVIOUS_MENU")));
        Shell_CreateMainTextButtonInline(
            window, g_shellExpMainMenuBtnX, g_shellExpMainMenuBtnY, data_20bfdc, 30, 3,
            Shell_LookupText(DR_STR(g_strSsExpMainMenu, "SS_MAIN_MENU")));
        Shell_CreateMainTextButtonInline(
            window, g_shellExpLoadSaveBtnX, g_shellExpLoadSaveBtnY, data_20bfdc, 30, 15,
            Shell_LookupText(DR_STR(g_strSsExpLoadSave, "SS_LOADSAVE")));
        Shell_CreateMainTextButtonInline(
            window, g_shellExpQuitBtnX, g_shellExpQuitBtnY, data_20bfdc, 30, 4,
            Shell_LookupText(DR_STR(g_strSsExpQuit, "SS_QUIT")));
        Shell_CreateMainTextButtonInline(
            window, g_shellExpLaunchBtnX, g_shellExpLaunchBtnY, data_20bfdc, 30, 32,
            Shell_LookupText(DR_STR(g_strSsExpLaunch, "SS_LAUNCH")));

        g_shellExpansionMissionButtons[0] = Shell_CreateMainTextButtonInline(
            window, 139, 190, 126, 15, 0xcc,
            Shell_LookupText(DR_STR(g_strSsShadowhand1, "SS_SHADOWHAND_1")));
        if (g_shellExpansionStatusMaskLow > 0) {
            g_shellExpansionMissionButtons[1] = Shell_CreateMainTextButtonInline(
                window, 139, 210, 126, 15, 0xcd,
                Shell_LookupText(DR_STR(g_strSsShadowhand2, "SS_SHADOWHAND_2")));
        }
        if (g_shellExpansionStatusMaskLow > 1) {
            g_shellExpansionMissionButtons[2] = Shell_CreateMainTextButtonInline(
                window, 139, 230, 126, 15, 0xce,
                Shell_LookupText(DR_STR(g_strSsShadowhand3, "SS_SHADOWHAND_3")));
        }
        if (g_shellExpansionStatusMaskLow > 2) {
            g_shellExpansionMissionButtons[3] = Shell_CreateMainTextButtonInline(
                window, 139, 250, 126, 15, 0xcf,
                Shell_LookupText(DR_STR(g_strSsShadowhand4, "SS_SHADOWHAND_4")));
        }
        if (g_shellExpansionStatusMaskLow > 3) {
            g_shellExpansionMissionButtons[4] = Shell_CreateMainTextButton(
                window, 139, 270, 126, 15, 0xd0,
                Shell_LookupText(DR_STR(g_strSsShadowhand5, "SS_SHADOWHAND_5")));
        }
        if (g_shellExpansionStatusMaskLow > 4) {
            g_shellExpansionMissionButtons[5] = Shell_CreateMainTextButton(
                window, 139, 290, 126, 15, 0xd1,
                Shell_LookupText(DR_STR(g_strSsShadowhand6, "SS_SHADOWHAND_6")));
        }
        if (g_shellExpansionStatusMaskLow > 5) {
            g_shellExpansionMissionButtons[6] = Shell_CreateMainTextButton(
                window, 139, 310, 126, 15, 0xd2,
                Shell_LookupText(DR_STR(g_strSsShadowhand7, "SS_SHADOWHAND_7")));
        }

        g_shellExpansionMissionButtons[7] = Shell_CreateMainTextButton(
            window, 374, 190, 126, 15, 0xd3,
            Shell_LookupText(DR_STR(g_strSsXenite1, "SS_XENITE_1")));
        if (g_shellExpansionStatusMaskHigh > 0) {
            g_shellExpansionMissionButtons[8] = Shell_CreateMainTextButton(
                window, 374, 210, 126, 15, 0xd4,
                Shell_LookupText(DR_STR(g_strSsXenite2, "SS_XENITE_2")));
        }
        if (g_shellExpansionStatusMaskHigh > 1) {
            g_shellExpansionMissionButtons[9] = Shell_CreateMainTextButton(
                window, 374, 230, 126, 15, 0xd5,
                Shell_LookupText(DR_STR(g_strSsXenite3, "SS_XENITE_3")));
        }
        if (g_shellExpansionStatusMaskHigh > 2) {
            g_shellExpansionMissionButtons[10] = Shell_CreateMainTextButton(
                window, 374, 250, 126, 15, 0xd6,
                Shell_LookupText(DR_STR(g_strSsXenite4, "SS_XENITE_4")));
        }
        if (g_shellExpansionStatusMaskHigh > 3) {
            g_shellExpansionMissionButtons[11] = Shell_CreateMainTextButton(
                window, 374, 270, 126, 15, 0xd7,
                Shell_LookupText(DR_STR(g_strSsXenite5, "SS_XENITE_5")));
        }
        if (g_shellExpansionStatusMaskHigh > 4) {
            g_shellExpansionMissionButtons[12] = Shell_CreateMainTextButton(
                window, 374, 290, 126, 15, 0xd8,
                Shell_LookupText(DR_STR(g_strSsXenite6, "SS_XENITE_6")));
        }
        if (g_shellExpansionStatusMaskHigh > 5) {
            g_shellExpansionMissionButtons[13] = Shell_CreateMainTextButton(
                window, 374, 310, 126, 15, 0xd9,
                Shell_LookupText(DR_STR(g_strSsXenite7, "SS_XENITE_7")));
        }

        g_shellExpansionSelectedButton = 0;
        return 0;

    case 0x30:
        switch (p1) {
        case 0x20:
            if (g_shellSelectedMissionId != 0) {
                window->nextScreen = 0x13;
            }
            return 0;

        case 0xcc:
        case 0xcd:
        case 0xce:
        case 0xcf:
        case 0xd0:
        case 0xd1:
        case 0xd2:
            g_shellSelectedMissionId = p1;
            Shell_SelectMission(p1, 0xdd);
            if (g_shellExpansionSelectedButton != 0) {
                g_shellExpansionSelectedButton->flags &= ~0x200;
            }
            g_shellExpansionSelectedButton = g_shellExpansionMissionButtons[p1 - 0xcc];
            g_shellExpansionSelectedButton->flags |= 0x200;
            return 0;

        case 0xd3:
        case 0xd4:
        case 0xd5:
        case 0xd6:
        case 0xd7:
        case 0xd8:
        case 0xd9:
            g_shellSelectedMissionId = p1 - 7;
            Shell_SelectMission(p1 - 7, 0xde);
            if (g_shellExpansionSelectedButton != 0) {
                g_shellExpansionSelectedButton->flags &= ~0x200;
            }
            g_shellExpansionSelectedButton = g_shellExpansionMissionButtons[p1 - 0xcc];
            g_shellExpansionSelectedButton->flags |= 0x200;
            return 0;
        }
    }

    return Shell_BaseWindowProc(window, msg, p1, p2, p3, p4);
}
