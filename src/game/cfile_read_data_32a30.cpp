// GOG 2.1.0.46 DKREIGN.EXE RVA [0x32a30, 0x32ad2) (162 bytes).
// Semantic recovery for @CFile_ReadData@12 (Cfile.c length-prefixed block read).
#include <stdio.h>

struct CFile {
    FILE *stream;
};

extern "C" int __fastcall CFile_ReadData(CFile *file, void *buffer, int size)
{
    // The native header and payload each have an exact length. An
    // incomplete record must not inherit bytes from a previous save.
    int storedSize;
    if (!file || !file->stream || !buffer || size <= 0 ||
        fread(&storedSize, sizeof(storedSize), 1, file->stream) != 1 || storedSize != size)
        return 0;
    return fread(buffer, 1, size, file->stream) == static_cast<size_t>(size);
}
