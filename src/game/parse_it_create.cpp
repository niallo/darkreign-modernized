// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x1f960, 0x1f986) (38 bytes)
// Legacy binding: @provisional_sub_1f960@0
// Source unit: Parse_it.c
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Allocates a 0x24-byte ParseItContext, zeroes its first four fields, and
// initializes its embedded searchPaths LinkList at +0x10.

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

ParseItContext *__fastcall ParseIt_Create(void)
{
    ParseItContext *context = (ParseItContext *)Game_Allocate(sizeof(ParseItContext));
    context->reserved0 = 0;
    context->entries = 0;
    context->reserved8 = 0;
    context->records = 0;
    List_Init(&context->searchPaths);
    return context;
}

}
