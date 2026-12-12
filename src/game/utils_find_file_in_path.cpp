// Reconstruction of Utils_FindFileInPath (GOG 2.1.0.46 DKREIGN.EXE RVA [0x3ef10, 0x3f00b), 251 bytes).
// Queue symbol: provisional_sub_3ef10.
// Source unit evidence: surrounding functions in 0x3eda0..0x3fea0 reference
// "D:\\Dev\\Projects\\DarkReign\\Utils.c".

#include "win32_shims/io.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "retail_strings.h"

extern "C" {
void *__fastcall Game_Allocate(int size);
void __fastcall Game_FreeSlot(void **slot);

extern char g_utilsPathEnvName[];
extern char g_utilsPathJoinFormat[];
}

extern "C" char *__fastcall Utils_FindFileInPath(const char *fileName)
{
    char dirBuffer[256];
    char *pathEnv;
    char *candidatePath;
    unsigned int index;
    int startIndex;

    pathEnv = getenv(DR_STR(g_utilsPathEnvName, "PATH"));
    if (pathEnv == NULL) {
        return NULL;
    }

    candidatePath = (char *)Game_Allocate(256);
    startIndex = 0;

    for (index = 0; index < strlen(pathEnv); index++) {
        if (pathEnv[index] == '\0' || pathEnv[index] == ';') {
            strcpy(dirBuffer, pathEnv + startIndex);
            dirBuffer[index - startIndex] = '\0';
            sprintf(candidatePath, DR_STR(g_utilsPathJoinFormat, "%s\\%s"),
                    dirBuffer, fileName);
            if (_access(candidatePath, 0) == 0) {
                return candidatePath;
            }
            startIndex = index + 1;
        }
    }

    Game_FreeSlot((void **)&candidatePath);
    return NULL;
}
