// Retail RVA 0x195ca0 [0x195ca0, 0x195ce2) (66 B)
// Source unit: D:\Dev\Projects\DarkReign\ActivLink\List.c
// Symbol: @ActivList_InitIterator@8 (ActivList_InitIterator)

#include "retail_strings.h"

struct ActivListIterator {
    void *list;
    void *current;
};

extern "C" {

void __fastcall Game_Assert(int line, const char *file, const char *condition);

extern const char retail_source_path_00211ca4[];      // RVA 0x211ca4: "D:\\Dev\\Projects\\DarkReign\\ActivLink\\List.c"
extern const char g_activListIteratorAssertExpr[];  // RVA 0x211cd8: "it"
extern const char g_activListInitIteratorListAssert[]; // RVA 0x211cd0: "list"

void __fastcall ActivList_InitIterator(ActivListIterator *it, void *list)
{
    if (!it) {
        DR_ASSERT_FILE_AT(122,
                          retail_source_path_00211ca4,
                          "D:\\Dev\\Projects\\DarkReign\\ActivLink\\List.c",
                          g_activListIteratorAssertExpr,
                          "it");
    }
    if (!list) {
        DR_ASSERT_FILE_AT(123,
                          retail_source_path_00211ca4,
                          "D:\\Dev\\Projects\\DarkReign\\ActivLink\\List.c",
                          g_activListInitIteratorListAssert,
                          "list");
    }
    it->current = 0;
    it->list = list;
}

}
