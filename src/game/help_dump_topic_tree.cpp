// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x182a70, 0x182b7f) (271 bytes).
// Queue symbol: provisional_sub_182a70. Descriptive name, original spelling unknown.

#include <stdio.h>
#include "retail_strings.h"

struct HelpTopicNode {
    unsigned char type;
    unsigned char pad01[3];
    char *menuItems[32];
    long textOffset;
    long textLength;
    char *text;
    int branchCount;
    HelpTopicNode *branches[32];
    HelpTopicNode *parent;
};

extern "C" {
extern const char g_helpDumpTextNodeFormat[];     // RVA 0x20e410
extern const char g_helpDumpTextBodyFormat[];     // RVA 0x20e438
extern const char g_helpDumpMenuNodeFormat[];     // RVA 0x20e444
extern const char g_helpDumpMenuItemFormat[];     // RVA 0x20e460
extern const char g_helpDumpUnknownLevelFormat[]; // RVA 0x20e474
extern const char g_helpDumpFollowBranchFormat[]; // RVA 0x20e488
}

extern "C" void __fastcall Help_DumpTopicTree(
    HelpTopicNode *node, FILE *stream, int level) {
    if (!node) {
        return;
    }

    switch (node->type) {
    case 1:
        fprintf(
            stream,
            DR_STR(g_helpDumpTextNodeFormat, "Level: %d, BranchCnt: %d, TextOff: %ld\n"),
            level,
            node->branchCount,
            node->textOffset);
        fprintf(
            stream,
            DR_STR(g_helpDumpTextBodyFormat, "Text: %s\n"),
            node->text);
        break;

    case 2: {
        fprintf(
            stream,
            DR_STR(g_helpDumpMenuNodeFormat, "Level: %d, BranchCnt: %d\n"),
            level,
            node->branchCount);
        for (int i = 0; i < node->branchCount; i++) {
            fprintf(
                stream,
                DR_STR(g_helpDumpMenuItemFormat, "MenuItemText: %s\n"),
                node->menuItems[i]);
        }
        break;
    }

    default:
        fprintf(
            stream,
            DR_STR(g_helpDumpUnknownLevelFormat, "UNKNOWN Level %d\n"),
            level);
        break;
    }

    for (int i = 0; i < node->branchCount; i++) {
        fprintf(
            stream,
            DR_STR(g_helpDumpFollowBranchFormat, "Following Branch: %d\n"),
            i);
        Help_DumpTopicTree(node->branches[i], stream, level + 1);
    }
}
