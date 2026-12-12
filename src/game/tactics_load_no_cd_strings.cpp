#include <stdio.h>
#include <string.h>

extern "C" {
void __fastcall Path_JoinParts(char *, const char *, const char *, const char *, const char *, const char *);

extern int g_noCdMessageInitialized;
extern char g_tacticsWorkingDirectory[260];
extern char g_noCdTitle[];
extern char g_noCdMessage[];

extern char g_noCdPathExtension[];
extern char g_noCdPathFilename[];
extern char g_noCdPathSecondDirectory[];
extern char g_noCdPathFirstDirectory[];
extern char g_noCdReadMode[];
extern char g_noCdFallbackMessage[66];
extern char g_noCdFallbackTitle[11];
}

static inline char *copyPrintablePrefix(char *destination, const char *source)
{
    while (static_cast<unsigned char>(*source) >= 0x14)
        *destination++ = *source++;
    *destination = '\0';
    return destination;
}

extern "C" void __fastcall Tactics_LoadNoCdStrings()
{
    if (g_noCdMessageInitialized)
        return;

    char path[260];
    char line[100];

    g_noCdMessageInitialized = 1;
    Path_JoinParts(path, g_tacticsWorkingDirectory, g_noCdPathFirstDirectory,
                   g_noCdPathSecondDirectory, g_noCdPathFilename, g_noCdPathExtension);
    FILE *file = fopen(path, g_noCdReadMode);
    if (file) {
        fgets(line, sizeof(line), file);
        copyPrintablePrefix(g_noCdTitle, line);

        int first = 1;
        char *message = g_noCdMessage;
        int finished = 0;
        do {
            if (!fgets(line, sizeof(line), file)) {
                finished = 1;
            } else {
                if (!first) {
                    message[0] = '\n';
                    message[1] = '\0';
                    ++message;
                }
                message = copyPrintablePrefix(message, line);
                first = 0;
            }
        } while (!finished);
        fclose(file);
    } else {
        memcpy(g_noCdMessage, g_noCdFallbackMessage, sizeof(g_noCdFallbackMessage));
        memcpy(g_noCdTitle, g_noCdFallbackTitle, sizeof(g_noCdFallbackTitle));
    }
}
