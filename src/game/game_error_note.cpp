#include <stdarg.h>
#include <stdio.h>

extern "C" {
int g_errorNoteCount = 0;
char g_errorNotes[3][1024];
}

extern "C" int __cdecl Game_AppendErrorNote(const char *format, ...) {
    int count = g_errorNoteCount;
    if (count == 3)
        return 0;

    va_list arguments;
    va_start(arguments, format);
    vsnprintf(g_errorNotes[count], sizeof(g_errorNotes[count]), format, arguments);
    va_end(arguments);
    ++g_errorNoteCount;
    return 1;
}
