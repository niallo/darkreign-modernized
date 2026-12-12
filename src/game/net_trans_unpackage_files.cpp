// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA 0x1953d0..0x19567d (685 bytes).
// Provisional symbol: provisional_sub_1953d0
// Reconstructed ActivLink/Net_trans.c routine: NetTrans_UnpackageFiles (lines 608..660).
// Compiled with vc42-omit-frame-pointer (EBP is used as a general-purpose register).

#include <string.h>
#include "win32_shims/windows.h"

#include "game_report.h"
#include "retail_strings.h"

extern "C" {
// Existing claimed / bound symbols:
void *__fastcall Game_Allocate(unsigned size);                                // 0x26220
void __fastcall Game_FreeSlot(void **slot);                                   // 0x262e0
void __fastcall Game_Assert(int line, const char *file, const char *cond);    // 0x28740
extern int g_netTransReceiveComplete;                                         // 0x315928
extern const char g_netTransSourceFile[];                                     // 0x2117a4: "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c"

// Unbound callee (proposed in handoff):
// 0x195f70: zlib uncompress(Bytef *dest, uLongf *destLen, const Bytef *source, uLong sourceLen)
int __cdecl uncompress(void *dest, unsigned long *destLen, const void *source, unsigned long sourceLen);

// Unbound retail .data strings (proposed in handoff):
extern const char g_netTransAssertDir[];          // 0x211980: "dir"
extern const char g_netTransAssertData[];         // 0x211a88: "data"
extern const char g_netTransPackageInfoFmt[];     // 0x211b04: "Package info %d files %d bytes"
extern const char g_netTransUnpackingFileFmt[];   // 0x211ae4: "Unpacking file %s : [%d -> %d]"
extern const char g_netTransPathSeparator[];      // 0x211a5c: "\\"
extern const char g_netTransCreateFileErrorFmt[]; // 0x211ac8: "Could not create file %s"
extern const char g_netTransDecompressErrorMsg[]; // 0x211aac: "Error during decompression"
extern const char g_netTransWriteErrorMsg[];      // 0x211a98: "Error writing file"
}

struct NetTransPackageHeader {
    int fileCount;
    int totalBytes;
};

struct NetTransFileHeader {
    char fileName[MAX_PATH];
    unsigned long uncompressedSize;
    unsigned long compressedSize;
};

extern "C" int __fastcall NetTrans_UnpackageFiles(const char *dir, void *data) {
    NetTransPackageHeader *header;
    NetTransFileHeader *fileHeader;
    char filePath[MAX_PATH];
    HANDLE fileHandle;
    unsigned long destLen;
    void *uncompBuffer;
    DWORD bytesWritten;

    if (!dir) {
        DR_ASSERT_FILE_AT(608, g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c", g_netTransAssertDir, "dir");
    }
    if (!data) {
        DR_ASSERT_FILE_AT(609, g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c", g_netTransAssertData, "data");
    }

    header = (NetTransPackageHeader *)data;
    data = (unsigned char *)data + sizeof(NetTransPackageHeader);

    g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
    g_reportLine = 617;
    Game_Report(0x8000,
                DR_STR(g_netTransPackageInfoFmt, "Package info %d files %d bytes"),
                header->fileCount,
                header->totalBytes);

    while (header->fileCount--) {
        fileHeader = (NetTransFileHeader *)data;
        data = (unsigned char *)data + sizeof(NetTransFileHeader);

        g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
        g_reportLine = 626;
        Game_Report(0x8000,
                    DR_STR(g_netTransUnpackingFileFmt, "Unpacking file %s : [%d -> %d]"),
                    fileHeader->fileName,
                    fileHeader->compressedSize,
                    fileHeader->uncompressedSize);

        strcpy(filePath, dir);
        strcat(filePath, DR_STR(g_netTransPathSeparator, "\\"));
        strcat(filePath, fileHeader->fileName);

        fileHandle = CreateFileA(filePath, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
        if (fileHandle == INVALID_HANDLE_VALUE) {
            g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
            g_reportLine = 644;
            Game_Report(1,
                        DR_STR(g_netTransCreateFileErrorFmt, "Could not create file %s"),
                        filePath);
            return 0;
        }

        destLen = fileHeader->uncompressedSize;
        uncompBuffer = Game_Allocate(destLen + 0x100);
        if (uncompress(uncompBuffer, &destLen, data, fileHeader->compressedSize) != 0) {
            g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
            g_reportLine = 654;
            Game_Report(1, DR_STR(g_netTransDecompressErrorMsg, "Error during decompression"));
            return 0;
        }

        if (!WriteFile(fileHandle, uncompBuffer, fileHeader->uncompressedSize, &bytesWritten, NULL)) {
            g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
            g_reportLine = 660;
            Game_Report(1, DR_STR(g_netTransWriteErrorMsg, "Error writing file"));
            return 0;
        }

        Game_FreeSlot(&uncompBuffer);
        CloseHandle(fileHandle);

        data = (unsigned char *)data + fileHeader->compressedSize;
    }

    g_netTransReceiveComplete = 1;
    return 1;
}
