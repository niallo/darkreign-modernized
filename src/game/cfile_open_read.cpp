#include <stdio.h>
#include "retail_strings.h"

// Retail RVA 0x32670 (55 B), GOG 2.1.0.46 DKREIGN.EXE.
// Opens a CFile handle for binary reading if not already associated with a filename.
struct CFileHandle {
    FILE *stream;
    const char *filename;
};

extern "C" {
extern const char g_cfileReadMode[];
}

extern "C" int __fastcall CFile_OpenRead(CFileHandle *file, const char *filename) {
    if (file->filename) {
        return 0;
    }

    file->stream = fopen(filename, DR_STR(g_cfileReadMode, "rb"));
    if (!file->stream) {
        return 0;
    }

    file->filename = filename;
    return 1;
}
