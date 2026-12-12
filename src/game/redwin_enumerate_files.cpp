// LP64 override for src/redwin_enumerate_files.cpp (RVA 0x18c390).
// Uses fixed-width uint32_t fields in RedwinFindDataA so cFileName sits at
// Win32 offset +44 (matching port/win32_compat.cpp FindFirstFileA/FindNextFileA)
// instead of LP64 8-byte unsigned long offset +88.

#include <stdint.h>

extern "C" {

typedef struct RedwinFileTime {
    uint32_t dwLowDateTime;
    uint32_t dwHighDateTime;
} RedwinFileTime;

typedef struct RedwinFindDataA {
    uint32_t dwFileAttributes;
    RedwinFileTime ftCreationTime;
    RedwinFileTime ftLastAccessTime;
    RedwinFileTime ftLastWriteTime;
    uint32_t nFileSizeHigh;
    uint32_t nFileSizeLow;
    uint32_t dwReserved0;
    uint32_t dwReserved1;
    char cFileName[260];
    char cAlternateFileName[14];
} RedwinFindDataA;

typedef void (__fastcall *RedwinEnumFileCallback)(
    const char *fileName,
    unsigned int flags,
    unsigned long isDirectory,
    void *userData);

__declspec(dllimport) void * __stdcall FindFirstFileA(
    const char *lpFileName,
    RedwinFindDataA *lpFindFileData);

__declspec(dllimport) int __stdcall FindNextFileA(
    void *hFindFile,
    RedwinFindDataA *lpFindFileData);

__declspec(dllimport) int __stdcall FindClose(
    void *hFindFile);

void __fastcall Redwin_EnumerateFiles(
    RedwinEnumFileCallback callback,
    const char *pattern,
    unsigned int flags,
    void *userData)
{
    RedwinFindDataA findData;
    void *handle = FindFirstFileA(pattern, &findData);
    if (handle != (void *)-1) {
        do {
            callback(findData.cFileName, flags, findData.dwFileAttributes & 0x10UL, userData);
        } while (FindNextFileA(handle, &findData));
        FindClose(handle);
    }
}

} // extern "C"
