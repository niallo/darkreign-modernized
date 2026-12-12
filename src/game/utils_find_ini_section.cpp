// Provisional Utils.c reconstruction for RVA 0x3f5b0..0x3f722 (370 bytes,
// provisional_sub_3f5b0), decoded GOG 2.1.0.46 DKREIGN.EXE.
// Source unit evidence: surrounding functions in 0x3eda0..0x3fea0 reference
// "D:\\Dev\\Projects\\DarkReign\\Utils.c".
// Caller at RVA 0x3f449 (0x3f3f0) opens an INI file with fopen(..., "rt")
// and passes (FILE *, const char *section, long *sectionEnd).

#include <errno.h>
#include <stdio.h>
#include <string.h>

#include "retail_strings.h"

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_FreeSlot(void *slot);
void __cdecl Utils_LogError(const char *format, ...);

extern char g_utilsIniSectionFmt[];
extern char g_utilsIniOpenBracket[];
extern char g_utilsIniSeekErrorFmt[];
}

extern "C" int __fastcall Utils_FindIniSection(
    FILE *file,
    const char *section,
    long *sectionEnd)
{
    char line[256];
    int found;
    char *header;
    int headerLen;
    long startPos;
    long endPos;
    int nextSection;

    headerLen = strlen(section) + 2;
    header = (char *)Game_Allocate(headerLen + 1);
    if (!header) {
        return 0;
    }

    rewind(file);
    sprintf(header, DR_STR(g_utilsIniSectionFmt, "[%s]"), section);

    found = 0;
    while (!feof(file) && fgets(line, sizeof(line), file)) {
        if (_strnicmp(line, header, headerLen) == 0) {
            found = 1;
            break;
        }
    }

    Game_FreeSlot(&header);
    if (!found) {
        return 0;
    }

    startPos = ftell(file);
    nextSection = 0;
    while (!feof(file) && !nextSection) {
        if (fgets(line, sizeof(line), file)) {
            if (strncmp(line, DR_STR(g_utilsIniOpenBracket, "["), 1) == 0) {
                nextSection = 1;
            }
        }
    }

    endPos = ftell(file);
    if (fseek(file, startPos, SEEK_SET) != 0) {
        Utils_LogError(
            DR_STR(g_utilsIniSeekErrorFmt, "Error seeking in ini file [%s]"),
            strerror(errno));
        return 0;
    }

    *sectionEnd = endPos;
    return 1;
}
