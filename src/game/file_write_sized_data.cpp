// LP64 override for src/file_write_sized_data.cpp (WriteSizedData).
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

static inline void WriteLengthPrefix(SizedFileStream *file, int value)
{
    if (file->mode == 0) {
        fwrite(&value, sizeof(int), 1, file->stream);
    }
}

static inline size_t WritePayloadBytes(SizedFileStream *file, const void *data, int size)
{
    if (size > 0 && data != 0 && file->mode == 0) {
        return fwrite(data, 1, size, file->stream);
    }
    return 0;
}

size_t __fastcall WriteSizedData(SizedFileStream *file, const void *data, int size)
{
    if (size != 0 && data != 0) {
        WriteLengthPrefix(file, size);
        return WritePayloadBytes(file, data, size);
    }
    WriteLengthPrefix(file, 0);
    return 0;
}

}
