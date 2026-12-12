// LP64 override for src/file_write_word.cpp (WriteWord).
// Matches CFileStream LP64 layout from src/recovery_033ffd8b_batch1.cpp (mode at +36).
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

void __fastcall WriteWord(SizedFileStream *file, int value) {
    if (file->mode == 0) {
        fwrite(&value, sizeof(int), 1, file->stream);
    }
}

}
