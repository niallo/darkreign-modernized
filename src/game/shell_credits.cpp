#include <stdio.h>
#include "game_error.h"
#include "game_report.h"

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
extern char g_gameDirectory[];
extern const char creditsPathFormat[], creditsReadMode[];
extern const char retail_source_path_0020e504[], creditsSeekEndError[];
extern const char retail_source_path_0020e554[], creditsAllocationError[];
extern const char retail_source_path_0020e5a4[], creditsSeekStartError[];
extern const char retail_source_path_0020e5f4[], creditsReadError[];
}

static inline void reportCreditsError(const char *file, int line, const char *message) {
    g_reportFile = file;
    g_reportLine = line;
    Game_Report(0x200, message);
}

extern "C" void __fastcall Shell_ReadCredits(const char *filename, char **credits) {
    char path[260];
    sprintf(path, creditsPathFormat, g_gameDirectory, filename);
    FILE *stream = fopen(path, creditsReadMode);
    if (stream) {
        if (fseek(stream, 0, SEEK_END))
            reportCreditsError(retail_source_path_0020e504, 4625, creditsSeekEndError);
        *credits = static_cast<char *>(Game_Allocate(ftell(stream) + 1));
        if (!*credits)
            reportCreditsError(retail_source_path_0020e554, 4632, creditsAllocationError);
        if (fseek(stream, 0, SEEK_SET))
            reportCreditsError(retail_source_path_0020e5a4, 4636, creditsSeekStartError);

        int count = 0;
        while (!feof(stream)) {
            (*credits)[count++] = static_cast<char>(getc(stream));
            if (ferror(stream)) {
                g_errorFile = retail_source_path_0020e5f4;
                g_errorLine = 4649;
                Game_Error(4, creditsReadError);
            }
        }
        (*credits)[--count] = 0;
        fclose(stream);
    }
}
