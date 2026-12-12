// Provisional Utils.c reconstruction for RVA 0x40220..0x4049d (637 bytes),
// decoded GOG 2.1.0.46 DKREIGN.EXE.
// Provisional symbol: provisional_sub_40220 (semantic name: Utils_CopyDirectory).
// Recursively copies subdirectories and files from srcDir to dstDir.

#include <string.h>
#include "win32_shims/io.h"
#include "win32_shims/direct.h"
#include "retail_strings.h"

extern "C" {
char * __fastcall String_CopyBounded(char *destination, const char *source, unsigned size);
char * __fastcall String_AppendBounded(char *destination, const char *source, unsigned size);
int __fastcall Utils_CopyFile(const char *srcPath, const char *dstPath);

extern char g_utilsCopyDirSubdirMask[];     // retail .data RVA 0x1d4884 ("\\*.*")
extern char g_utilsCopyDirDot[2];           // retail .data RVA 0x1d488c (".")
extern char g_utilsCopyDirDotDot[3];        // retail .data RVA 0x1d4890 ("..")
extern char g_utilsCopyDirSubdirSlash[];    // retail .data RVA 0x1d4894 ("\\")
extern char g_utilsCopyDirFileMask[];       // retail .data RVA 0x1d4898 ("\\*.*")
extern char g_utilsCopyDirFileSlash[];      // retail .data RVA 0x1d48a0 ("\\")
}

extern "C" int __fastcall Utils_CopyDirectory(const char *srcDir, const char *dstDir) {
    char srcPath[260];
    struct _finddata_t findData;
    char dstPath[260];
    intptr_t handle;

    String_CopyBounded(srcPath, srcDir, sizeof(srcPath));
    String_AppendBounded(srcPath, DR_STR(g_utilsCopyDirSubdirMask, "\\*.*"), sizeof(srcPath));
    handle = _findfirst(srcPath, &findData);
    if (handle != -1) {
        do {
            if (memcmp(findData.name, DR_STR(g_utilsCopyDirDot, "."), 2) &&
                memcmp(findData.name, DR_STR(g_utilsCopyDirDotDot, ".."), 3) &&
                findData.attrib == _A_SUBDIR) {
                strrchr(srcPath, '\\')[1] = '\0';
                String_AppendBounded(srcPath, findData.name, sizeof(srcPath));

                String_CopyBounded(dstPath, dstDir, sizeof(dstPath));
                String_AppendBounded(dstPath, DR_STR(g_utilsCopyDirSubdirSlash, "\\"), sizeof(dstPath));
                String_AppendBounded(dstPath, findData.name, sizeof(dstPath));

                if (_mkdir(dstPath) == -1)
                    return 0;
                if (!Utils_CopyDirectory(srcPath, dstPath))
                    return 0;
            }
        } while (_findnext(handle, &findData) == 0);
        _findclose(handle);
    }

    String_CopyBounded(srcPath, srcDir, sizeof(srcPath));
    String_AppendBounded(srcPath, DR_STR(g_utilsCopyDirFileMask, "\\*.*"), sizeof(srcPath));
    handle = _findfirst(srcPath, &findData);
    if (handle != -1) {
        do {
            if (findData.attrib != _A_SUBDIR) {
                strrchr(srcPath, '\\')[1] = '\0';
                String_AppendBounded(srcPath, findData.name, sizeof(srcPath));

                String_CopyBounded(dstPath, dstDir, sizeof(dstPath));
                String_AppendBounded(dstPath, DR_STR(g_utilsCopyDirFileSlash, "\\"), sizeof(dstPath));
                String_AppendBounded(dstPath, findData.name, sizeof(dstPath));

                if (!Utils_CopyFile(srcPath, dstPath))
                    return 0;
            }
        } while (_findnext(handle, &findData) == 0);
        _findclose(handle);
    }

    return 1;
}
