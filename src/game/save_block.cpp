// Compile the existing Saveblk TU and its reconstructed ID assignment together.
#include "save_tree_node.h"
#include "game_report.h"

extern "C" {
extern SaveBlock *g_saveTreeHead, *g_saveTreeNil;
extern int g_saveTreeDepth, g_saveTreeMaxDepth;
extern unsigned g_saveWord2356e0;
}

extern "C" {
char retail_source_path_001e32cc[] = "D:\\Dev\\Projects\\DarkReign\\Saveblk.c";
char retail_source_path_001e3300[] = "D:\\Dev\\Projects\\DarkReign\\Saveblk.c";
char g_saveAssignIdsMessage[] = "- assigning ids";
char g_saveAssignedDepthFormat[] = "- depth = %u";
}

extern "C" void __fastcall SaveBlock_AssignNodeIds(SaveTreeNode *node);

static inline void __fastcall SaveBlock_AssignNodeIdsInline(SaveTreeNode *node) {
    ++g_saveTreeDepth;
    if (g_saveTreeDepth > g_saveTreeMaxDepth)
        g_saveTreeMaxDepth = g_saveTreeDepth;
    if (node != reinterpret_cast<SaveTreeNode *>(g_saveTreeNil)) {
        SaveBlock_AssignNodeIds(node->left);
        node->id.number = g_saveWord2356e0;
        ++g_saveWord2356e0;
        node->id.type = node->tag;
        node->id.marker = 15;
        SaveBlock_AssignNodeIds(node->right);
    }
    --g_saveTreeDepth;
}

extern "C" void __fastcall SaveBlock_AssignIds() {
    g_saveTreeDepth = 0;
    g_saveTreeMaxDepth = 0;
    g_saveWord2356e0 = 2;
    g_reportFile = retail_source_path_001e32cc;
    g_reportLine = 792;
    Game_Report(128, g_saveAssignIdsMessage);
    SaveBlock_AssignNodeIdsInline(reinterpret_cast<SaveTreeNode *>(g_saveTreeHead));
    g_reportFile = retail_source_path_001e3300;
    g_reportLine = 794;
    Game_Report(128, g_saveAssignedDepthFormat, g_saveTreeMaxDepth);
}

#include "save_block.h"

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_saveBlockAllocateCondition[] = "n";
extern const char g_saveBlockAllocateFile[] = "D:\\Dev\\Projects\\DarkReign\\Saveblk.c";
}

extern "C" SaveBlock *__fastcall SaveBlock_Allocate() {
    SaveBlock *block = static_cast<SaveBlock *>(Game_Allocate(sizeof(SaveBlock)));
    if (!block)
        Game_Assert(133, g_saveBlockAllocateFile, g_saveBlockAllocateCondition);
    return block;
}

struct SaveBlockRegistry {
    unsigned descriptorBytes;
    unsigned allocatedBytes;
    unsigned fixedBytes;
    int count;
    int fixedCount;
    unsigned unknown14;
    SaveBlock *allocatedHead, *allocatedTail;
    SaveBlock *fixedHead, *fixedTail;
};

extern "C" {
SaveBlockRegistry g_saveBlockRegistry;
extern unsigned g_saveFlags;
void __fastcall SaveBlock_Index(SaveBlock *block);
extern const char g_saveBlockCountCondition[] = "sb.count<SAVE_MAX_IDS";
extern const char g_saveBlockCountFile[] = "D:\\Dev\\Projects\\DarkReign\\Saveblk.c";
}

extern "C" void __fastcall SaveBlock_AddStatic(SaveBlock *block) {
    if (g_saveBlockRegistry.fixedTail)
        g_saveBlockRegistry.fixedTail->next = block;
    g_saveBlockRegistry.fixedTail = block;
    block->next = 0;
    if (!g_saveBlockRegistry.fixedHead)
        g_saveBlockRegistry.fixedHead = block;
    ++g_saveBlockRegistry.fixedCount;
    ++g_saveBlockRegistry.count;
    if (!(g_saveFlags & 4))
        SaveBlock_Index(block);
    if (!(block->mode & 2))
        g_saveBlockRegistry.fixedBytes += block->size + 20;
    else
        g_saveBlockRegistry.fixedBytes += 16;
}

extern "C" void __fastcall SaveBlock_AddOwned(SaveBlock *block) {
    block->next = 0;
    if (g_saveBlockRegistry.allocatedTail)
        g_saveBlockRegistry.allocatedTail->next = block;
    g_saveBlockRegistry.allocatedTail = block;
    if (!g_saveBlockRegistry.allocatedHead)
        g_saveBlockRegistry.allocatedHead = block;
    ++g_saveBlockRegistry.count;
    if (!(g_saveFlags & 4))
        SaveBlock_Index(block);
    if (g_saveBlockRegistry.count >= 0x100000)
        Game_Assert(439, g_saveBlockCountFile, g_saveBlockCountCondition);
    g_saveBlockRegistry.allocatedBytes += block->size + 20;
    g_saveBlockRegistry.descriptorBytes += sizeof(SaveBlock);
}

// Provisional name: original function and class identity are unknown.
// GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x65f40,0x65fc4).
// ECX input and plain RET support one-argument fastcall; thiscall remains possible.
// Existing Saveblk source context above is preserved verbatim. SaveBlock's
// 20-bit size and 28-byte layout are pinned to the vc42-squad profile.
extern "C" {
void __fastcall SaveBlock_IndexById(SaveBlock *block);
extern const char provisional_condition_1e311c[] = "sb.count<SAVE_MAX_IDS";
extern const char provisional_path_1e3134[] = "D:\\Dev\\Projects\\DarkReign\\Saveblk.c";
}
extern "C" void __fastcall provisional_Saveblk_c_routine_at_0x65f40(SaveBlock *block) {
    block->next = 0;
    if (g_saveBlockRegistry.allocatedTail)
        g_saveBlockRegistry.allocatedTail->next = block;
    g_saveBlockRegistry.allocatedTail = block;
    if (!g_saveBlockRegistry.allocatedHead)
        g_saveBlockRegistry.allocatedHead = block;
    ++g_saveBlockRegistry.count;
    SaveBlock_IndexById(block);
    if (g_saveBlockRegistry.count >= 0x100000)
        Game_Assert(461, provisional_path_1e3134, provisional_condition_1e311c);
    g_saveBlockRegistry.allocatedBytes += block->size;
    g_saveBlockRegistry.descriptorBytes += sizeof(SaveBlock);
}

#include "save_block_tree.h"

// The two sentinel nodes retain the shared SaveBlock storage representation.
extern "C" {
extern unsigned g_saveWord2356e0;
extern unsigned g_saveWord235724;
extern SaveBlock *g_saveTreeNil;
extern SaveBlock *g_saveTreeHead;
extern const char g_saveNilCondition[] = "sb.rbz";
extern const char g_saveNilFile[] = "D:\\Dev\\Projects\\DarkReign\\Saveblk.c";
extern const char g_saveHeadCondition[] = "sb.rbhead";
extern const char g_saveHeadFile[] = "D:\\Dev\\Projects\\DarkReign\\Saveblk.c";
}

extern "C" void __fastcall SaveBlock_Init() {
    g_saveWord2356e0 = 2;
    g_saveWord235724 = 0x80002;
    g_saveBlockRegistry.allocatedHead = 0;
    g_saveBlockRegistry.allocatedTail = 0;
    g_saveBlockRegistry.fixedHead = 0;
    g_saveBlockRegistry.fixedTail = 0;
    g_saveBlockRegistry.count = 0;
    g_saveBlockRegistry.fixedCount = 0;
    g_saveBlockRegistry.descriptorBytes = 0;
    g_saveBlockRegistry.allocatedBytes = 0;
    g_saveBlockRegistry.fixedBytes = 0;
    g_saveBlockRegistry.unknown14 = 0;

    g_saveTreeNil = static_cast<SaveBlock *>(Game_Allocate(sizeof(SaveBlock)));
    if (!g_saveTreeNil)
        Game_Assert(87, g_saveNilFile, g_saveNilCondition);
    SaveBlock_Left(g_saveTreeNil) = g_saveTreeNil;
    SaveBlock_Right(g_saveTreeNil) = g_saveTreeNil;
    g_saveTreeNil->data = 0;
    g_saveTreeNil->unknownFlags = 0;
    SaveBlock_Handle(g_saveTreeNil).id = 0;
    SaveBlock_Handle(g_saveTreeNil).tag = 0x9a;
    SaveBlock_Handle(g_saveTreeNil).flags = 0xf;

    g_saveTreeHead = static_cast<SaveBlock *>(Game_Allocate(sizeof(SaveBlock)));
    if (!g_saveTreeHead)
        Game_Assert(98, g_saveHeadFile, g_saveHeadCondition);
    SaveBlock_Left(g_saveTreeHead) = g_saveTreeNil;
    SaveBlock_Right(g_saveTreeHead) = g_saveTreeNil;
    g_saveTreeHead->data = 0;
    g_saveTreeHead->unknownFlags = 0;
    SaveBlock_Handle(g_saveTreeHead).id = 0;
    SaveBlock_Handle(g_saveTreeHead).tag = 0x9a;
    SaveBlock_Handle(g_saveTreeHead).flags = 0xf;
}

#include "game_report.h"
#include "save_tree_node.h"

extern "C" {
int g_saveTreeDepth;
int g_saveTreeMaxDepth;
char retail_source_path_001e3334[] = "D:\\Dev\\Projects\\DarkReign\\Saveblk.c";
char retail_source_path_001e3384[] = "D:\\Dev\\Projects\\DarkReign\\Saveblk.c";
char retail_source_path_001e33c0[] = "D:\\Dev\\Projects\\DarkReign\\Saveblk.c";
char g_saveMemoryFormat[] = "- Memory: Blks: (%u) %u - Total Size: %u";
char g_saveCollisionFormat[] = "> Block Collisions: %u";
char g_saveDepthFormat[] = "- Depth Left: %u Right %u";
}

extern "C" void __fastcall SaveBlock_MeasureDepth(SaveTreeNode *node);

static inline void __fastcall SaveBlock_MeasureDepthInline(SaveTreeNode *node) {
    ++g_saveTreeDepth;
    if (g_saveTreeDepth > g_saveTreeMaxDepth)
        g_saveTreeMaxDepth = g_saveTreeDepth;
    if (node && node != reinterpret_cast<SaveTreeNode *>(g_saveTreeNil)) {
        SaveBlock_MeasureDepth(node->left);
        SaveBlock_MeasureDepth(reinterpret_cast<SaveTreeNode *>(SaveBlock_Right(reinterpret_cast<SaveBlock *>(node))));
    }
    --g_saveTreeDepth;
}

extern "C" void __fastcall SaveBlock_ReportStats() {
    g_reportFile = retail_source_path_001e3334;
    g_reportLine = 832;
    Game_Report(128, g_saveMemoryFormat, g_saveBlockRegistry.count,
                g_saveBlockRegistry.descriptorBytes,
                g_saveBlockRegistry.allocatedBytes + g_saveBlockRegistry.fixedBytes);
    if (g_saveBlockRegistry.unknown14) {
        g_reportFile = retail_source_path_001e3384;
        g_reportLine = 834;
        Game_Report(1, g_saveCollisionFormat, g_saveBlockRegistry.unknown14);
    }

    g_saveTreeMaxDepth = 0;
    g_saveTreeDepth = 0;
    SaveBlock_MeasureDepthInline(reinterpret_cast<SaveTreeNode *>(g_saveTreeHead)->right);
    int rightDepth = g_saveTreeMaxDepth;
    g_saveTreeMaxDepth = 0;
    g_saveTreeDepth = 0;
    SaveBlock_MeasureDepthInline(reinterpret_cast<SaveTreeNode *>(g_saveTreeHead)->left);

    g_reportFile = retail_source_path_001e33c0;
    g_reportLine = 845;
    Game_Report(128, g_saveDepthFormat, g_saveTreeMaxDepth, rightDepth);
}

// Provisional name. GOG 2.1.0.46 RVA 0x664c0 reads the allocated-byte
// counter before the fixed-byte counter and returns their 32-bit sum.
// No arguments are observed at either caller; original name is unknown.
extern "C" unsigned __fastcall SaveBlock_GetPayloadBytes() {
    return g_saveBlockRegistry.allocatedBytes + g_saveBlockRegistry.fixedBytes;
}
