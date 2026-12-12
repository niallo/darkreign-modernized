#include <stdio.h>

// CFile_OpenRead and CFile_OpenWrite use the full filename pointer as the
// open marker. A short buffered write can surface only when fclose flushes.
struct CFileHandle {
    FILE *stream;
    const char *filename;
};

extern "C" int __fastcall CFile_Close(CFileHandle *file) {
    if (!file->filename || !file->stream) return 0;
    const bool failed = ferror(file->stream) != 0;
    const int result = fclose(file->stream);
    file->stream = nullptr;
    file->filename = nullptr;
    return !failed && result == 0;
}
