// Saveblk.c shutdown routine.
// GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x65520, 0x65600) (224 bytes).
// Provisional binding: @provisional_SaveBlock_Shutdown_65520@0.

#include "save_block.h"
#include "game_report.h"
#include "retail_strings.h"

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
extern SaveBlockRegistry g_saveBlockRegistry; // RVA 0x2356e8
SaveBlock *g_saveTreeHead = {};             // RVA 0x235710
SaveBlock *g_saveTreeNil = {};              // RVA 0x235714
extern const char g_saveShutdownFile[];          // RVA 0x1e2ffc ("D:\\Dev\\Projects\\DarkReign\\Saveblk.c")
extern const char g_saveShutdownCountFormat[];   // RVA 0x1e3020 ("Node count not zero on shutdown (%d)")
void __fastcall Game_FreeSlot(void *slot);       // RVA 0x262e0 (@Game_FreeSlot@4)
}

extern "C" void __fastcall SaveBlock_Shutdown() {
    while (g_saveBlockRegistry.allocatedHead) {
        SaveBlock *node = g_saveBlockRegistry.allocatedHead;
        g_saveBlockRegistry.allocatedHead = g_saveBlockRegistry.allocatedHead->next;
        if (g_saveBlockRegistry.allocatedTail == node)
            g_saveBlockRegistry.allocatedTail = 0;
        --g_saveBlockRegistry.count;
        Game_FreeSlot(&node);
    }

    while (g_saveBlockRegistry.fixedHead) {
        SaveBlock *node = g_saveBlockRegistry.fixedHead;
        g_saveBlockRegistry.fixedHead = g_saveBlockRegistry.fixedHead->next;
        if (node == g_saveBlockRegistry.fixedTail)
            g_saveBlockRegistry.fixedTail = 0;
        --g_saveBlockRegistry.count;
        Game_FreeSlot(&node);
    }

    Game_FreeSlot(&g_saveTreeNil);
    Game_FreeSlot(&g_saveTreeHead);

    if (g_saveBlockRegistry.count) {
        g_reportFile = DR_STR(g_saveShutdownFile, "D:\\Dev\\Projects\\DarkReign\\Saveblk.c");
        g_reportLine = 125;
        Game_Report(
            1,
            DR_STR(g_saveShutdownCountFormat, "Node count not zero on shutdown (%d)"),
            g_saveBlockRegistry.count
        );
    }
}
