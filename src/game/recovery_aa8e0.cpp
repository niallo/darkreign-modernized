// Retail target: GOG 2.1.0.46 DKREIGN.EXE RVA 0xaa8e0 (77 B).
// Queue provisional symbol: provisional_sub_aa8e0.
// Semantic name: EditorString_InsertChar.

#include <string.h>

extern "C" void __fastcall EditorString_InsertChar(
    char *buffer,
    unsigned int bufferSize,
    unsigned int insertPos,
    char ch
) {
    unsigned int len = strlen(buffer);
    if (insertPos > len - 1) {
        insertPos = len;
    }

    memmove(buffer + insertPos + 1, buffer + insertPos, bufferSize - insertPos - 1);
    buffer[insertPos] = ch;
    buffer[bufferSize - 1] = '\0';
}
