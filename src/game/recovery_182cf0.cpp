// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x182cf0, 0x182d91) (161 bytes).
// Queue symbol: provisional_sub_182cf0. Descriptive semantic name, original spelling unknown.

#include <stdlib.h>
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

extern "C" ArchiveNode *__fastcall Archive_InsertNode(
    ArchiveNode *root, ArchiveNode *node, const char *tag) {
    if (!root) {
        return node;
    }

    int len = (int)strlen(tag);
    ArchiveNode *cur = root;
    for (int i = 2; i < len; i += 2) {
        char pair[3];
        pair[0] = tag[i];
        pair[1] = tag[i + 1];
        pair[2] = '\0';
        int branchIndex = atoi(pair);
        if (i >= len - 2) {
            cur->branches[branchIndex] = node;
            node->parent = cur;
            break;
        }
        cur = cur->branches[branchIndex];
    }

    return root;
}
