// Path_ReplaceExtension (RVA 0x3fda0, 250 bytes) — GOG 2.1.0.46 DKREIGN.EXE.
// Decomposes an in-place path into its directory and extension-stripped
// basename, then rejoins them with the replacement extension via Path_JoinParts.
#include <string.h>
#include "retail_strings.h"

extern "C" {
void __fastcall Path_JoinParts(char *destination, const char *root,
                               const char *first, const char *second,
                               const char *name, const char *extension); // RVA 0x3f730
extern char g_pathReplaceEmptyFirst[];  // RVA 0x1d47e4 ("")
extern char g_pathReplaceEmptySecond[]; // RVA 0x1d47e0 ("")
}

extern "C" void __fastcall Path_ReplaceExtension(char *path, const char *extension) {
    char directory[260];
    char basename[260];
    char *separator;
    const char *baseStart;
    char *dot;

    strcpy(directory, path);
    separator = strrchr(directory, '\\');
    if (!separator)
        separator = strrchr(directory, ':');
    if (!separator)
        directory[0] = '\0';
    else
        *separator = '\0';

    baseStart = strrchr(path, '\\');
    if (!baseStart)
        baseStart = strrchr(path, ':');
    if (!baseStart)
        strcpy(basename, path);
    else
        strcpy(basename, baseStart + 1);

    dot = strrchr(basename, '.');
    if (dot)
        *dot = '\0';

    Path_JoinParts(
        path,
        directory,
        DR_STR(g_pathReplaceEmptyFirst, ""),
        DR_STR(g_pathReplaceEmptySecond, ""),
        basename,
        extension);
}
