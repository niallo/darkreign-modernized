// Reconstruction of Utils_JoinPath (GOG 2.1.0.46 DKREIGN.EXE RVA [0x3f010, 0x3f0b5), 165 bytes).
// Queue symbol: provisional_sub_3f010.
// Source unit evidence: surrounding functions in 0x3eda0..0x3fea0 reference
// "D:\\Dev\\Projects\\DarkReign\\Utils.c".

#include <stdio.h>
#include <string.h>

#include "retail_strings.h"

extern "C" {
void *__fastcall Game_Allocate(int size);
void __fastcall Game_FreeSlot(void **slot);
char *__fastcall String_CopyBounded(char *dest, const char *src, int maxLength);

extern char g_utilsPathSlashFormat[];
extern char g_utilsPathConcatFormat[];
}

extern "C" int __fastcall Utils_JoinPath(const char *fileName, const char *directory, char *outPath, int outSize)
{
    int dirLength;
    char *tempPath;

    dirLength = strlen(directory);
    tempPath = (char *)Game_Allocate(strlen(fileName) + dirLength + 8);
    if (tempPath == NULL) {
        outPath[0] = '\0';
        return 0;
    }

    if (dirLength != 0) {
        if (directory[dirLength - 1] == '\\' || directory[dirLength - 1] == ':') {
            sprintf(tempPath, DR_STR(g_utilsPathConcatFormat, "%s%s"), directory, fileName);
        } else {
            sprintf(tempPath, DR_STR(g_utilsPathSlashFormat, "%s\\%s"), directory, fileName);
        }
    }

    String_CopyBounded(outPath, tempPath, outSize);
    Game_FreeSlot((void **)&tempPath);
    return 1;
}
