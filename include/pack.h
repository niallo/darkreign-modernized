#pragma once
#include <stdint.h>

#include <stdio.h>
#include "dr_types.h"

struct PackFileInfo {
    char name[28];
    FILE *stream;
    int64_t offset;
    unsigned size;
};

struct PackDirectoryEntry {
    char name[28];
    dr_long32 offset;
    unsigned size;
};

extern "C" {
void __fastcall Pack_Initialize();
void __fastcall Pack_Shutdown();
void __fastcall Pack_Close(int archive);
unsigned __fastcall Pack_FindFile(int archive, const char *name, PackFileInfo *file);
const PackDirectoryEntry *__fastcall Pack_FindByLocation(int archive, long offset, unsigned size);
}
