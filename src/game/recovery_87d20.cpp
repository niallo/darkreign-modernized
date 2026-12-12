// Provenance: retail GOG 2.1.0.46 RVA 0x87d20 (114 bytes), queue symbol provisional_sub_87d20.
// Strips any leading directory prefix from path, checks pack archives via Pack_FindFileAnywhere,
// and falls back to fopen(path, mode).

#include <stdio.h>
#include <string.h>

#include "pack.h"

extern "C" {
extern int g_packOpenFromArchive;       // retail RVA 0x1eb35c (.data)
PackFileInfo g_packOpenFileInfo = {}; // retail RVA 0x30cab8 (.data); .stream at 0x30cad4

int __fastcall Pack_FindFileAnywhere(const char *fileName, PackFileInfo *fileInfo);

FILE *__fastcall Pack_OpenFile(const char *path, const char *mode) {
    const char *fileName = path + strlen(path);
    while (fileName > path && *fileName != '\\') {
        fileName--;
    }
    if (*fileName == '\\') {
        fileName++;
    }

    if (Pack_FindFileAnywhere(fileName, &g_packOpenFileInfo)) {
        g_packOpenFromArchive = 1;
        return g_packOpenFileInfo.stream;
    }

    FILE *stream = fopen(path, mode);
    return stream ? stream : NULL;
}
}
