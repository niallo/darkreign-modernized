#include "state_views.h"
// LP64 override for src/shell_1834d0.cpp (Shell_DisplayArchiveNode, RVA 0x1834d0).
// Widens RedWin_CreateControl p1..p4 to dr_iptr so 64-bit label pointers are not truncated.

#include "dr_types.h"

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

extern "C" {
int __fastcall Redwin_SendMessage(
    void *window, unsigned int msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);

void *__fastcall RedWin_CreateControl(
    unsigned int classTag, void *parent, int style,
    int x, int y, int w, int h,
    dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);

void __fastcall Shell_PopulateTextBox(
    const char *text, void *scrollBox, int unusedFlags, int maxWidth);

extern ShellArchiveNode *g_shellResourceRoot;
extern int g_shellArchiveTextBoxX;
extern int g_shellArchiveTextBoxY;
extern int g_shellArchiveTextBoxWidth;
extern int g_shellArchiveTextBoxHeight;
extern void *g_shellArchiveControls[20];
extern void *g_shellArchiveScrollBox;
}

extern "C" ShellArchiveNode *__fastcall Shell_DisplayArchiveNode(
    void *parentWindow, ShellArchiveNode *node) {
    if (!node) {
        return node;
    }

    switch (node->type) {
    case 1: {
        for (int i = 0; i < 20; i++) {
            if (g_shellArchiveControls[i]) {
                Redwin_SendMessage(g_shellArchiveControls[i], 2, 0, 0, 0, 0);
                g_shellArchiveControls[i] = 0;
            }
        }
        void *scrollBox = RedWin_CreateControl(
            0x53424f58,
            parentWindow,
            0,
            g_shellArchiveTextBoxX,
            g_shellArchiveTextBoxY,
            g_shellArchiveTextBoxWidth,
            g_shellArchiveTextBoxHeight,
            0,
            0,
            0,
            0);
        g_shellArchiveScrollBox = scrollBox;
        g_shellArchiveControls[0] = scrollBox;
        Shell_PopulateTextBox(node->text, scrollBox, 0, 400);
        break;
    }

    case 2: {
        int visibleCount;
        if (g_shellResourceRoot &&
            g_shellResourceRoot->itemCount &&
            g_shellResourceRoot->children[g_shellResourceRoot->itemCount - 1] == node) {
            visibleCount = g_shellMaxUnlockedMissionId - 0xcb;
            if (visibleCount > node->itemCount) {
                visibleCount = node->itemCount;
            }
            if (visibleCount == 0) {
                return node->parent;
            }
        } else {
            visibleCount = node->itemCount;
        }

        for (int j = 0; j < 20; j++) {
            if (g_shellArchiveControls[j]) {
                Redwin_SendMessage(g_shellArchiveControls[j], 2, 0, 0, 0, 0);
                g_shellArchiveControls[j] = 0;
            }
        }

        for (int i = 0; i < visibleCount; i++) {
            char *label = node->menuItems[i];
            void *button = RedWin_CreateControl(
                0x4254544e,
                parentWindow,
                0,
                220,
                215 - (visibleCount * 20) / 2 + i * 20,
                200,
                20,
                i + 40,
                0,
                0,
                0);
            if (button) {
                RedWin_CreateControl(
                    0x54455854,
                    button,
                    0xa3,
                    0,
                    0,
                    200,
                    20,
                    (dr_iptr)label,
                    2,
                    3,
                    4);
            }
            g_shellArchiveControls[i] = button;
        }
        break;
    }
    }

    return node;
}
