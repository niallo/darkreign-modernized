#include <stdio.h>
/*
 * Recovery for GOG 2.1.0.46 DKREIGN.EXE RVA 0x32840 (27 bytes).
 * Queue symbol: provisional_sub_32840.
 * Writes a newline to the writer's FILE stream if the newline flag is set.
 * Unbound retail .data string: g_fileWriterNewline at RVA 0x1d173c ("\n").
 */

#include "retail_strings.h"
#ifndef DR_PORT_NATIVE

extern "C" __declspec(dllimport) int __cdecl fprintf(FILE *stream, const char* format, ...);
#endif
extern "C" char g_fileWriterNewline[];

struct FileWriter {
    FILE *stream;          /* 0x00 */
    unsigned char pad[16]; /* 0x04..0x13 */
    int writeNewline;      /* 0x14 */
};

extern "C" void __fastcall FileWriter_WriteNewlineIfEnabled(FileWriter* writer) {
    if (writer->writeNewline) {
        fprintf(writer->stream, DR_STR(g_fileWriterNewline, "\n"));
    }
}
