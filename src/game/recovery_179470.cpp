// Retail RVA: 0x179470 (86 B), profile: vc42-squad
// Queue symbol: provisional_sub_179470 -> @Shell_CreateSmkAnim@20

#include "retail_strings.h"

extern "C" {
void __fastcall Path_JoinParts(char* outPath, const char* rootDir, const char* subDir,
                               const char* emptyPart, const char* fileName, const char* ext);
void* __fastcall RedSmk_CreateAnimControl(void* parent, int controlId, int x, int y,
                                          int param4, int param5, const char* path,
                                          dr_iptr param7, dr_iptr param8, dr_iptr param9);

extern char g_gameDirectory[];
extern char g_strShellDirName[];
extern char g_strShellEmptyPath[];
extern char g_strShellSmkExt[];

void* __fastcall Shell_CreateSmkAnim(void* parent, const char* animName, int controlId, int x, int y) {
    char path[256];
    Path_JoinParts(path,
                   g_gameDirectory,
                   DR_STR(g_strShellDirName, "shell"),
                   DR_STR(g_strShellEmptyPath, ""),
                   animName,
                   DR_STR(g_strShellSmkExt, ".smk"));
    return RedSmk_CreateAnimControl(parent, controlId, x, y, 0, 0, path, 0, 0, 0);
}
}
