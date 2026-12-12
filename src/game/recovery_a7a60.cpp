// Retail target: GOG 2.1.0.46 DKREIGN.EXE RVA 0xa7a60 (102 B).
// Queue provisional symbol: provisional_sub_a7a60.
// Semantic name: Ai_ResolveAipFilePath.

#include "win32_shims/io.h"

extern "C" {
extern char g_scenarioDirectory[];
extern char g_aiDirectory[];

void __fastcall Path_JoinParts(
    char *outPath,
    const char *dirPath,
    const char *part2,
    const char *part3,
    const char *fileName,
    const char *ext
);
}

extern "C" int __fastcall Ai_ResolveAipFilePath(char *outPath, const char *fileName) {
    Path_JoinParts(outPath, g_scenarioDirectory, 0, 0, fileName, 0);
    if (_access(outPath, 0) != -1) {
        return 1;
    }

    Path_JoinParts(outPath, g_aiDirectory, 0, 0, fileName, 0);
    if (_access(outPath, 0) != -1) {
        return 1;
    }

    outPath[0] = '\0';
    return 0;
}
