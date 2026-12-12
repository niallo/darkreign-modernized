// Retail RVA: 0x195e20 (87 bytes, [0x195e20, 0x195e77))
// Existing binding: @ActivList_RemoveCurrent@4
// Source clue: D:\Dev\Projects\DarkReign\ActivLink\List.c lines 261-262

#include "retail_strings.h"

struct ActivListNode {
    void* data;
};

struct ActivListIterator {
    void* list;
    ActivListNode* current;
};

extern "C" {
void __fastcall Game_Assert(int line, const char* file, const char* expr);
void __fastcall ActivList_UnlinkCurrent(ActivListIterator* it);
void __fastcall Game_FreeSlot(void** slot);

extern char retail_source_path_00211ca4[];
extern char g_activListIteratorAssertExpr[];
extern char g_activListCurrentAssertExpr[];
}

extern "C" void __fastcall ActivList_RemoveCurrent(ActivListIterator* it) {
    void* data;

    if (!it) {
        DR_ASSERT_FILE_AT(261,
                          retail_source_path_00211ca4,
                          "D:\\Dev\\Projects\\DarkReign\\ActivLink\\List.c",
                          g_activListIteratorAssertExpr,
                          "it");
    }
    if (!it->current) {
        DR_ASSERT_FILE_AT(262,
                          retail_source_path_00211ca4,
                          "D:\\Dev\\Projects\\DarkReign\\ActivLink\\List.c",
                          g_activListCurrentAssertExpr,
                          "it->current");
    }

    data = it->current->data;
    ActivList_UnlinkCurrent(it);
    Game_FreeSlot(&data);
}
