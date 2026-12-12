// Provisional Utils.c reconstruction for RVA 0x404a0..0x4056a (202 bytes),
// decoded GOG 2.1.0.46 DKREIGN.EXE.
// Provisional queue symbol: provisional_sub_404a0 (semantic name: Utils_RenameFile).
// Builds "<directory>\\<oldName><extension>" and "<directory>\\<newName><extension>"
// and renames the file via CRT rename().

#include <stdio.h>
#include "retail_strings.h"

extern "C" {
char * __fastcall String_CopyBounded(char *destination, const char *source, unsigned size);
char * __fastcall String_AppendBounded(char *destination, const char *source, unsigned size);

extern char g_utilsRenameOldPathSlash[]; // retail .data RVA 0x1d48a4 ("\\")
extern char g_utilsRenameNewPathSlash[]; // retail .data RVA 0x1d48a8 ("\\")
}

extern "C" int __fastcall Utils_RenameFile(
    const char *directory,
    const char *oldName,
    const char *newName,
    const char *extension) {
    char oldPath[260];
    char newPath[260];

    String_CopyBounded(oldPath, directory, sizeof(oldPath));
    String_CopyBounded(newPath, directory, sizeof(newPath));
    String_AppendBounded(oldPath, DR_STR(g_utilsRenameOldPathSlash, "\\"), sizeof(oldPath));
    String_AppendBounded(newPath, DR_STR(g_utilsRenameNewPathSlash, "\\"), sizeof(newPath));
    String_AppendBounded(oldPath, oldName, sizeof(oldPath));
    String_AppendBounded(newPath, newName, sizeof(newPath));
    String_AppendBounded(oldPath, extension, sizeof(oldPath));
    String_AppendBounded(newPath, extension, sizeof(newPath));

    return rename(oldPath, newPath);
}
