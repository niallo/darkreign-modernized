// Retail RVA 0x195bb0 [0x195bb0, 0x195bd7) (39 B)
// Source unit: D:\Dev\Projects\DarkReign\ActivLink\List.c
// Symbol: @ActivList_Init@4 (ActivList_Init)
// Compiler profile: vc42-squad

#include "retail_strings.h"

struct ActivList {
    void *head;
    void *tail;
    int count;
};

extern "C" {

void __fastcall Game_Assert(int line, const char *file, const char *condition);

extern const char retail_source_path_00211ca4[];        // RVA 0x211ca4: "D:\\Dev\\Projects\\DarkReign\\ActivLink\\List.c"
extern const char g_activListInitIteratorListAssert[];  // RVA 0x211cd0: "list"

void __fastcall ActivList_Init(ActivList *list)
{
    if (!list) {
        DR_ASSERT_FILE_AT(33,
                          retail_source_path_00211ca4,
                          "D:\\Dev\\Projects\\DarkReign\\ActivLink\\List.c",
                          g_activListInitIteratorListAssert,
                          "list");
    }
    list->head = 0;
    list->tail = 0;
    list->count = 0;
}

}
