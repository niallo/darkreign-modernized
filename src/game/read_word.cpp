// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x32940, 0x32963) (35 bytes).
// Existing binding: @ReadWord@4.
// Reads a 4-byte word from a SizedFileStream wrapper via fread and returns it.

#include <stdio.h>

extern "C" {

struct SizedFileStream {
    FILE *stream;
};

unsigned int __fastcall ReadWord(SizedFileStream *file) {
    unsigned int value;
    if (fread(&value, sizeof(value), 1, file->stream) != 1) return 0;
    return value;
}

}
