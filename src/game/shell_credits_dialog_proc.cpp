#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x184120, 0x1845b0) (1168 bytes;
// body [0x184120, 0x184566), 2-byte alignment pad at [0x184566, 0x184568),
// switch jump table at [0x184568, 0x184580) and index table at [0x184580, 0x1845b0)).
// Queue symbol: @Shell_CreditsDialogProc@24.
// Semantic name: Shell_CreditsDialogProc.

#include "graph_draw.h"
#include "retail_strings.h"

struct RedwinPixelChunk {
    unsigned char header[12];
    unsigned short width;   // +0x0c
    unsigned short height;  // +0x0e
};

struct ShellCreditsSoundRecord;

extern "C" {
// RVA 0x033290 (@Sound_StopState@4)
void __fastcall Sound_StopState(ShellCreditsSoundRecord *record);

// RVA 0x033a00 (@Sound_PlayRecord@8)
int __fastcall Sound_PlayRecord(ShellCreditsSoundRecord *record, int flags);

// RVA 0x040dd0 (@TextTable_Lookup@16)
int __fastcall provisional_sub_40dd0(
    const char *key, char *outBuffer, int maxLength, int flags);

// RVA 0x179540 (@Shell_BaseWindowProc@24)
int __fastcall Shell_BaseWindowProc(
    void *window, unsigned int msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);

// RVA 0x183e10 (@Shell_DrawCredits@8)
int __fastcall Shell_DrawCredits(const GraphClipRect *clip, int startY);

// RVA 0x188f80 (@Redwin_SendMessage@24)
int __fastcall Redwin_SendMessage(
    void *window, unsigned int msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);

// RVA 0x189410 (@Redwin_ButtonControlProc@24)
int __fastcall Redwin_ButtonControlProc(
    void *controlInstance, unsigned int msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);

// RVA 0x18ae70 (@RedWin_CreateControl@44)
void *__fastcall RedWin_CreateControl(
    unsigned int classTag, void *parent, int style,
    int x, int y, int w, int h,
    dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);

// RVA 0x18c360 (@Redwin_FindChunk@8)
RedwinPixelChunk *__fastcall Redwin_FindChunk(void *resource, unsigned long chunkTag);

// Existing bound globals (reused from config/bindings.json without duplicate-RVA aliases)
extern int data_20c144;                        // RVA 0x20c144 (initial 0: previous-menu button X)
extern int data_20c148;                        // RVA 0x20c148 (initial 415: previous-menu button Y)
extern int data_20c14c;                        // RVA 0x20c14c (initial 123: slow-scroll button X)
extern int data_20c150;                        // RVA 0x20c150 (initial 363: slow-scroll button Y)
extern int data_20c154;                        // RVA 0x20c154 (initial 430: fast-scroll button X)
extern int data_20c158;                        // RVA 0x20c158 (initial 370: fast-scroll button Y)
extern int data_20c15c;                        // RVA 0x20c15c (initial 60: arrow button width)
extern int data_20c160;                        // RVA 0x20c160 (initial 40: arrow button height)
extern int data_20c16c;                        // RVA 0x20c16c (initial 30: max abs scroll speed)

// Credits dialog state (also declared in include/shell.h)
extern int g_shellCreditsTotalHeight;      // RVA 0x20c788 (.data, initial -1)
GraphClipRect g_shellCreditsClipRect = {}; // RVA 0x30ff98 (.bss, 16 B)
extern int g_shellCreditsScrollSpeed;      // RVA 0x310840 (.bss)
extern void *g_shellCreditsFastBtn;        // RVA 0x310d20 (.bss)
extern int g_shellCreditsScrollY;          // RVA 0x310d5c (.bss)
extern void *g_shellCreditsPrevMenuCtrl;   // RVA 0x310fdc (.bss)
extern int g_shellCreditsDelayTicks;       // RVA 0x310fe0 (.bss)
extern void *g_shellCreditsTitleCtrl;      // RVA 0x312b28 (.bss)
extern void *g_shellCreditsSlowBtn;        // RVA 0x312c78 (.bss)
extern char *g_shellTextCursor;                // RVA 0x20c210 (_g_shellTextCursor)
extern void *g_shellArrowRight;                // RVA 0x20c6f8 (_g_shellArrowRight)
extern void *g_shellArrowLeft;                 // RVA 0x20c6fc (_g_shellArrowLeft)
extern char g_shellTextBufferA[];              // RVA 0x312a18 (_g_shellTextBufferA)
extern ShellCreditsSoundRecord g_shellCreditsSound; // RVA 0x312da0 (_g_shellCreditsSound)
extern char g_shellTextBufferB[];              // RVA 0x312dc0 (_g_shellTextBufferB)

// Existing bound localization string keys
extern const char g_strShellCredits[];             // RVA 0x20e674 ("SS_CREDITS")
extern const char g_strShellCreditsPreviousMenu[]; // RVA 0x20e680 ("SS_PREVIOUS_MENU")
}

static inline char *Shell_LookupText(const char *labelKey) {
    g_shellTextCursor = (g_shellTextCursor == g_shellTextBufferA)
        ? g_shellTextBufferB
        : g_shellTextBufferA;
    g_shellTextCursor[0] = '\0';
    provisional_sub_40dd0(labelKey, g_shellTextCursor, 255, 1);
    return g_shellTextCursor;
}

static inline void *Shell_CreateMainTextButtonInline(
    void *parent, int x, int y, int w, int h, int buttonId, const char *label) {
    void *button = RedWin_CreateControl(
        0x4254544e, parent, 0, x, y, w, h, buttonId, 0, 0, 0);
    if (button != 0) {
        button = RedWin_CreateControl(
            0x54455854, button, 0xa3, 0, 0, w, h, (dr_iptr)label, 10, 11, 12);
    }
    return button;
}

extern "C" int __fastcall Shell_CreditsDialogProc(
    void *window,
    unsigned int msg,
    dr_iptr p1,
    dr_iptr p2,
    dr_iptr p3,
    dr_iptr p4) {
    switch (msg & 0xffff) {
    case 1: {
        g_shellCreditsTitleCtrl = RedWin_CreateControl(
            0x54455854, window, 0x20, 0x140, 0, 0, 0x1e,
            (dr_iptr)Shell_LookupText(DR_STR(g_strShellCredits, "SS_CREDITS")),
            0xd, 0, 0);

        g_shellCreditsPrevMenuCtrl = Shell_CreateMainTextButtonInline(
            window, data_20c144, data_20c148, 0xa0, 0x1e, 3,
            Shell_LookupText(DR_STR(g_strShellCreditsPreviousMenu, "SS_PREVIOUS_MENU")));

        g_shellCreditsScrollSpeed = 1;

        RedwinPixelChunk *chunk = Redwin_FindChunk(g_shellArrowRight, 0x5049584c);
        if (chunk != 0) {
            g_shellCreditsFastBtn = RedWin_CreateControl(
                0x4254544e, window, 0,
                data_20c154, data_20c158, data_20c15c, data_20c160,
                0x68, 0, 0, 0);
            Redwin_SendMessage(g_shellCreditsFastBtn, 0x11, (dr_iptr)chunk, -1, -1, 0);
            Redwin_SendMessage(
                g_shellCreditsFastBtn, 0x12,
                data_20c154, data_20c158, chunk->width, chunk->height);
        }

        chunk = Redwin_FindChunk(g_shellArrowLeft, 0x5049584c);
        if (chunk != 0) {
            g_shellCreditsSlowBtn = RedWin_CreateControl(
                0x4254544e, window, 0,
                data_20c14c, data_20c150, data_20c15c, data_20c160,
                0x69, 0, 0, 0);
            Redwin_SendMessage(g_shellCreditsSlowBtn, 0x11, (dr_iptr)chunk, -1, -1, 0);
            Redwin_SendMessage(
                g_shellCreditsSlowBtn, 0x12,
                data_20c14c, data_20c150, chunk->width, chunk->height);
        }

        Sound_PlayRecord(&g_shellCreditsSound, -1);
        g_shellCreditsClipRect.x = 0x64;
        g_shellCreditsClipRect.width = 0x1d6;
        g_shellCreditsScrollY = 0x6e;
        g_shellCreditsClipRect.y = 0x6e;
        g_shellCreditsClipRect.height = 0xe6;
        g_shellCreditsDelayTicks = 0x4b;
        return 0;
    }

    case 2:
        Sound_StopState(&g_shellCreditsSound);
        return Shell_BaseWindowProc(window, msg, p1, p2, p3, p4);

    case 3:
        if (g_shellCreditsDelayTicks > 0) {
            g_shellCreditsDelayTicks--;
        } else {
            g_shellCreditsScrollY -= g_shellCreditsScrollSpeed;
            if (g_shellCreditsTotalHeight > -1) {
                if (g_shellCreditsScrollY < -g_shellCreditsTotalHeight) {
                    g_shellCreditsScrollY = 0x15e;
                } else if (g_shellCreditsScrollY > 0x15e) {
                    g_shellCreditsScrollY = 1 - g_shellCreditsTotalHeight;
                }
            }
        }
        Redwin_ButtonControlProc(g_shellCreditsPrevMenuCtrl, msg, p1, p2, p3, p4);
        Redwin_ButtonControlProc(g_shellCreditsFastBtn, msg, p1, p2, p3, p4);
        Redwin_ButtonControlProc(g_shellCreditsSlowBtn, msg, p1, p2, p3, p4);
        return 0;

    case 16:
        Shell_BaseWindowProc(window, msg, p1, p2, p3, p4);
        g_shellCreditsTotalHeight = Shell_DrawCredits(
            &g_shellCreditsClipRect, g_shellCreditsScrollY);
        return 0;

    case 48:
        switch (p1) {
        case 0x68:
            if (g_shellCreditsDelayTicks > 0) {
                g_shellCreditsDelayTicks = 0;
                return 0;
            }
            if (data_20c16c > g_shellCreditsScrollSpeed) {
                g_shellCreditsScrollSpeed++;
            }
            return 0;
        case 0x69:
            if (g_shellCreditsScrollSpeed > -data_20c16c) {
                g_shellCreditsScrollSpeed--;
            }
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
