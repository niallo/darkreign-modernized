#include <stdio.h>

// Retail RVA 0x32750 (53 B), GOG 2.1.0.46 DKREIGN.EXE.
// Writes a block of bytes to a writable CFile stream, returning the number of bytes written.
struct CFileStream {
    FILE *stream;             // +0x00
    const char *filename;     // +0x04
    char *buffer;             // +0x08
    char *cursor;             // +0x0c
    unsigned int capacity;    // +0x10
    unsigned int isReadOnly;  // +0x14
};

extern "C" unsigned int __fastcall WriteData(CFileStream *file, const void *data, int size) {
    if (size <= 0 || !data || file->isReadOnly) {
        return 0;
    }
    return fwrite(data, 1, size, file->stream);
}
