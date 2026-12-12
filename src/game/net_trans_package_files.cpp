// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA 0x194fc0..0x1953ca (1034 bytes).
// Reconstructed ActivLink/Net_trans.c routine: NetTrans_PackageFiles (lines 474..595).
// Compiled with vc42-omit-frame-pointer (/O2 /Oy; EBP is used as a general-purpose register).

#include <string.h>
#include "game_report.h"
#include "retail_strings.h"

struct NetTransPackageHeader {
    unsigned int fileCount;      // +0x00: number of packaged files
    unsigned int dataSize;       // +0x04: total payload bytes following this header
};

struct NetTransFileHeader {
    char filename[260];          // +0x000: relative filename copied from double-NUL file list
    unsigned int rawSize;        // +0x104: uncompressed file size in bytes
    unsigned int compressedSize; // +0x108: zlib-compressed payload size in bytes
};

extern "C" {
// Existing claimed / bound symbols:
void __fastcall Game_Assert(int line, const char *file, const char *condition); // 0x28740 (@Game_Assert@12)
void *__fastcall Game_Allocate(unsigned int size);                              // 0x26220 (@Game_Allocate@4)
void __fastcall Game_FreeSlot(void **slot);                                     // 0x262e0 (@Game_FreeSlot@4)
__declspec(dllimport) int __stdcall CloseHandle(void *handle);                  // 0x3685b4 (__imp__CloseHandle@4)
extern const char g_netTransSourceFile[];                                       // 0x2117a4: "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c"

// Unbound Win32 IAT imports (proposed bindings):
__declspec(dllimport) void *__stdcall CreateFileA(
    const char *lpFileName,
    unsigned long dwDesiredAccess,
    unsigned long dwShareMode,
    void *lpSecurityAttributes,
    unsigned long dwCreationDisposition,
    unsigned long dwFlagsAndAttributes,
    void *hTemplateFile);                                                       // 0x36856c (__imp__CreateFileA@28)
__declspec(dllimport) unsigned long __stdcall GetFileSize(
    void *hFile,
    unsigned long *lpFileSizeHigh);                                             // 0x368570 (__imp__GetFileSize@8)
__declspec(dllimport) int __stdcall ReadFile(
    void *hFile,
    void *lpBuffer,
    unsigned long nNumberOfBytesToRead,
    unsigned long *lpNumberOfBytesRead,
    void *lpOverlapped);                                                        // 0x368564 (__imp__ReadFile@20)

// Unbound direct callee (proposed binding):
// 0x195e80: zlib 1.0.4 compress(dest, destLen, source, sourceLen)
int __cdecl zlib_compress(void *dest, unsigned long *destLen, const void *source, unsigned long sourceLen);

// Unbound retail .data strings (proposed bindings):
extern const char g_netTransAssertDir[];          // 0x211980: "dir"
extern const char g_netTransAssertFiles[];        // 0x211a90: "files"
extern const char g_netTransAssertData[];         // 0x211a88: "data"
extern const char g_netTransAssertDataSize[];     // 0x211a7c: "datasize"
extern const char g_netTransInsufficientSpace[];  // 0x211a60: "Insuficient space in buffer"
extern const char g_netTransPathSeparator[];      // 0x211a5c: "\\"
extern const char g_netTransProcessingFmt[];      // 0x211a4c: "Processing %s"
extern const char g_netTransCompressingFmt[];     // 0x2119e8: "Compressing %13s [%06d -> %06d]"
extern const char g_netTransPackageSummaryFmt[];  // 0x2119cc: "Package : %d files %d bytes"
extern const char g_netTransErrorOpeningFile[];   // 0x211a38: "Error opening file"
extern const char g_netTransErrorReadingFile[];   // 0x211a24: "Error reading file"
extern const char g_netTransErrorCompressing[];   // 0x211a08: "Error during compression"
}

extern "C" int __fastcall NetTrans_PackageFiles(const char *dir, const char *files, void *data, unsigned int *datasize) {
    char fullPath[260];
    NetTransPackageHeader *header;
    NetTransFileHeader *fileHeader;
    char *nameCursor;
    void *fileHandle;
    unsigned long fileSize;
    void *fileBuffer;
    unsigned long bytesRead;
    unsigned long compressedSize;

    if (!dir) {
        DR_ASSERT_AT(474, g_netTransSourceFile, g_netTransAssertDir, "dir");
    }
    if (!files) {
        DR_ASSERT_AT(475, g_netTransSourceFile, g_netTransAssertFiles, "files");
    }
    if (!data) {
        DR_ASSERT_AT(476, g_netTransSourceFile, g_netTransAssertData, "data");
    }
    if (!datasize) {
        DR_ASSERT_AT(477, g_netTransSourceFile, g_netTransAssertDataSize, "datasize");
    }

    header = (NetTransPackageHeader *)data;
    data = (char *)data + sizeof(NetTransPackageHeader);
    if (*datasize < sizeof(NetTransPackageHeader)) {
        g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
        g_reportLine = 486;
        Game_Report(1, DR_STR(g_netTransInsufficientSpace, "Insuficient space in buffer"));
        return 0;
    }
    *datasize -= sizeof(NetTransPackageHeader);

    header->fileCount = 0;
    header->dataSize = 0;

    while (*files != '\0') {
        fileHeader = (NetTransFileHeader *)data;
        data = (char *)data + sizeof(NetTransFileHeader);
        if (*datasize < sizeof(NetTransFileHeader)) {
            g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
            g_reportLine = 511;
            Game_Report(1, DR_STR(g_netTransInsufficientSpace, "Insuficient space in buffer"));
            return 0;
        }
        *datasize -= sizeof(NetTransFileHeader);
        header->dataSize += sizeof(NetTransFileHeader);

        nameCursor = fileHeader->filename;
        do {
            *nameCursor++ = *files++;
        } while (*files != '\0');
        files++;
        *nameCursor = '\0';

        strcpy(fullPath, dir);
        strcat(fullPath, DR_STR(g_netTransPathSeparator, "\\"));
        strcat(fullPath, fileHeader->filename);

        g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
        g_reportLine = 540;
        Game_Report(0x8000, DR_STR(g_netTransProcessingFmt, "Processing %s"), fullPath);

        fileHandle = CreateFileA(fullPath, 0x80000000UL, 0, 0, 3, 0x80, 0);
        if (fileHandle == (void *)-1) {
            g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
            g_reportLine = 546;
            Game_Report(1, DR_STR(g_netTransErrorOpeningFile, "Error opening file"));
            return 0;
        }

        fileSize = GetFileSize(fileHandle, 0);
        fileBuffer = Game_Allocate(fileSize);

        if (!ReadFile(fileHandle, fileBuffer, fileSize, &bytesRead, 0)) {
            g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
            g_reportLine = 555;
            Game_Report(1, DR_STR(g_netTransErrorReadingFile, "Error reading file"));
            return 0;
        }

        compressedSize = *datasize;
        if (zlib_compress(data, &compressedSize, fileBuffer, fileSize) != 0) {
            g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
            g_reportLine = 564;
            Game_Report(1, DR_STR(g_netTransErrorCompressing, "Error during compression"));
            return 0;
        }

        fileHeader->compressedSize = compressedSize;
        fileHeader->rawSize = fileSize;

        g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
        g_reportLine = 572;
        Game_Report(0x8000,
                    DR_STR(g_netTransCompressingFmt, "Compressing %13s [%06d -> %06d]"),
                    fileHeader->filename,
                    fileSize,
                    compressedSize);

        Game_FreeSlot(&fileBuffer);
        CloseHandle(fileHandle);

        data = (char *)data + compressedSize;
        if (*datasize < compressedSize) {
            g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
            g_reportLine = 582;
            Game_Report(1, DR_STR(g_netTransInsufficientSpace, "Insuficient space in buffer"));
            return 0;
        }
        *datasize -= compressedSize;

        header->fileCount++;
        header->dataSize += compressedSize;
    }

    g_reportFile = DR_STR(g_netTransSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_trans.c");
    g_reportLine = 595;
    Game_Report(0x8000,
                DR_STR(g_netTransPackageSummaryFmt, "Package : %d files %d bytes"),
                header->fileCount,
                header->dataSize);

    *datasize = header->dataSize + sizeof(NetTransPackageHeader);
    return 1;
}
