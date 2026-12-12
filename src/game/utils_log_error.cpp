// Reconstruction of Utils_LogError (GOG 2.1.0.46 DKREIGN.EXE RVA [0x3eda0, 0x3ee6a), 202 bytes).
// Source unit evidence: surrounding functions in 0x3eda0..0x3fea0 reference
// "D:\\Dev\\Projects\\DarkReign\\Utils.c".

#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#include "retail_strings.h"

extern "C" {
extern char g_utilsErrorBuffer[];
extern char g_utilsTimeFormat[];
extern char g_utilsNewline[];
extern char g_utilsLogOpenMode[];
extern char g_utilsLogFileName[];
extern char g_utilsLogEntryFormat[];
}

extern "C" void __cdecl Utils_LogError(const char *format, ...)
{
    va_list args;
    time_t currentTime;
    char timestamp[32];
    int length;
    FILE *file;

    va_start(args, format);
    vsprintf(g_utilsErrorBuffer, format, args);
    va_end(args);

    currentTime = time(NULL);
    strftime(timestamp, sizeof(timestamp) - 1,
             DR_STR(g_utilsTimeFormat, "%H:%M:%S"), localtime(&currentTime));

    length = strlen(g_utilsErrorBuffer);
    if (length == 0) {
        length = 1;
    }
    if (g_utilsErrorBuffer[length - 1] != '\n') {
        strcat(g_utilsErrorBuffer, DR_STR(g_utilsNewline, "\n"));
    }

    file = fopen(DR_STR(g_utilsLogFileName, "error.log"),
                 DR_STR(g_utilsLogOpenMode, "a+"));
    fprintf(file, DR_STR(g_utilsLogEntryFormat, "%s %s"), timestamp, g_utilsErrorBuffer);
    fclose(file);
}
