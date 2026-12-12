#include "state_views.h"
#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x181100, 0x181405) (773 bytes;
// switch jump table at [0x181408, 0x181494)).
// Queue symbol: @Shell_StoryDialogProc@24.
// Semantic name: Shell_StoryDialogProc.

#include "retail_strings.h"

struct ShellStoryWindow {
#ifdef DR_PORT_LP64
    unsigned char pad00[0x88];
#else
    unsigned char pad00[0x60];
#endif
    int nextScreen;
};

extern "C" {
// RVA 0x040dd0 (@TextTable_Lookup@16)
int __fastcall provisional_sub_40dd0(
    const char *key, char *outBuffer, int maxLength, int flags);

// RVA 0x178fd0 (@Shell_ReadBriefing@4)
void __fastcall Shell_ReadBriefing(const char *scenarioName);

// RVA 0x179170 (@Shell_WrapBriefingLine@20; legacy @provisional_sub_179170@20)
const char *__fastcall Shell_WrapBriefingLine(
    char *outLine, const char *text, int flags, int maxWidth, int maxLength);

// RVA 0x179540 (@Shell_BaseWindowProc@24)
int __fastcall Shell_BaseWindowProc(
    void *window, unsigned long msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);

// RVA 0x179940 (@Shell_SelectMission@8)
void __fastcall Shell_SelectMission(int missionIndex, int factionId);

// RVA 0x179e80 (@Redwin_CreatePositionedGraphicButton@48)
void *__fastcall Redwin_CreatePositionedGraphicButton(
    void *parent,
    int x,
    int style,
    int y,
    int width,
    int controlId,
    const char *label,
    int labelX,
    int labelY,
    const char *graphicName,
    int graphicX,
    int graphicY);

// RVA 0x17a1c0 (@Shell_CreateNavigationButtons@20)
void __fastcall Shell_CreateNavigationButtons(
    void *parentWindow,
    const char *topLabelKey,
    const char *bottomLabelKey,
    const char *leftLabelKey,
    const char *rightLabelKey);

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

extern char *g_shellTextCursor;            // RVA 0x20c210 (_g_shellTextCursor)
extern void *g_storyBriefingScrollBox;     // RVA 0x310d28 (unbound)
extern char g_briefingText[];              // RVA 0x311668 (_g_briefingText)
extern char g_shellTextBufferA[];          // RVA 0x312a18 (_g_shellTextBufferA)
extern void *g_storyTitleTextControl;      // RVA 0x312c50 (unbound)
extern char g_shellTextBufferB[];          // RVA 0x312dc0 (_g_shellTextBufferB)
extern int g_singleByteText;               // RVA 0x32bfe0 (_g_singleByteText)
extern int g_hasExpansionCd;               // RVA 0x34d6f8 (_g_hasExpansionCd)
extern char g_scenarioBaseName[];          // RVA 0x34e718 (_g_scenarioBaseName)

extern const char g_strLogoFreedomGuard[]; // RVA 0x20e180 ("s_logofg")
extern const char g_strSsFreedomGuard[];   // RVA 0x20e18c ("SS_FREEDOM_GUARD")
extern const char g_strLogoImperium[];     // RVA 0x20e1a0 ("s_logoim")
extern const char g_strSsImperium[];       // RVA 0x20e1ac ("SS_IMPERIUM")
extern const char g_strStorySsArchive[];   // RVA 0x20e1b8 ("SS_ARCHIVE")
extern const char g_strSsOptions[];        // RVA 0x20e1c4 ("SS_OPTIONS")
extern const char g_strSsMainInterface[];  // RVA 0x20e1d0 ("SS_MAIN_INTERFACE")
}

static inline char *Shell_LookupStoryText(const char *labelKey) {
    g_shellTextCursor = (g_shellTextCursor == g_shellTextBufferA)
        ? g_shellTextBufferB
        : g_shellTextBufferA;
    g_shellTextCursor[0] = '\0';
    provisional_sub_40dd0(labelKey, g_shellTextCursor, 255, 1);
    return g_shellTextCursor;
}

static inline const char *Shell_FindStoryBriefingSection(const char *text, char sectionTag) {
    unsigned char ch;
    for (;;) {
        ch = (unsigned char)*text++;
        if (!g_singleByteText) {
            if (ch > 0x7f && (ch < 0xa0 || ch > 0xdf)) {
                text++;
            }
        }
        if (ch == '\\') {
            ch = (unsigned char)*text++;
            if ((char)ch == sectionTag) {
                return text;
            }
        }
        if (ch == 0) {
            return 0;
        }
    }
}

extern "C" int __fastcall Shell_StoryDialogProc(
    ShellStoryWindow *window,
    unsigned long msg,
    dr_iptr p1,
    dr_iptr p2,
    dr_iptr p3,
    dr_iptr p4) {
    switch (msg & 0xffffu) {
    case 1: {
        int titleY = g_singleByteText ? 0x6d : 0x75;
        g_storyTitleTextControl = RedWin_CreateControl(
            0x54455854,
            window,
            0x20,
            0x140,
            titleY,
            0,
            0x1e,
            (dr_iptr)g_shellMissionName,
            6,
            0,
            0);

        char *fgLabel = Shell_LookupStoryText(
            DR_STR(g_strSsFreedomGuard, "SS_FREEDOM_GUARD"));
        Redwin_CreatePositionedGraphicButton(
            window,
            0x46,
            0,
            0x8c,
            0x6e,
            0xdb,
            fgLabel,
            0x14,
            0x5a,
            DR_STR(g_strLogoFreedomGuard, "s_logofg"),
            0x70,
            0);

        char *imLabel = Shell_LookupStoryText(
            DR_STR(g_strSsImperium, "SS_IMPERIUM"));
        Redwin_CreatePositionedGraphicButton(
            window,
            0x1b8,
            0,
            0x8c,
            0x6e,
            0xdc,
            imLabel,
            0x28,
            0x5a,
            DR_STR(g_strLogoImperium, "s_logoim"),
            0x1e2,
            0);

        void *scrollBox = RedWin_CreateControl(
            0x53424f58,
            window,
            0,
            0x6e,
            0x99,
            0x1ae,
            0x106,
            0,
            0,
            0,
            0);
        g_storyBriefingScrollBox = scrollBox;

        if (!g_singleByteText && !g_hasExpansionCd) {
            Shell_ReadBriefing(g_scenarioBaseName);
            const char *section = Shell_FindStoryBriefingSection(g_briefingText, '0');
            if (!section) {
                section = g_briefingText;
            }
            Shell_PopulateTextBox(section, scrollBox, 0, 0x19b);
        } else {
            char lineBuf[256];
            Shell_ReadBriefing(g_scenarioBaseName);
            const char *section = Shell_FindStoryBriefingSection(g_briefingText, '0');
            if (!section) {
                section = g_briefingText;
            }
            if (section) {
                for (;;) {
                    lineBuf[0] = '\0';
                    section = Shell_WrapBriefingLine(lineBuf, section, 0, 0x19b, 255);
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

        Shell_CreateNavigationButtons(
            window,
            0,
            DR_STR(g_strSsMainInterface, "SS_MAIN_INTERFACE"),
            DR_STR(g_strSsOptions, "SS_OPTIONS"),
            DR_STR(g_strStorySsArchive, "SS_ARCHIVE"));
        return 0;
    }

    case 0x30:
        switch (p1) {
        case 0x65:
            window->nextScreen = 0x19;
            return 0;
        case 0x66:
            window->nextScreen = 0x1a;
            return 0;
        case 0x67:
            window->nextScreen = 0x1b;
            return 0;
        case 0xdb:
        case 0xdc:
            Shell_SelectMission(-1, p1);
            window->nextScreen = 0x20;
            return 0;
        default:
            break;
        }
        break;

    default:
        break;
    }

    return Shell_BaseWindowProc(window, msg, p1, p2, p3, p4);
}
