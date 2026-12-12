// Target: GOG 2.1.0.46 DKREIGN.EXE (decoded sha256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// Source unit: D:\Dev\Projects\DarkReign\IfTactics\TiDesktop.cpp
// RVA: 0x1ac310 (210 bytes, [0x1ac310, 0x1ac3e2))
// Semantic symbol: TiDesktop::DumpTree (?DumpTree@TiDesktop@@UAEXPAUTiWindow@@H@Z)
// Provisional queue symbol: provisional_sub_1ac310

#include "retail_strings.h"

extern "C" {
extern const char *g_reportFile;              // 0x327608
extern int g_reportLine;                      // 0x32772c
extern const char g_tiDesktopDumpTreeHeaderFile[]; // 0x213040
extern const char g_tiDesktopTreeHeader[];    // 0x213074
extern const char g_tiDesktopDumpTreeNodeFile[];   // 0x213084
extern const char g_tiDesktopTreeIndentEmpty[];    // 0x2130b8
extern const char g_tiDesktopTreeNodeFormat[];     // 0x2130bc
void __cdecl Game_Report(int level, const char *fmt, ...); // 0x61c90
}

struct TiWindow {
    void *vtable;           // +0x00
    TiWindow *nextSibling;  // +0x04
    TiWindow *firstChild;   // +0x08
    unsigned char pad0C[0x18];
    unsigned int flags;     // +0x24 (0x2000 = visible)
    unsigned char pad28[0x04];
    const char *name;       // +0x2c
};

struct TiDesktop {
    virtual void Slot0();
    virtual void DumpTree(TiWindow *node, int depth);

    TiWindow *firstChild;   // +0x04
};

void TiDesktop::DumpTree(TiWindow *node, int depth) {
    if (!node) {
        node = this->firstChild;
        g_reportFile = DR_STR(
            g_tiDesktopDumpTreeHeaderFile,
            "D:\\Dev\\Projects\\DarkReign\\IfTactics\\TiDesktop.cpp");
        g_reportLine = 267;
        Game_Report(4, DR_STR(g_tiDesktopTreeHeader, "Desktop Tree:"));
    }

    while (node) {
        g_reportFile = DR_STR(
            g_tiDesktopDumpTreeNodeFile,
            "D:\\Dev\\Projects\\DarkReign\\IfTactics\\TiDesktop.cpp");
        g_reportLine = 274;
        Game_Report(
            4,
            DR_STR(g_tiDesktopTreeNodeFormat, "%*s%c\xc4 %-*s %c\n"),
            depth * 3,
            DR_STR(g_tiDesktopTreeIndentEmpty, ""),
            (char)(node->nextSibling ? '\xc3' : '\xc0'),
            (10 - depth) * 3,
            node->name,
            (char)((node->flags & 0x2000) ? 'V' : ' '));
        if (node->firstChild) {
            DumpTree(node->firstChild, depth + 1);
        }
        node = node->nextSibling;
    }
}
