#include "dr_types.h"
#include "game_report.h"

#include <errno.h>
#include <stdio.h>
#include <string.h>

extern "C" {
char g_debugCloseStreamFormat[] = "(Fclose)    Could not close file : %d";

FILE *__fastcall Debug_OpenStreamWithSource(const char *path, const char *mode, const char *, int)
{
    return fopen(path, mode);
}

int __fastcall Debug_CloseStreamWithSource(FILE *stream, const char *file, int line)
{
    int result = fclose(stream);
    if (result) {
        g_reportFile = file;
        g_reportLine = line;
        Game_Report(1, g_debugCloseStreamFormat, reinterpret_cast<dr_iptr>(strerror(errno)));
    }
    return result;
}
}
