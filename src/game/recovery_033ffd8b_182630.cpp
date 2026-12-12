#include "state_views.h"
#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x182630, 0x182a64) (1076 bytes).
// Queue symbol: @Shell_BriefingDialogProc@24.
// Semantic name: Shell_BriefingDialogProc.
// Dialog window procedure for the mission briefing screen ("brief_f" / "brief_i"):
// on message 1 (init), populates the Freedom Guard (g_shellSideId == 0xdb) or
// Imperium launch button, back button, scroll box, and wrapped briefing text
// from section '\1'; delegates all other messages to Shell_BaseWindowProc.

#include "retail_strings.h"

extern "C" {
// RVA 0x040dd0 (@TextTable_Lookup@16; legacy @provisional_sub_40dd0@16)
int __fastcall provisional_sub_40dd0(
    const char *key, char *outBuffer, int maxLength, int flags);

// RVA 0x178fd0 (@Shell_ReadBriefing@4)
void __fastcall Shell_ReadBriefing(const char *scenarioName);

// RVA 0x179170 (@Shell_WrapBriefingLine@20)
const char *__fastcall Shell_WrapBriefingLine(
    char *outLine, const char *text, int flags, int maxWidth, int maxLength);

// RVA 0x179320 (@Shell_FindBriefingSection@4)
const char *__fastcall Shell_FindBriefingSection(int sectionIndex);

// RVA 0x179540 (@Shell_BaseWindowProc@24)
int __fastcall Shell_BaseWindowProc(
    void *window, unsigned long msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);

// RVA 0x179cb0 (@Redwin_CreateGraphicButton@40)
void *__fastcall Redwin_CreateGraphicButton(
    void *parent,
    int x,
    int y,
    int width,
    int height,
    int buttonId,
    const char *labelText,
    const char *resourceName,
    int spriteX,
    int spriteY);

// RVA 0x183240 (@Shell_PopulateTextBox@16)
void __fastcall Shell_PopulateTextBox(
    const char *text, void *scrollBox, int flags, int maxWidth);

// RVA 0x188f80 (@Redwin_SendMessage@24)
int __fastcall Redwin_SendMessage(
    void *window, unsigned long msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);

// RVA 0x18ae70 (@RedWin_CreateControl@44)
void *__fastcall RedWin_CreateControl(
    unsigned int classTag, void *parent, int style,
    int x, int y, int w, int h,
    dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);

extern char *g_shellTextCursor;               // RVA 0x20c210 (_g_shellTextCursor)
extern char g_briefingText[];                 // RVA 0x311668 (_g_briefingText)
extern char g_shellTextBufferA[];             // RVA 0x312a18 (_g_shellTextBufferA)
extern void *g_briefingScrollBox;             // RVA 0x312db4 (proposed _g_briefingScrollBox)
extern char g_shellTextBufferB[];             // RVA 0x312dc0 (_g_shellTextBufferB)
extern int g_singleByteText;                  // RVA 0x32bfe0 (_g_singleByteText)
extern int g_hasExpansionCd;                  // RVA 0x34d6f8 (_g_hasExpansionCd)
extern char g_scenarioBaseName[];             // RVA 0x34e718 (_g_scenarioBaseName)

extern const char g_strBriefingFgLaunchGfx[]; // RVA 0x20e3d8 ("bf_lnch")
extern const char g_strBriefingFgSsLaunch[];  // RVA 0x20e3e0 ("SS_LAUNCH")
extern const char g_strBriefingFgSsBack[];    // RVA 0x20e3ec ("SS_BACK")
extern const char g_strBriefingImpLaunchGfx[];// RVA 0x20e3f4 ("bi_lnch")
extern const char g_strBriefingImpSsLaunch[]; // RVA 0x20e3fc ("SS_LAUNCH")
extern const char g_strBriefingImpSsBack[];   // RVA 0x20e408 ("SS_BACK")
}

static inline char *Shell_LookupBriefingText(const char *labelKey) {
    g_shellTextCursor = (g_shellTextCursor == g_shellTextBufferA)
        ? g_shellTextBufferB
        : g_shellTextBufferA;
    g_shellTextCursor[0] = '\0';
    provisional_sub_40dd0(labelKey, g_shellTextCursor, 255, 1);
    return g_shellTextCursor;
}

static inline const char *Shell_FindBriefingSectionInlined(char sectionTag) {
    const char *cursor = g_briefingText;
    unsigned char ch;
    for (;;) {
        ch = (unsigned char)*cursor++;
        if (!g_singleByteText) {
            if (ch > 0x7f && (ch < 0xa0 || ch > 0xdf)) {
                cursor++;
            }
        }
        if (ch == '\\') {
            ch = (unsigned char)*cursor++;
            if ((char)ch == sectionTag) {
                return cursor;
            }
        }
        if (ch == 0) {
            return 0;
        }
    }
}

extern "C" int __fastcall Shell_BriefingDialogProc(
    void *window,
    unsigned long msg,
    dr_iptr p1,
    dr_iptr p2,
    dr_iptr p3,
    dr_iptr p4) {
    if (msg != 1) {
        return Shell_BaseWindowProc(window, msg, p1, p2, p3, p4);
    }

    if (g_shellSideId == 0xdb) {
        char *launchLabel = Shell_LookupBriefingText(
            DR_STR(g_strBriefingFgSsLaunch, "SS_LAUNCH"));
        Redwin_CreateGraphicButton(
            window,
            0xfa,
            0x195,
            0xa0,
            0x3c,
            5,
            launchLabel,
            DR_STR(g_strBriefingFgLaunchGfx, "bf_lnch"),
            0xfa,
            0x19a);

        char *backLabel = Shell_LookupBriefingText(
            DR_STR(g_strBriefingFgSsBack, "SS_BACK"));
        void *backButton = RedWin_CreateControl(
            0x4254544e, window, 0, 0x0f, 0x195, 0x87, 0x3c, 9, 0, 0, 0);
        if (backButton) {
            RedWin_CreateControl(
                0x54455854, backButton, 0xa3, 0, 0, 0x87, 0x3c, (dr_iptr)backLabel, 2, 3, 4);
        }

        void *scrollBox = RedWin_CreateControl(
            0x53424f58, window, 0, 0x19, 0x14, 0x113, 0x154, 0, 0, 0, 0);
        g_briefingScrollBox = scrollBox;

        if (!g_singleByteText && !g_hasExpansionCd) {
            Shell_ReadBriefing(g_scenarioBaseName);
            const char *section = Shell_FindBriefingSectionInlined('1');
            if (!section) {
                section = g_briefingText;
            }
            Shell_PopulateTextBox(section, scrollBox, 0, 0xff);
        } else {
            char lineBuf[256];
            Shell_ReadBriefing(g_scenarioBaseName);
            const char *section = Shell_FindBriefingSectionInlined('1');
            if (!section) {
                section = g_briefingText;
            }
            if (section) {
                for (;;) {
                    lineBuf[0] = '\0';
                    section = Shell_WrapBriefingLine(lineBuf, section, 0, 0xff, 255);
                    if (!section) {
                        break;
                    }
                    if (lineBuf[0] == '\x01') {
                        break;
                    }
                    Redwin_SendMessage(scrollBox, 0x60, (dr_iptr)lineBuf, 0, 0, 0);
                }
            }
        }
        return 0;
    }

    char *launchLabel = Shell_LookupBriefingText(
        DR_STR(g_strBriefingImpSsLaunch, "SS_LAUNCH"));
    Redwin_CreateGraphicButton(
        window,
        0x91,
        0x15c,
        0x69,
        0x4b,
        5,
        launchLabel,
        DR_STR(g_strBriefingImpLaunchGfx, "bi_lnch"),
        0x8a,
        0x15e);

    char *backLabel = Shell_LookupBriefingText(
        DR_STR(g_strBriefingImpSsBack, "SS_BACK"));
    void *backButton = RedWin_CreateControl(
        0x4254544e, window, 0, 0x0a, 0x190, 0x50, 0x41, 9, 0, 0, 0);
    if (backButton) {
        RedWin_CreateControl(
            0x54455854, backButton, 0xa3, 0, 0, 0x50, 0x41, (dr_iptr)backLabel, 2, 3, 4);
    }

    void *scrollBox = RedWin_CreateControl(
        0x53424f58, window, 0, 0x15e, 0x96, 0xff, 0x127, 0, 0, 0, 0);
    g_briefingScrollBox = scrollBox;

    if (!g_singleByteText && !g_hasExpansionCd) {
        Shell_ReadBriefing(g_scenarioBaseName);
        const char *section = Shell_FindBriefingSection(1);
        if (!section) {
            section = g_briefingText;
        }
        Shell_PopulateTextBox(section, scrollBox, 0, 0xeb);
        return 0;
    }

    {
        char lineBuf[256];
        Shell_ReadBriefing(g_scenarioBaseName);
        const char *section = Shell_FindBriefingSection(1);
        if (!section) {
            section = g_briefingText;
        }
        if (section) {
            for (;;) {
                lineBuf[0] = '\0';
                section = Shell_WrapBriefingLine(lineBuf, section, 0, 0xeb, 255);
                if (!section) {
                    break;
                }
                if (lineBuf[0] == '\x01') {
                    break;
                }
                Redwin_SendMessage(scrollBox, 0x60, (dr_iptr)lineBuf, 0, 0, 0);
            }
        }
    }
    return 0;
}
