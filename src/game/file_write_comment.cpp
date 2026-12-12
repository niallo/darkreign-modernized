// LP64 override for src/file_write_comment.cpp (WriteComment).
// Matches CFileStream LP64 layout from src/recovery_033ffd8b_batch1.cpp (mode at +36).
#include <stdarg.h>
#include <stdio.h>

extern "C" {

struct SizedFileStream {
    FILE *stream;
    const char *filename;
    char *buffer;
    char *cursor;
    unsigned int capacity;
    int mode;
};

void __cdecl WriteComment(SizedFileStream *file, const char *format, ...)
{
    char buffer[256];
    va_list args;

    if (file->mode) {
        va_start(args, format);
        vsnprintf(buffer, sizeof(buffer), format, args);
        va_end(args);
        fputs(buffer, file->stream);
    }
}

} // extern "C"
