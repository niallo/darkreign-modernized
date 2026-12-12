// GOG 2.1.0.46 DKREIGN.EXE RVA [0x326b0, 0x326eb) (59 bytes).
// Queue/existing binding: @CFile_Close@4 (legacy alias: @provisional_sub_326b0@4).
// Flushes the CFile stream, and if the CFile is open, closes any non-null stream and clears isOpen.

#include <stdio.h>

struct CFile {
    FILE *stream;
    int isOpen;
};

extern "C" int __fastcall CFile_Close(CFile *file) {
    fflush(file->stream);
    if (!file->isOpen) {
        return 0;
    }
    if (file->stream != 0) {
        fclose(file->stream);
    }
    file->isOpen = 0;
    return 1;
}
