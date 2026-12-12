#pragma once

#include "dr_types.h"
// Canonical shared Shell dialog window layout, control-button helpers, and
// screen-handler prototypes recovered from GOG 2.1.0.46 DKREIGN.EXE
// (Shell.c / shell_*.cpp, RVAs 0x179320..0x185ff4).
//
// Layout verified across Shell_BaseWindowProc (0x179540), Shell_MainDialogProc
// (0x17a840..0x17b0dc), Shell_MissionsDialogProc (0x17eea0), Shell_StoryDialogProc
// (0x181100), Shell_TrainingDialogProc (0x1814a0), and Shell_ArchiveDialogProc
// (0x1836e0).

#include "graph_draw.h"
#include "redwin_control.h"

struct ShellDialogWindow {
    RedwinControl control;        // +0x00 .. +0x4f: common RedWin control prefix
    unsigned char shellState[0x10]; // +0x50 .. +0x5f: dialog-specific state prefix
    int nextScreen;               // +0x60: target screen ID on dialog exit/transition
};

DR_I386_SIZE_CHECK(DrShellDialogWindowSizeCheck, sizeof(ShellDialogWindow) == 0x64);

// Main-menu button coordinates and CD-enforcement state (Shell_MainDialogProc @ 0x17a840).
extern "C" {
extern int g_shellMainCreditsBtnX;       // RVA 0x20c014 (initial 240)
extern int g_shellMainCreditsBtnY;       // RVA 0x20c018 (initial 340)
extern int g_shellMainAddonCreditsBtnX;  // RVA 0x20c01c (initial 320)
extern int g_shellMainAddonCreditsBtnY;  // RVA 0x20c020 (initial 340)
extern int g_shellMainCdEnforceState;    // RVA 0x312db8 (.bss)

// Credits dialog state (Shell_CreditsDialogProc @ 0x184120..0x1845b0).
extern int g_shellCreditsTotalHeight;      // RVA 0x20c788 (.data, initial -1)
extern GraphClipRect g_shellCreditsClipRect; // RVA 0x30ff98 (.bss, 16 B)
extern int g_shellCreditsScrollSpeed;      // RVA 0x310840 (.bss)
extern void *g_shellCreditsFastBtn;        // RVA 0x310d20 (.bss)
extern int g_shellCreditsScrollY;          // RVA 0x310d5c (.bss)
extern void *g_shellCreditsPrevMenuCtrl;   // RVA 0x310fdc (.bss)
extern int g_shellCreditsDelayTicks;       // RVA 0x310fe0 (.bss)
extern void *g_shellCreditsTitleCtrl;      // RVA 0x312b28 (.bss)
extern void *g_shellCreditsSlowBtn;        // RVA 0x312c78 (.bss)

// Shared Shell window/dialog procedures (__fastcall, ret 0x10).
int __fastcall Shell_BaseWindowProc(
    void *window, unsigned long msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4); // RVA 0x179540
int __fastcall Shell_MainDialogProc(
    void *window, unsigned long msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4); // RVA 0x17a840..0x17b0dc
int __fastcall Shell_LoadSaveDialogProc(
    void *window, unsigned long msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4); // RVA 0x17cd60..0x17df60
int __fastcall Shell_StatsScreenWindowProc(
    void *window, unsigned long msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4); // RVA 0x17e000
int __fastcall Shell_TransitionDialogProc(
    void *window, unsigned long msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4); // RVA 0x17eba0
int __fastcall Shell_MissionsDialogProc(
    void *window, unsigned long msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4); // RVA 0x17eea0
int __fastcall Shell_OptionsDialogProc(
    void *window, unsigned long msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4); // RVA 0x17faa0..0x181100
int __fastcall Shell_StoryDialogProc(
    void *window, unsigned long msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4); // RVA 0x181100
int __fastcall Shell_TrainingDialogProc(
    void *window, unsigned long msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4); // RVA 0x1814a0
int __fastcall Shell_ArchiveDialogProc(
    void *window, unsigned long msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4); // RVA 0x1836e0
int __fastcall Shell_CreditsDialogProc(
    void *window, unsigned long msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4); // RVA 0x184120..0x1845b0
int __fastcall Shell_ExpansionMissionsDialogProc(
    void *window, unsigned long msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4); // RVA 0x1845b0..0x18524e
int __fastcall Shell_CreditsWindowProc(
    void *window, unsigned long msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4); // RVA 0x185fc0

// Shared Shell control-creation and helper routines.
void __fastcall Shell_SelectMission(int missionIndex, int sideId);     // RVA 0x179940
void __fastcall Shell_CreateTextButton(
    void *parent, int x, int y, int w, int h, int buttonId, const char *label); // RVA 0x179b90
void __fastcall Shell_CreateAltTextButton(
    void *parent, int x, int y, int w, int h, int buttonId, const char *label); // RVA 0x179bf0
void __fastcall Shell_CreateMainTextButton(
    void *parent, int x, int y, int w, int h, int buttonId, const char *label); // RVA 0x179c50
void __fastcall Shell_CreateNavigationButtons(
    void *parentWindow,
    const char *topLabelKey,
    const char *bottomLabelKey,
    const char *leftLabelKey,
    const char *rightLabelKey);                                        // RVA 0x17a1c0
void __fastcall Shell_DrawCdEnforceMessage(int mode);                  // RVA 0x17a630
void __fastcall Shell_FormatSideName(char *outBuf, int sideId);        // RVA 0x17b7f0..0x17b9fc
int __fastcall Shell_FindTeamSide(const char *sideName, int fallback); // RVA 0x17ba00
void __fastcall Shell_PopulateTextBox(
    const char *text, void *scrollBox, int flags, int maxWidth);       // RVA 0x183240
int __fastcall Shell_DrawCredits(
    const GraphClipRect *clip, int startY);                            // RVA 0x183e10
}
