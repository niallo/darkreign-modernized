#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1836e0, 0x1838ff) (543 bytes;
// jump table at [0x183900, 0x183951)).
// Queue symbol: provisional_sub_1836f0 (queue entry started 16 bytes late at 0x1836f0,
// 527 B; real function entry is 0x1836e0, referenced by push 0x5836e0 at 0x587e1e).
// Semantic name: Shell_ArchiveDialogProc.

#include <string.h>
#include "retail_strings.h"

struct ShellArchiveNode {
    unsigned char type;
    unsigned char pad01[3];
    char *menuItems[32];
    long textStartPos;
    long textLength;
    char *text;
    int itemCount;
    ShellArchiveNode *children[32];
    ShellArchiveNode *parent;
};

struct ShellArchiveWindow {
#ifdef DR_PORT_LP64
    unsigned char pad00[0x88];
#else
    unsigned char pad00[0x60];
#endif
    int nextScreen;
};

extern "C" {
// RVA 0x40dd0 (@TextTable_Lookup@16)
int __fastcall provisional_sub_40dd0(const char *key, char *outBuffer, int maxLength, int flags);

// RVA 0x179540 (@Shell_BaseWindowProc@24)
int __fastcall Shell_BaseWindowProc(
    void *window, unsigned long msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);

// RVA 0x17a1c0 (@Shell_CreateNavigationButtons@20)
void __fastcall Shell_CreateNavigationButtons(
    void *parentWindow,
    const char *topLabelKey,
    const char *bottomLabelKey,
    const char *leftLabelKey,
    const char *rightLabelKey);

// RVA 0x1834d0 (@Shell_DisplayArchiveNode@8)
ShellArchiveNode *__fastcall Shell_DisplayArchiveNode(
    void *parentWindow, ShellArchiveNode *node);

// RVA 0x18ae70 (@RedWin_CreateControl@44)
void *__fastcall RedWin_CreateControl(
    unsigned int classTag, void *parent, int style,
    int x, int y, int w, int h,
    dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);

extern int data_20c1b0;             // RVA 0x20c1b0 (legacy _data_20c1b0)
extern int data_20c1b4;             // RVA 0x20c1b4 (legacy _data_20c1b4)
extern int data_20c1b8;         // RVA 0x20c1b8 (legacy _data_20c1b8)
extern int data_20c1bc;        // RVA 0x20c1bc (legacy _data_20c1bc)
extern char *g_shellTextCursor;                 // RVA 0x20c210 (_g_shellTextCursor)
ShellArchiveNode *g_shellResourceRoot = {};   // RVA 0x20c774 (_g_shellResourceRoot)
extern const char g_strSsArchive[];             // RVA 0x20e4d0 ("SS_ARCHIVE")
extern const char g_strSsBack[];                // RVA 0x20e4dc ("SS_BACK")
extern const char g_strSsArchiveUp[];           // RVA 0x20e4e4 ("SS_ARCHIVE_UP")
ShellArchiveNode *g_shellArchiveCurrentNode = {}; // RVA 0x3107ec
extern void *g_shellArchiveControls[20];        // RVA 0x311008 (_g_shellArchiveControls)
extern char g_shellTextBufferA[];               // RVA 0x312a18 (_g_shellTextBufferA)
extern char g_shellTextBufferB[];               // RVA 0x312dc0 (_g_shellTextBufferB)
}

static inline char *Shell_LookupArchiveText(const char *labelKey) {
    g_shellTextCursor = (g_shellTextCursor == g_shellTextBufferA)
        ? g_shellTextBufferB
        : g_shellTextBufferA;
    g_shellTextCursor[0] = '\0';
    provisional_sub_40dd0(labelKey, g_shellTextCursor, 255, 1);
    return g_shellTextCursor;
}

extern "C" int __fastcall Shell_ArchiveDialogProc(
    ShellArchiveWindow *window,
    unsigned long msg,
    dr_iptr p1,
    dr_iptr p2,
    dr_iptr p3,
    dr_iptr p4) {
    switch (msg & 0xffffu) {
    case 1: {
        char *titleText = Shell_LookupArchiveText(DR_STR(g_strSsArchive, "SS_ARCHIVE"));
        RedWin_CreateControl(
            0x54455854, window, 0x20, 0x140, 0xf, 0, 0x1e, (dr_iptr)titleText, 5, 0, 0);
        Shell_CreateNavigationButtons(window, 0, 0, DR_STR(g_strSsBack, "SS_BACK"), 0);

        char *upText = Shell_LookupArchiveText(DR_STR(g_strSsArchiveUp, "SS_ARCHIVE_UP"));
        int upHeight = data_20c1bc;
        int upWidth = data_20c1b8;
        void *upButton = RedWin_CreateControl(
            0x4254544e,
            window,
            0,
            data_20c1b0,
            data_20c1b4,
            upWidth,
            upHeight,
            0x26,
            0,
            0,
            0);
        if (upButton) {
            RedWin_CreateControl(
                0x54455854,
                upButton,
                0xa3,
                0,
                0,
                upWidth,
                upHeight,
                (dr_iptr)upText,
                0xa,
                0xb,
                0xc);
        }

        if (g_shellResourceRoot) {
            memset(g_shellArchiveControls, 0, sizeof(g_shellArchiveControls));
            g_shellArchiveCurrentNode = g_shellResourceRoot;
            g_shellArchiveCurrentNode = Shell_DisplayArchiveNode(
                window, g_shellArchiveCurrentNode);
        } else {
            g_shellArchiveCurrentNode = 0;
        }
        return 0;
    }

    case 0x30:
        switch (p1) {
        case 0x26:
            if (g_shellArchiveCurrentNode) {
                if (g_shellArchiveCurrentNode->parent) {
                    g_shellArchiveCurrentNode = g_shellArchiveCurrentNode->parent;
                }
                g_shellArchiveCurrentNode = Shell_DisplayArchiveNode(
                    window, g_shellArchiveCurrentNode);
            }
            return 0;

        case 0x28:
        case 0x29:
        case 0x2a:
        case 0x2b:
        case 0x2c:
        case 0x2d:
        case 0x2e:
        case 0x2f:
        case 0x30:
        case 0x31:
        case 0x32:
        case 0x33:
        case 0x34:
        case 0x35:
        case 0x36:
        case 0x37:
            if (g_shellArchiveCurrentNode) {
                g_shellArchiveCurrentNode = g_shellArchiveCurrentNode->children[p1 - 40];
                g_shellArchiveCurrentNode = Shell_DisplayArchiveNode(
                    window, g_shellArchiveCurrentNode);
            }
            return 0;

        case 0x66:
            window->nextScreen = 9;
            return 0;
        }
        break;
    }

    return Shell_BaseWindowProc(window, msg, p1, p2, p3, p4);
}
