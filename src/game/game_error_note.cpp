#include <stdarg.h>
#include <stdio.h>

extern "C" {
int g_errorNoteCount = 0;
char g_errorNotes[3][1024];
va_list g_errorNoteArguments;
}

extern "C" int __cdecl Game_AppendErrorNote(const char *format, ...) {
    int count = g_errorNoteCount;
    if (count == 3)
        return 0;

    va_list arguments;
    va_start(arguments, format);
    g_errorNoteArguments = arguments;
    vsprintf(g_errorNotes[count], format, arguments);
    va_end(arguments);
    g_errorNoteArguments = 0;
    ++g_errorNoteCount;
    return 1;
}
