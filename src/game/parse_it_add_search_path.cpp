// LP64 override for src/parse_it_add_search_path.cpp (ParseIt_AddSearchPath, RVA 0x22970).
// Initializes needsBackslash = 0 so paths already ending with '\\' do not trigger UB.

#include <string.h>
#include "linklist.h"

struct ParseItEntry;
struct ParseItRecord;

struct ParseItContext {
    int reserved0;
    ParseItEntry *entries;
    int reserved8;
    ParseItRecord *records;
    LinkList searchPaths;
};

extern "C" {
void *__fastcall Game_Allocate(unsigned int size);
void __fastcall List_Append(LinkList *list, void *value);
}

extern "C" void __fastcall ParseIt_AddSearchPath(ParseItContext *context, const char *directory) {
    unsigned int length = (unsigned int)strlen(directory);
    int needsBackslash = 0;
    if (length > 0 && directory[length - 1] != '\\' && directory[length - 1] != '/') {
        needsBackslash = 1;
        length++;
    }

    char *copy = (char *)Game_Allocate(length + 1);
    strcpy(copy, directory);
    if (needsBackslash) {
        copy[length - 1] = '\\';
        copy[length] = '\0';
    }

    List_Append(&context->searchPaths, copy);
}
