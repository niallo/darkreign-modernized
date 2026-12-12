// Retail routine at decoded GOG 2.1.0.46 DKREIGN.EXE RVA 0x18bed0..0x18c05a (394 bytes).
// Queue symbol: @sub_18bed0@4 (semantic name: @Redwin_OpenResourceArchives@4).
// Copies the RedWin resource index path, memory-maps the index file into
// g_redwinResourceIndex, then replaces the trailing extension character with
// 'd' and memory-maps the paired resource data file into g_redwinResourceData.

#include <string.h>

extern "C" {
__declspec(dllimport) void * __stdcall CreateFileA(
    const char *lpFileName,
    unsigned long dwDesiredAccess,
    unsigned long dwShareMode,
    void *lpSecurityAttributes,
    unsigned long dwCreationDisposition,
    unsigned long dwFlagsAndAttributes,
    void *hTemplateFile); // RVA 0x36856c (__imp__CreateFileA@28)

__declspec(dllimport) unsigned long __stdcall GetFileSize(
    void *hFile,
    unsigned long *lpFileSizeHigh); // RVA 0x368570 (__imp__GetFileSize@8)

__declspec(dllimport) void * __stdcall CreateFileMappingA(
    void *hFile,
    void *lpFileMappingAttributes,
    unsigned long flProtect,
    unsigned long dwMaximumSizeHigh,
    unsigned long dwMaximumSizeLow,
    const char *lpName); // RVA 0x368574 (__imp__CreateFileMappingA@24)

__declspec(dllimport) void * __stdcall MapViewOfFile(
    void *hFileMappingObject,
    unsigned long dwDesiredAccess,
    unsigned long dwFileOffsetHigh,
    unsigned long dwFileOffsetLow,
    unsigned long dwNumberOfBytesToMap); // RVA 0x368578 (__imp__MapViewOfFile@20)

__declspec(dllimport) int __stdcall CloseHandle(
    void *hObject); // RVA 0x3685b4 (__imp__CloseHandle@4)

extern void *g_redwinResourceIndexFile;       // RVA 0x20f4d0
extern void *g_redwinResourceIndexMapping;    // RVA 0x20f4d4
extern void *g_redwinResourceIndex;           // RVA 0x20f4d8 (_g_redwinResourceIndex)
extern unsigned long g_redwinResourceIndexSize; // RVA 0x20f4dc

extern void *g_redwinResourceDataFile;        // RVA 0x20f4e0
extern void *g_redwinResourceDataMapping;     // RVA 0x20f4e4
extern void *g_redwinResourceData;            // RVA 0x20f4e8 (_g_redwinResourceData)
extern unsigned long g_redwinResourceDataSize;  // RVA 0x20f4ec

void __fastcall Redwin_OpenResourceArchives(const char *indexPath) {
    char archivePath[256];

    strcpy(archivePath, indexPath);

    g_redwinResourceIndex = 0;
    g_redwinResourceIndexFile = CreateFileA(
        archivePath,
        0x80000000UL,
        1,
        0,
        3,
        0x80,
        0);
    if (g_redwinResourceIndexFile != (void *)-1) {
        g_redwinResourceIndexSize = GetFileSize(g_redwinResourceIndexFile, 0);
        g_redwinResourceIndexMapping = CreateFileMappingA(
            g_redwinResourceIndexFile,
            0,
            2,
            0,
            g_redwinResourceIndexSize,
            0);
        if (g_redwinResourceIndexMapping != 0) {
            g_redwinResourceIndex = MapViewOfFile(
                g_redwinResourceIndexMapping,
                4,
                0,
                0,
                g_redwinResourceIndexSize);
            if (g_redwinResourceIndex != 0) {
                goto open_data_file;
            }
            CloseHandle(g_redwinResourceIndexMapping);
        }
        CloseHandle(g_redwinResourceIndexFile);
    }

open_data_file:
    archivePath[strlen(archivePath) - 1] = 'd';

    g_redwinResourceData = 0;
    g_redwinResourceDataFile = CreateFileA(
        archivePath,
        0x80000000UL,
        1,
        0,
        3,
        0x80,
        0);
    if (g_redwinResourceDataFile != (void *)-1) {
        g_redwinResourceDataSize = GetFileSize(g_redwinResourceDataFile, 0);
        g_redwinResourceDataMapping = CreateFileMappingA(
            g_redwinResourceDataFile,
            0,
            2,
            0,
            g_redwinResourceDataSize,
            0);
        if (g_redwinResourceDataMapping != 0) {
            g_redwinResourceData = MapViewOfFile(
                g_redwinResourceDataMapping,
                4,
                0,
                0,
                g_redwinResourceDataSize);
            if (g_redwinResourceData != 0) {
                return;
            }
            CloseHandle(g_redwinResourceDataMapping);
        }
        CloseHandle(g_redwinResourceDataFile);
    }
}
}
