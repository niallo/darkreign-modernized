#pragma once
#include <stdint.h>

#include <stdio.h>

struct PackClass {
    int handle;
};

struct PackEntry {
    int archive;
    FILE *stream;
    int64_t offset;
    unsigned size;
};

extern "C" {
#ifdef DR_NATIVE_ARCHIVE
unsigned __fastcall Packman_Initialize();
void __fastcall Packman_Shutdown();
unsigned __fastcall Packman_RegisterClass(const char *name, PackClass *packClass);
unsigned __fastcall Packman_LoadArchive(const char *root, const char *name, const PackClass *packClass);
#endif
unsigned __fastcall Packman_FindEntry(const char *path, const PackClass *packClass, PackEntry *entry);
unsigned __fastcall Packman_ReadEntry(void *destination, const PackEntry *entry);
}
