/*
 * Reconstructed from DKREIGN.EXE (GOG 2.1.0.46)
 * RVA: 0x00032d60, Size: 150 bytes (0x96)
 * Provisional queue symbol: provisional_sub_32d60
 */

#include <stdio.h>
#include "retail_strings.h"

extern "C" {
extern char g_stringsReadMode[];      /* .data RVA 0x1d1830: "r" */
extern char g_stringsScanFmtFirst[];  /* .data RVA 0x1d1834: "%s" */
extern char g_stringsScanFmtNext[];   /* .data RVA 0x1d1838: "%s" */

FILE * __fastcall Game_FOpen(const char *filename, const char *mode);
char * __fastcall Game_DuplicateString(const char *text);
}

extern "C" void __fastcall Strings_LoadFromFile(
    const char *filename,
    int *outCount,
    char **outList,
    int maxCount)
{
    int count = 0;
    *outCount = 0;

    FILE *fp = Game_FOpen(filename, DR_STR(g_stringsReadMode, "r"));
    if (fp != 0)
    {
        char buffer[128];
        int firstRead = fscanf(fp, DR_STR(g_stringsScanFmtFirst, "%s"), buffer);
        while ((!feof(fp) || firstRead) && count < maxCount)
        {
            outList[count++] = Game_DuplicateString(buffer);
            fscanf(fp, DR_STR(g_stringsScanFmtNext, "%s"), buffer);
        }
        fclose(fp);
        *outCount = count;
    }
}
