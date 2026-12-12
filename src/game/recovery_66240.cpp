// Retail RVA: 0x66240 (17 B, [0x66240, 0x66251))
// Profile: vc42-squad
// Binding: @NextBlock@0

struct BlockNode {
    int reserved[3];
    BlockNode *next;
};

extern "C" {
BlockNode *g_currentBlock = {};

BlockNode * __fastcall NextBlock(void) {
    BlockNode *next = g_currentBlock->next;
    g_currentBlock = next;
    return next;
}
}
