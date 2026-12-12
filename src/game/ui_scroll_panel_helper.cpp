// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x182c00, 0x182ce7) (231 bytes).
// Queue symbol: @sub_182c00@12. Descriptive semantic name, original spelling unknown.

#include <string.h>

struct ArchiveNode {
    unsigned char type;
    unsigned char pad01[3];
    char *menuItems[32];
    long textOffset;
    long textLength;
    char *text;
    int branchCount;
    ArchiveNode *branches[32];
    ArchiveNode *parent;
};

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
}

extern "C" ArchiveNode *__fastcall Archive_CreateTextNode(
    long textOffset, long textLength, const char *text) {
    ArchiveNode *node = (ArchiveNode *)Game_Allocate(sizeof(ArchiveNode));
    if (!node) {
        return 0;
    }

    for (int i = 0; i < 32; i++) {
        node->branches[i] = 0;
        node->menuItems[i] = 0;
    }

    node->branchCount = 1;
    node->type = 1;
    node->textOffset = textOffset;
    node->textLength = textLength;

    node->text = (char *)Game_Allocate(strlen(text) + 5);
    strcpy(node->text, text);

    int len = (int)strlen(node->text);
    node->text[len++] = '\0';
    node->text[len++] = '\0';
    node->text[len++] = '\0';
    node->text[len] = '\0';

    node->parent = 0;
    return node;
}
