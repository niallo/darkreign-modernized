// GOG 2.1.0.46 DKREIGN.EXE RVA [0x32a30, 0x32ad2) (162 bytes).
// Semantic recovery for @CFile_ReadData@12 (Cfile.c length-prefixed block read).
#include <stdio.h>
#include <string.h>

struct CFile {
    FILE *stream;
};

extern "C" int __fastcall CFile_ReadData(CFile *file, void *buffer, int size)
{
    int storedSize;
    unsigned int blockSize;

    fread(&storedSize, 1, sizeof(storedSize), file->stream);
    blockSize = storedSize;
    if ((unsigned int)size < blockSize) {
        if (size > 0 && buffer) {
            fread(buffer, 1, size, file->stream);
        }
        fseek(file->stream, blockSize - size, SEEK_CUR);
    } else {
        if (storedSize > 0 && buffer) {
            fread(buffer, 1, blockSize, file->stream);
        }
        if (blockSize < (unsigned int)size) {
            memset((char *)buffer + blockSize, 0, size - blockSize);
        }
    }
    return 1;
}
