// Retail RVA: 0x195be0 (81 bytes, [0x195be0, 0x195c31))
// Existing binding: @ActivList_Clear@4
// Source clue: D:\Dev\Projects\DarkReign\ActivLink\List.c line 49

#include "retail_strings.h"

struct ActivList;

struct ActivListIterator {
    void* list;
    void* current;
    void* next;
    void* prev;
};

extern "C" {
void __fastcall Game_Assert(int line, const char* file, const char* expr);
void __fastcall ActivList_InitIterator(ActivListIterator* it, ActivList* list);
void* __fastcall ActivList_First(ActivListIterator* it);
void* __fastcall ActivList_Next(ActivListIterator* it);
void __fastcall ActivList_RemoveCurrent(ActivListIterator* it);

extern char retail_source_path_00211ca4[];
extern char g_activListInitIteratorListAssert[];
}

extern "C" void __fastcall ActivList_Clear(ActivList* list) {
    ActivListIterator it;

    if (!list) {
        DR_ASSERT_FILE_AT(49,
                          retail_source_path_00211ca4,
                          "D:\\Dev\\Projects\\DarkReign\\ActivLink\\List.c",
                          g_activListInitIteratorListAssert,
                          "list");
    }

    ActivList_InitIterator(&it, list);
    for (void* item = ActivList_First(&it); item != 0; item = ActivList_Next(&it)) {
        ActivList_RemoveCurrent(&it);
    }
}
