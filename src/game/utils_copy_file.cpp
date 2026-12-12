// Utils.c reconstruction for RVA 0x40130..0x40211 (225 bytes),
// decoded GOG 2.1.0.46 DKREIGN.EXE.
// Symbol: @Utils_CopyFile@8 (Utils_CopyFile).
// Copies a file from srcPath to dstPath using a 64 KiB heap buffer.

#include <stdio.h>
#include "retail_strings.h"

extern "C" {
void * __fastcall Game_Allocate(unsigned size);
void __fastcall Game_FreeSlot(void **slot);

extern char g_utilsCopyFileReadMode[];   // retail .data RVA 0x1d487c ("rb")
extern char g_utilsCopyFileWriteMode[];  // retail .data RVA 0x1d4880 ("wb")
}

extern "C" int __fastcall Utils_CopyFile(const char *srcPath, const char *dstPath) {
    int result = 0;
    void *buffer = Game_Allocate(0x10000);
    if (buffer) {
        FILE *srcFile = fopen(srcPath, DR_STR(g_utilsCopyFileReadMode, "rb"));
        if (srcFile) {
            FILE *dstFile = fopen(dstPath, DR_STR(g_utilsCopyFileWriteMode, "wb"));
            if (dstFile) {
                int totalRead = 0;
                int totalWritten = 0;
                int bytesRead = (int)fread(buffer, 1, 0x10000, srcFile);
                while (bytesRead > 0 && totalRead == totalWritten) {
                    totalRead += bytesRead;
                    totalWritten += (int)fwrite(buffer, 1, bytesRead, dstFile);
                    bytesRead = (int)fread(buffer, 1, 0x10000, srcFile);
                }
                if (totalRead == totalWritten) {
                    result = 1;
                }
                fclose(dstFile);
            }
            fclose(srcFile);
        }
        Game_FreeSlot(&buffer);
    }
    return result;
}
