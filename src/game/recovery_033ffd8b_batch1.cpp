#include <stdio.h>
#include "retail_strings.h"

// Retail RVA [0x326f0, 0x32748) (88 bytes), GOG 2.1.0.46 DKREIGN.EXE.
// Legacy binding: @provisional_sub_326f0@12 (also referenced as @SaveFile_OpenWrite@12 in bindings evidence).
// Opens a CFile handle for writing (text mode "w" if textMode != 0, binary mode "wb" otherwise)
// when not already associated with an open filename.

struct CFileStream {
    FILE *stream;          // +0x00
    const char *filename;  // +0x04
    char *buffer;          // +0x08
    char *cursor;          // +0x0c
    unsigned int capacity; // +0x10
    int textMode;          // +0x14
};

extern "C" {
extern const char g_saveFileModeWriteText[];
extern const char g_saveFileModeWriteBinary[];
}

extern "C" int __fastcall CFile_OpenWrite(CFileStream *file, const char *filename, int textMode) {
    if (file->filename) {
        return 0;
    }

    file->stream = fopen(
        filename,
        textMode ? DR_STR(g_saveFileModeWriteText, "w")
                 : DR_STR(g_saveFileModeWriteBinary, "wb"));

    if (!file->stream) {
        return 0;
    }

    file->filename = filename;
    file->textMode = textMode;
    return 1;
}
