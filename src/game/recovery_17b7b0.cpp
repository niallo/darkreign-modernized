// Retail provenance: RVA 0x17b7b0, size 58 B (queue symbol: provisional_sub_17b7b0)

#include "retail_strings.h"

extern "C" {
    extern char g_saveDirectory[];
    extern char g_shellEmptyPathExt[];    // RVA 0x20d7a4: ""
    extern char g_shellEmptyPathSubdir[]; // RVA 0x20d7a8: ""
    extern char g_shellEmptyPathDrive[];  // RVA 0x20d7ac: ""

    void __fastcall Path_JoinParts(
        char* outPath,
        const char* baseDir,
        const char* drive,
        const char* subdir,
        const char* name,
        const char* ext);

    int __fastcall Save_HasMatchingDirectory(const char* path, int flags);
}

extern "C" int __fastcall Shell_HasSaveDirectory(const char* saveName)
{
    char fullPath[260];
    Path_JoinParts(
        fullPath,
        g_saveDirectory,
        DR_STR(g_shellEmptyPathDrive, ""),
        DR_STR(g_shellEmptyPathSubdir, ""),
        saveName,
        DR_STR(g_shellEmptyPathExt, ""));
    return Save_HasMatchingDirectory(fullPath, 0);
}
