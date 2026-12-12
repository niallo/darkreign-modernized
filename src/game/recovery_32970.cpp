#include <stdio.h>
/*
 * Recovery for GOG 2.1.0.46 DKREIGN.EXE RVA 0x32970 (18 bytes).
 * Queue symbol: provisional_sub_32970.
 * Seeks the underlying FILE stream relative to the current position (SEEK_CUR = 1).
 */
#ifndef DR_PORT_NATIVE

extern "C" __declspec(dllimport) int __cdecl fseek(FILE *stream, long offset, int origin);
#endif

struct FileStream {
    FILE *stream; /* 0x00 */
};

extern "C" void __fastcall FileStream_SeekRelative(FileStream* fileStream, long offset) {
    fseek(fileStream->stream, offset, 1);
}
