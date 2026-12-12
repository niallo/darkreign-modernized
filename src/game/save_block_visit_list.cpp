// Provisional reconstruction for pinned GOG 2.1.0.46 DKREIGN.EXE RVA 0x65d30.
// Only the link at +12 is used here. Other field meanings and original type unknown.
#include "save_block.h"
#include "game_report.h"
extern "C" {
extern const char provisional_path_1e30a8[];
extern const char provisional_message_1e30cc[];
SaveBlock *provisional_head_235708 = {};
// ECX input and plain RET are observed. A one-argument fastcall and thiscall
// receiver remain indistinguishable; no original class/method identity asserted.
void __fastcall SaveBlock_IndexById(SaveBlock *node);
void __fastcall provisional_Saveblk_c_routine_at_0x65d30()
{
    g_reportFile = provisional_path_1e30a8;
    g_reportLine = 323;
    Game_Report(128, provisional_message_1e30cc);
    SaveBlock *node = provisional_head_235708;
    while (node) {
        SaveBlock_IndexById(node);
        node = node->next;
    }
}
}
