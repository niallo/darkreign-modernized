// GOG 2.1.0.46 DKREIGN.EXE [0x1a0620, 0x1a06a8) (136 bytes)
// Queue symbol: _MapEditor_ConfigureBuffer
//
// Variadic formatter for EditorString (matches include/editor_string.h).
// Allocates a temporary buffer of maxLength + 1 bytes, formats into it with
// vsprintf, grows target->text to a multiple of g_editorStringChunkSize
// (RVA 0x212798) when target->capacity is insufficient, copies the formatted
// string including NUL terminator, and frees the temporary buffer.

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "editor_string.h"

extern "C" unsigned int g_editorStringChunkSize; // .data RVA 0x212798 (initial value 16)

extern "C" void __cdecl MapEditor_ConfigureBuffer(
    EditorString *target,
    int maxLength,
    const char *format,
    ...
) {
    char *temp = new char[maxLength + 1];
    va_list args;
    va_start(args, format);
    target->length = vsprintf(temp, format, args);
    va_end(args);

    unsigned int neededCapacity =
        ((target->length + 1 + g_editorStringChunkSize) / g_editorStringChunkSize) *
        g_editorStringChunkSize;
    if (target->capacity < neededCapacity) {
        target->capacity = neededCapacity;
        if (target->text != 0) {
            delete target->text;
        }
        target->text = new char[target->capacity];
    }

    memcpy(target->text, temp, target->length + 1);
    delete temp;
}
