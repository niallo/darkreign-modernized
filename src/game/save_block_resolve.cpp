#include "save_tree_node.h"
#include "save_block_tree.h"
#include "game_report.h"

extern "C" {
extern SaveBlock *g_saveTreeHead, *g_saveTreeNil;
extern const char retail_source_path_001e31e8[], retail_source_path_001e322c[],
                  retail_source_path_001e3284[];
extern const char g_alreadyPointer[], g_differentType[], g_missingId[];
const char *__fastcall Save_TypeName(int type);
}

static inline SaveTreeNode *FindNumber(SaveId id) {
    SaveTreeNode *node = reinterpret_cast<SaveTreeNode *>(g_saveTreeHead);
    int found = 0;
    while (!found && node != reinterpret_cast<SaveTreeNode *>(g_saveTreeNil)) {
        if (node->id.number > id.number)
            node = node->left;
        else if (node->id.number == id.number)
            found = 1;
        else
            node = node->right;
    }
    return found ? node : 0;
}

extern "C" void __fastcall SaveBlock_Resolve(SaveReference *slot) {
    SaveId id = slot->id;
    if (id.marker != 15) {
        g_reportFile = retail_source_path_001e31e8;
        g_reportLine = 641;
        Game_Report(1, g_alreadyPointer, slot->word);
        return;
    }
    if (!id.number) {
        slot->word = 0;
        return;
    }
    if (id.number == -1) {
        slot->word = -1;
        return;
    }
    SaveTreeNode *node = FindNumber(id);
    if (node) {
        if (node->id.type != slot->id.type) {
            g_reportFile = retail_source_path_001e322c;
            g_reportLine = 656;
            int passed = slot->id.type;
            int got = node->id.type;
            Game_Report(1, g_differentType, slot->word, got, Save_TypeName(got),
                        passed, Save_TypeName(passed));
        }
        slot->pointer = node->data;
    } else {
        g_reportFile = retail_source_path_001e3284;
        g_reportLine = 662;
        int type = slot->id.type;
        Game_Report(1, g_missingId, slot->word, type, Save_TypeName(type));
    }
}
