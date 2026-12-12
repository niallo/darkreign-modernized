// Retail routine at decoded GOG 2.1.0.46 DKREIGN.EXE RVA 0x18be30..0x18bed0 (160 bytes).
// Queue symbol: provisional_sub_18be30 (semantic name: @Redwin_MapFileReadOnly@8).
// Opens a file read-only via CreateFileA, queries its size, creates a read-only
// file mapping, and maps a read-only view into the caller-provided descriptor.
// Returns 1 on success, or cleans up any opened handles and returns 0 on failure.

struct RedwinMappedFile {
    void *file;
    void *mapping;
    void *view;
    unsigned long size;
};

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

int __fastcall Redwin_MapFileReadOnly(RedwinMappedFile *mapped, const char *filePath) {
    mapped->view = 0;
    mapped->file = CreateFileA(
        filePath,
        0x80000000UL,
        1,
        0,
        3,
        0x80,
        0);
    if (mapped->file == (void *)-1) {
        return 0;
    }

    mapped->size = GetFileSize(mapped->file, 0);
    mapped->mapping = CreateFileMappingA(
        mapped->file,
        0,
        2,
        0,
        mapped->size,
        0);
    if (mapped->mapping != 0) {
        mapped->view = MapViewOfFile(
            mapped->mapping,
            4,
            0,
            0,
            mapped->size);
        if (mapped->view != 0) {
            return 1;
        }
        CloseHandle(mapped->mapping);
    }

    CloseHandle(mapped->file);
    return 0;
}
}
