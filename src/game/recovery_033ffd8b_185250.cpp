#include "state_views.h"
#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x185250, 0x1856bd) (1133 bytes).
// Retail source file clue: D:\Dev\Projects\DarkReign\Shell\shell.c (line 5532).
// Existing binding symbol: @Shell_ExpansionBriefingDialogProc@24.
// Expansion mission briefing dialog window procedure: builds Launch/Back buttons
// and the briefing scroll box for side 0xde or 0xdd, populates the scroll box
// from briefing section 1 (inlined scan for side 0xde, direct call to
// Shell_FindBriefingSection(1) for side 0xdd), and reports unknown sides.

#include "game_report.h"
#include "redwin.h"
#include "retail_strings.h"

extern "C" {
int __fastcall Shell_BaseWindowProc(
    void *window, unsigned long msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);
void __fastcall Shell_PopulateTextBox(
    const char *text, void *scrollBox, int flags, int maxWidth);
const char *__fastcall Shell_WrapBriefingLine(
    char *outBuf, const char *src, int flags, int maxWidth, int maxChars);
// RVA 0x040dd0 (@TextTable_Lookup@16; claim @provisional_sub_40dd0@16)
int __fastcall provisional_sub_40dd0(
    const char *key, char *outBuffer, int maxLength, int flags);

// RVA 0x178fd0 (@Shell_ReadBriefing@4)
void __fastcall Shell_ReadBriefing(const char *scenarioName);

// RVA 0x179320 (@Shell_FindBriefingSection@4)
char *__fastcall Shell_FindBriefingSection(int sectionIndex);

// RVA 0x17a050 (@Shell_CreateGraphicButton_17a050@40)
void *__fastcall Shell_CreateGraphicButton_17a050(
    void *parentWindow,
    int x,
    int y,
    int width,
    int height,
    int buttonId,
    const char *labelText,
    const char *resourceName,
    int imageX,
    int imageY);

// RVA 0x188f80 (@Redwin_SendMessage@24)
int __fastcall Redwin_SendMessage(
    void *window, unsigned int msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);

// RVA 0x18ae70 (@RedWin_CreateControl@44)
void *__fastcall RedWin_CreateControl(
    unsigned int classTag, void *parent, int style,
    int x, int y, int w, int h,
    dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);

// Bound globals
extern char *g_shellTextCursor;            // RVA 0x20c210 (_g_shellTextCursor)
extern char g_briefingText[];              // RVA 0x311668 (_g_briefingText)
extern char g_shellTextBufferA[];          // RVA 0x312a18 (_g_shellTextBufferA)
extern char g_shellTextBufferB[];          // RVA 0x312dc0 (_g_shellTextBufferB)
extern int g_singleByteText;               // RVA 0x32bfe0 (_g_singleByteText)
extern int g_hasExpansionCd;               // RVA 0x34d6f8 (_g_hasExpansionCd)
extern char g_scenarioBaseName[];          // RVA 0x34e718 (_g_scenarioBaseName)

// Unbound global (recorded in result.json for integrator)
extern void *g_shellBriefingScrollBox;     // RVA 0x310d50 (briefing 'SBOX' control handle)

// Externally bound retail .data strings (recorded in result.json for integrator)
extern const char g_strBriefingDeLaunchAnim[]; // RVA 0x20e7f8 ("bx_lnch")
extern const char g_strBriefingDeLaunch[];     // RVA 0x20e800 ("SS_LAUNCH")
extern const char g_strBriefingDeBack[];       // RVA 0x20e80c ("SS_BACK")
extern const char g_strBriefingDdLaunchAnim[]; // RVA 0x20e814 ("bs_lnch")
extern const char g_strBriefingDdLaunch[];     // RVA 0x20e81c ("SS_LAUNCH")
extern const char g_strBriefingDdBack[];       // RVA 0x20e828 ("SS_BACK")
extern const char retail_source_path_0020e830[]; // RVA 0x20e830 ("D:\\Dev\\Projects\\DarkReign\\Shell\\shell.c")
extern const char g_strBriefingUnknownSide[];  // RVA 0x20e858 ("Unknown SIDE")
}

static inline char *Shell_LookupBriefingText(const char *labelKey) {
    g_shellTextCursor = (g_shellTextCursor == g_shellTextBufferA)
        ? g_shellTextBufferB
        : g_shellTextBufferA;
    g_shellTextCursor[0] = '\0';
    provisional_sub_40dd0(labelKey, g_shellTextCursor, 255, 1);
    return g_shellTextCursor;
}

static inline char *Shell_FindBriefingSectionInline(int sectionIndex) {
    unsigned char target = static_cast<unsigned char>(sectionIndex + '0');
    char *cursor = g_briefingText;
    unsigned char ch;

    do {
        ch = static_cast<unsigned char>(*cursor++);
        if (!g_singleByteText && ch > 0x7f && (ch < 0xa0 || ch > 0xdf)) {
            ++cursor;
        }
        if (ch == '\\') {
            ch = static_cast<unsigned char>(*cursor++);
            if (ch == target) {
                return cursor;
            }
        }
    } while (ch != 0);

    return 0;
}

static inline void Shell_PopulateBriefingBoxDe(void *scrollBox, int wrapWidth) {
    char lineBuf[256];

    if (!g_singleByteText && !g_hasExpansionCd) {
        Shell_ReadBriefing(g_scenarioBaseName);
        const char *section = Shell_FindBriefingSectionInline(1);
        if (!section) {
            section = g_briefingText;
        }
        Shell_PopulateTextBox(section, scrollBox, 0, wrapWidth);
    } else {
        Shell_ReadBriefing(g_scenarioBaseName);
        const char *section = Shell_FindBriefingSectionInline(1);
        if (!section) {
            section = g_briefingText;
        }
        if (section) {
            for (;;) {
                lineBuf[0] = '\0';
                section = Shell_WrapBriefingLine(lineBuf, section, 0, wrapWidth, 255);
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
}

static inline void Shell_PopulateBriefingBoxDd(void *scrollBox, int wrapWidth) {
    char lineBuf[256];

    if (!g_singleByteText && !g_hasExpansionCd) {
        Shell_ReadBriefing(g_scenarioBaseName);
        const char *section = Shell_FindBriefingSection(1);
        if (!section) {
            section = g_briefingText;
        }
        Shell_PopulateTextBox(section, scrollBox, 0, wrapWidth);
    } else {
        Shell_ReadBriefing(g_scenarioBaseName);
        const char *section = Shell_FindBriefingSection(1);
        if (!section) {
            section = g_briefingText;
        }
        if (section) {
            for (;;) {
                lineBuf[0] = '\0';
                section = Shell_WrapBriefingLine(lineBuf, section, 0, wrapWidth, 255);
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
}

extern "C" int __fastcall Shell_ExpansionBriefingDialogProc(
    void *window, unsigned int msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4) {
    if ((msg & 0xffff) != 1) {
        return Shell_BaseWindowProc(window, msg, p1, p2, p3, p4);
    }

    if (g_shellSideId == 0xde) {
        Shell_CreateGraphicButton_17a050(
            window,
            250,
            405,
            160,
            60,
            5,
            Shell_LookupBriefingText(DR_STR(g_strBriefingDeLaunch, "SS_LAUNCH")),
            DR_STR(g_strBriefingDeLaunchAnim, "bx_lnch"),
            250,
            410);

        char *backLabel = Shell_LookupBriefingText(DR_STR(g_strBriefingDeBack, "SS_BACK"));
        void *backBtn = RedWin_CreateControl(
            0x4254544e, window, 0, 25, 416, 81, 40, 17, 0, 0, 0);
        if (backBtn) {
            RedWin_CreateControl(
                0x54455854, backBtn, 0xa3, 0, 0, 81, 40, (dr_iptr)backLabel, 15, 16, 17);
        }

        Shell_PopulateBriefingBoxDe(
            g_shellBriefingScrollBox = RedWin_CreateControl(
                0x53424f58, window, 0, 25, 20, 275, 340, 0, 0, 0, 0),
            255);
    } else if (g_shellSideId == 0xdd) {
        Shell_CreateGraphicButton_17a050(
            window,
            145,
            348,
            105,
            75,
            5,
            Shell_LookupBriefingText(DR_STR(g_strBriefingDdLaunch, "SS_LAUNCH")),
            DR_STR(g_strBriefingDdLaunchAnim, "bs_lnch"),
            138,
            350);

        char *backLabel = Shell_LookupBriefingText(DR_STR(g_strBriefingDdBack, "SS_BACK"));
        void *backBtn = RedWin_CreateControl(
            0x4254544e, window, 0, 10, 400, 80, 65, 17, 0, 0, 0);
        if (backBtn) {
            RedWin_CreateControl(
                0x54455854, backBtn, 0xa3, 0, 0, 80, 65, (dr_iptr)backLabel, 15, 16, 17);
        }

        Shell_PopulateBriefingBoxDd(
            g_shellBriefingScrollBox = RedWin_CreateControl(
                0x53424f58, window, 0, 350, 150, 255, 295, 0, 0, 0, 0),
            235);
    } else {
        g_reportFile = DR_STR(
            retail_source_path_0020e830,
            "D:\\Dev\\Projects\\DarkReign\\Shell\\shell.c");
        g_reportLine = 5532;
        Game_Report(1, DR_STR(g_strBriefingUnknownSide, "Unknown SIDE"));
    }

    return 0;
}
