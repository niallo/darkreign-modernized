#include "packman_file.h"
// Reconstructed from decoded GOG 2.1.0.46, RVA [0x87880,0x8791b).
// PackmanFile names are provisional; offsets follow the existing owner TU.
extern "C" unsigned __fastcall Packman_ReadFile(void *destination, unsigned size, PackmanFile *file) {
    if (file->flags & PM_FILE_PACKED) {
        unsigned count;
        unsigned remaining;
        long target;
        target = (long)(file->offset + file->position);
        if (ftell(file->stream) != target)
            fseek(file->stream, target, SEEK_SET);
        remaining = file->size - file->position;
        if (size > remaining) {
            file->atEnd = 1;
            size = remaining;
        }
        count = fread(destination, 1, size, file->stream);
        file->position += count;
        return count;
    }
    if (file->flags & PM_FILE_LOOSE)
        return fread(destination, 1, size, file->stream);
    return file->flags;
}

