// GOG 2.1.0.46 DKREIGN.EXE RVA 0x195d50, 71 retail bytes ([0x195d50, 0x195d97)).
// Source unit: D:\Dev\Projects\DarkReign\ActivLink\List.c (Game_Assert line 183).
// Existing binding reused: @ActivList_Next@4.

#include "retail_strings.h"

struct ActivListNode {
    void *data;           // +0x00
    ActivListNode *prev;  // +0x04
    ActivListNode *next;  // +0x08
};

struct ActivListIterator {
    void *list;              // +0x00
    ActivListNode *current;  // +0x04
    ActivListNode *next;     // +0x08
    ActivListNode *prev;     // +0x0c
};

extern "C" {

void __fastcall Game_Assert(int line, const char *file, const char *condition);  // RVA 0x28740

// Externally bound retail .data strings (ActivLink\List.c):
//   0x211ca4: "D:\\Dev\\Projects\\DarkReign\\ActivLink\\List.c" (legacy retail_source_path_00211ca4)
//   0x211cd8: "it"
extern const char retail_source_path_00211ca4[];
extern const char g_activListIteratorAssertExpr[];

void *__fastcall ActivList_Next(ActivListIterator *it) {
    if (!it) {
        DR_ASSERT_FILE_AT(
            183,
            retail_source_path_00211ca4,
            "D:\\Dev\\Projects\\DarkReign\\ActivLink\\List.c",
            g_activListIteratorAssertExpr,
            "it");
    }

    ActivListNode *node = it->next;
    it->current = node;
    if (node) {
        it->next = node->next;
        it->prev = node->prev;
        return node->data;
    }

    it->next = 0;
    it->prev = 0;
    return 0;
}

}  // extern "C"
