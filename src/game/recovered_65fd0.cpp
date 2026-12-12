// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x65fd0,0x660ac).
// Provisional descriptive name; the original source spelling is unknown.
// The shared SaveReference/SaveTreeNode layout is pinned to VC4.2 i386.
// Pointer ordering in this address-indexed tree follows that compiler's
// flat-address comparison behavior; other compiler profiles need verification.
#include "save_tree_node.h"
#include "game_report.h"
extern "C" {
extern SaveBlock *g_saveTreeHead, *g_saveTreeNil;
extern const char retail_source_path_001e3158[], retail_source_path_001e31a8[];
extern const char g_saveAlreadyId[], g_savePointerMissing[];
const char *__fastcall Save_TypeName(int type);
}
static inline SaveTreeNode *FindPointer(void *pointer) {
    SaveTreeNode *node = reinterpret_cast<SaveTreeNode *>(g_saveTreeHead);
    int found = 0;
    while (!found && node != reinterpret_cast<SaveTreeNode *>(g_saveTreeNil)) {
        if (node->data > pointer)
            node = node->left;
        else if (node->data == pointer)
            found = 1;
        else
            node = node->right;
    }
    return found ? node : 0;
}
extern "C" void __fastcall SaveBlock_EncodePointer(SaveReference *slot) {
    if (slot->pointer) {
        if (slot->id.marker == 15) {
            g_reportFile = retail_source_path_001e3158;
            g_reportLine = 545;
            int type = slot->id.type;
            Game_Report(1, g_saveAlreadyId, slot->word, type, Save_TypeName(type));
            return;
        }
        SaveTreeNode *node = FindPointer(slot->pointer);
        if (node) {
            slot->id = node->id;
        } else {
            g_reportFile = retail_source_path_001e31a8;
            g_reportLine = 563;
            Game_Report(1, g_savePointerMissing, slot->word);
        }
    } else {
        slot->id.number = 0;
        slot->id.type = 0;
        slot->id.marker = 15;
    }
}
