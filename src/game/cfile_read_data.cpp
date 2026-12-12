// GOG 2.1.0.46 DKREIGN.EXE RVA [0x328b0, 0x328de) (46 bytes).
// Semantic recovery for @ReadData@12 (Cfile.c stream read wrapper).
#include <stdio.h>

struct CFile {
    FILE *stream;
};

extern "C" int __fastcall ReadData(CFile *file, void *buffer, int size)
{
    if (size > 0 && buffer != 0) {
        return (int)fread(buffer, 1, size, file->stream);
    }
    return 0;
}
