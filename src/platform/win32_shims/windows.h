#ifndef DR_PORT_WIN32_SHIM_WINDOWS_H
#define DR_PORT_WIN32_SHIM_WINDOWS_H

#include "port_compat.h"

#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef const char *LPCSTR;
typedef char *LPSTR;
typedef const void *LPCVOID;
typedef void *LPVOID;
typedef uint32_t *LPDWORD;
typedef uint16_t *LPWORD;
typedef uint8_t *LPBYTE;
typedef int32_t *LPLONG;
typedef uint32_t COLORREF;
typedef uint32_t WCHAR;
typedef void *HICON;
typedef void *HCURSOR;
typedef void *HBRUSH;
typedef void *HMENU;
typedef void *HFONT;
typedef void *HBITMAP;
typedef void *HPALETTE;
typedef void *HRGN;
typedef void *HGDIOBJ;
typedef void *FARPROC;
typedef void *LPSECURITY_ATTRIBUTES;
typedef void *LPOVERLAPPED;
typedef uint32_t (__stdcall *LPTHREAD_START_ROUTINE)(LPVOID);
typedef LRESULT (__stdcall *WNDPROC)(HWND, UINT, WPARAM, LPARAM);

typedef struct _GUID {
    uint32_t Data1;
    uint16_t Data2;
    uint16_t Data3;
    uint8_t  Data4[8];
} GUID;
typedef GUID IID;
typedef const GUID *REFIID;
typedef const GUID *REFGUID;

typedef struct IUnknown {
    const void *lpVtbl;
} IUnknown;

typedef union _LARGE_INTEGER {
    struct {
        DWORD LowPart;
        LONG  HighPart;
    };
    int64_t QuadPart;
} LARGE_INTEGER;

typedef struct _CRITICAL_SECTION {
    void *opaque[8];
} CRITICAL_SECTION, *LPCRITICAL_SECTION;

typedef struct _FILETIME {
    DWORD dwLowDateTime;
    DWORD dwHighDateTime;
} FILETIME;

typedef struct _WIN32_FIND_DATAA {
    DWORD    dwFileAttributes;
    FILETIME ftCreationTime;
    FILETIME ftLastAccessTime;
    FILETIME ftLastWriteTime;
    DWORD    nFileSizeHigh;
    DWORD    nFileSizeLow;
    DWORD    dwReserved0;
    DWORD    dwReserved1;
    char     cFileName[MAX_PATH];
    char     cAlternateFileName[14];
} WIN32_FIND_DATAA, WIN32_FIND_DATA, *LPWIN32_FIND_DATAA;

typedef struct tagMSG {
    HWND   hwnd;
    UINT   message;
    WPARAM wParam;
    LPARAM lParam;
    DWORD  time;
    POINT  pt;
} MSG, *LPMSG;

typedef struct tagPALETTEENTRY {
    BYTE peRed;
    BYTE peGreen;
    BYTE peBlue;
    BYTE peFlags;
} PALETTEENTRY, *LPPALETTEENTRY;

typedef struct tagRGBQUAD {
    BYTE rgbBlue;
    BYTE rgbGreen;
    BYTE rgbRed;
    BYTE rgbReserved;
} RGBQUAD;

typedef struct _OSVERSIONINFOA {
    DWORD dwOSVersionInfoSize;
    DWORD dwMajorVersion;
    DWORD dwMinorVersion;
    DWORD dwBuildNumber;
    DWORD dwPlatformId;
    char  szCSDVersion[128];
} OSVERSIONINFOA, OSVERSIONINFO, *LPOSVERSIONINFOA;

typedef struct _SYSTEM_INFO {
    DWORD  dwOemId;
    DWORD  dwPageSize;
    LPVOID lpMinimumApplicationAddress;
    LPVOID lpMaximumApplicationAddress;
    uintptr_t dwActiveProcessorMask;
    DWORD  dwNumberOfProcessors;
    DWORD  dwProcessorType;
    DWORD  dwAllocationGranularity;
    WORD   wProcessorLevel;
    WORD   wProcessorRevision;
} SYSTEM_INFO, *LPSYSTEM_INFO;

#ifndef INVALID_HANDLE_VALUE
#define INVALID_HANDLE_VALUE ((HANDLE)(intptr_t)-1)
#endif
#ifndef INVALID_FILE_ATTRIBUTES
#define INVALID_FILE_ATTRIBUTES ((DWORD)-1)
#endif
#ifndef FILE_ATTRIBUTE_READONLY
#define FILE_ATTRIBUTE_READONLY   0x00000001
#define FILE_ATTRIBUTE_HIDDEN     0x00000002
#define FILE_ATTRIBUTE_SYSTEM     0x00000004
#define FILE_ATTRIBUTE_DIRECTORY  0x00000010
#define FILE_ATTRIBUTE_ARCHIVE    0x00000020
#define FILE_ATTRIBUTE_NORMAL     0x00000080
#endif

#ifndef GENERIC_READ
#define GENERIC_READ              0x80000000u
#define GENERIC_WRITE             0x40000000u
#define FILE_SHARE_READ           0x00000001u
#define FILE_SHARE_WRITE          0x00000002u
#define CREATE_NEW                1
#define CREATE_ALWAYS             2
#define OPEN_EXISTING             3
#define OPEN_ALWAYS               4
#define TRUNCATE_EXISTING         5
#define PAGE_READONLY             0x02
#define PAGE_READWRITE            0x04
#define FILE_MAP_READ             0x0004
#define FILE_MAP_WRITE            0x0002
#define INFINITE                  0xFFFFFFFFu
#define WAIT_OBJECT_0             0x00000000u
#define WAIT_TIMEOUT              0x00000102u
#endif

#ifndef MB_OK
#define MB_OK                     0x00000000u
#define MB_OKCANCEL               0x00000001u
#define MB_YESNO                  0x00000004u
#define MB_ICONHAND               0x00000010u
#define MB_ICONERROR              MB_ICONHAND
#define MB_ICONQUESTION           0x00000020u
#define MB_ICONEXCLAMATION        0x00000030u
#define MB_ICONWARNING            MB_ICONEXCLAMATION
#define MB_ICONINFORMATION        0x00000040u
#define IDOK                      1
#define IDCANCEL                  2
#define IDYES                     6
#define IDNO                      7
#endif

#ifndef WM_NULL
#define WM_NULL                   0x0000
#define WM_DESTROY                0x0002
#define WM_ACTIVATE               0x0006
#define WM_QUIT                   0x0012
#define WM_ACTIVATEAPP            0x001C
#define WM_SETCURSOR              0x0020
#define WM_KEYDOWN                0x0100
#define WM_KEYUP                  0x0101
#define WM_CHAR                   0x0102
#define WM_SYSKEYDOWN             0x0104
#define WM_SYSCOMMAND             0x0112
#define WM_MOUSEMOVE              0x0200
#define WM_LBUTTONDOWN            0x0201
#define WM_LBUTTONUP              0x0202
#define WM_RBUTTONDOWN            0x0204
#define WM_RBUTTONUP              0x0205
#define WM_USER                   0x0400
#define PM_NOREMOVE               0x0000
#define PM_REMOVE                 0x0001
#define SC_SCREENSAVE             0xF140
#define SC_MONITORPOWER           0xF170
#define VK_MENU                   0x12
#define VK_F4                     0x73
#endif

#ifndef LOWORD
#define LOWORD(l) ((WORD)(((uintptr_t)(l)) & 0xffff))
#define HIWORD(l) ((WORD)((((uintptr_t)(l)) >> 16) & 0xffff))
#define LOBYTE(w) ((BYTE)(((uintptr_t)(w)) & 0xff))
#define HIBYTE(w) ((BYTE)((((uintptr_t)(w)) >> 8) & 0xff))
#endif

#ifndef RGB
#define RGB(r, g, b) ((COLORREF)(((BYTE)(r) | ((WORD)((BYTE)(g)) << 8)) | (((DWORD)(BYTE)(b)) << 16)))
#endif

#ifndef GMEM_FIXED
#define GMEM_FIXED    0x0000
#define GMEM_MOVEABLE 0x0002
#define GMEM_ZEROINIT 0x0040
#define CF_TEXT       1
#endif

#ifndef DRIVE_CDROM
#define DRIVE_UNKNOWN   0
#define DRIVE_NO_ROOT_DIR 1
#define DRIVE_REMOVABLE 2
#define DRIVE_FIXED     3
#define DRIVE_REMOTE    4
#define DRIVE_CDROM     5
#define DRIVE_RAMDISK   6
#endif

#ifndef VER_PLATFORM_WIN32_NT
#define VER_PLATFORM_WIN32_WINDOWS 1
#define VER_PLATFORM_WIN32_NT      2
#endif

#ifndef SW_HIDE
#define SW_HIDE            0
#define SW_SHOWNORMAL      1
#define SW_SHOWMINIMIZED   2
#define SW_SHOWMAXIMIZED   3
#define SW_SHOWNOACTIVATE  4
#define SW_SHOW            5
#define SW_MINIMIZE        6
#define SW_SHOWMINNOACTIVE 7
#define SW_SHOWNA          8
#define SW_RESTORE         9
#endif

/* Core Win32 function prototypes (implemented in port/ shims as needed). */
DWORD   GetLastError(void);
void    Sleep(DWORD dwMilliseconds);
DWORD   timeGetTime(void);
BOOL    QueryPerformanceCounter(LARGE_INTEGER *lpPerformanceCount);

void    InitializeCriticalSection(LPCRITICAL_SECTION lpCriticalSection);
void    DeleteCriticalSection(LPCRITICAL_SECTION lpCriticalSection);
void    EnterCriticalSection(LPCRITICAL_SECTION lpCriticalSection);
void    LeaveCriticalSection(LPCRITICAL_SECTION lpCriticalSection);

HANDLE  CreateEventA(LPSECURITY_ATTRIBUTES lpEventAttributes, BOOL bManualReset, BOOL bInitialState, LPCSTR lpName);
BOOL    SetEvent(HANDLE hEvent);
DWORD   WaitForSingleObject(HANDLE hHandle, DWORD dwMilliseconds);
HANDLE  CreateThread(LPSECURITY_ATTRIBUTES lpThreadAttributes, size_t dwStackSize, LPTHREAD_START_ROUTINE lpStartAddress, LPVOID lpParameter, DWORD dwCreationFlags, LPDWORD lpThreadId);
BOOL    CloseHandle(HANDLE hObject);

HANDLE  CreateFileA(LPCSTR lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode, LPSECURITY_ATTRIBUTES lpSecurityAttributes, DWORD dwCreationDisposition, DWORD dwFlagsAndAttributes, HANDLE hTemplateFile);
BOOL    ReadFile(HANDLE hFile, LPVOID lpBuffer, DWORD nNumberOfBytesToRead, LPDWORD lpNumberOfBytesRead, LPOVERLAPPED lpOverlapped);
BOOL    WriteFile(HANDLE hFile, LPCVOID lpBuffer, DWORD nNumberOfBytesToWrite, LPDWORD lpNumberOfBytesWritten, LPOVERLAPPED lpOverlapped);
DWORD   GetFileSize(HANDLE hFile, LPDWORD lpFileSizeHigh);
HANDLE  CreateFileMappingA(HANDLE hFile, LPSECURITY_ATTRIBUTES lpAttributes, DWORD flProtect, DWORD dwMaximumSizeHigh, DWORD dwMaximumSizeLow, LPCSTR lpName);
LPVOID  MapViewOfFile(HANDLE hFileMappingObject, DWORD dwDesiredAccess, DWORD dwFileOffsetHigh, DWORD dwFileOffsetLow, size_t dwNumberOfBytesToMap);
BOOL    UnmapViewOfFile(LPCVOID lpBaseAddress);

HANDLE  FindFirstFileA(LPCSTR lpFileName, LPWIN32_FIND_DATAA lpFindFileData);
BOOL    FindNextFileA(HANDLE hFindFile, LPWIN32_FIND_DATAA lpFindFileData);
BOOL    FindClose(HANDLE hFindFile);
BOOL    CreateDirectoryA(LPCSTR lpPathName, LPSECURITY_ATTRIBUTES lpSecurityAttributes);
BOOL    RemoveDirectoryA(LPCSTR lpPathName);
BOOL    DeleteFileA(LPCSTR lpFileName);
BOOL    SetFileAttributesA(LPCSTR lpFileName, DWORD dwFileAttributes);
DWORD   GetCurrentDirectoryA(DWORD nBufferLength, LPSTR lpBuffer);
DWORD   GetModuleFileNameA(HMODULE hModule, LPSTR lpFilename, DWORD nSize);
HMODULE GetModuleHandleA(LPCSTR lpModuleName);
HMODULE LoadLibraryA(LPCSTR lpLibFileName);
FARPROC GetProcAddress(HMODULE hModule, LPCSTR lpProcName);
BOOL    FreeLibrary(HMODULE hLibModule);

BOOL    GetVersionExA(LPOSVERSIONINFOA lpVersionInformation);
DWORD   GetVersion(void);
void    GetSystemInfo(LPSYSTEM_INFO lpSystemInfo);
BOOL    GetDiskFreeSpaceA(LPCSTR lpRootPathName, LPDWORD lpSectorsPerCluster, LPDWORD lpBytesPerSector, LPDWORD lpNumberOfFreeClusters, LPDWORD lpTotalNumberOfClusters);
DWORD   GetLogicalDrives(void);
UINT    GetDriveTypeA(LPCSTR lpRootPathName);
BOOL    GetVolumeInformationA(LPCSTR lpRootPathName, LPSTR lpVolumeNameBuffer, DWORD nVolumeNameSize, LPDWORD lpVolumeSerialNumber, LPDWORD lpMaximumComponentLength, LPDWORD lpFileSystemFlags, LPSTR lpFileSystemNameBuffer, DWORD nFileSystemNameSize);

UINT    GetPrivateProfileIntA(LPCSTR lpAppName, LPCSTR lpKeyName, int nDefault, LPCSTR lpFileName);
DWORD   GetPrivateProfileStringA(LPCSTR lpAppName, LPCSTR lpKeyName, LPCSTR lpDefault, LPSTR lpReturnedString, DWORD nSize, LPCSTR lpFileName);
BOOL    WritePrivateProfileStringA(LPCSTR lpAppName, LPCSTR lpKeyName, LPCSTR lpString, LPCSTR lpFileName);

int     MessageBoxA(HWND hWnd, LPCSTR lpText, LPCSTR lpCaption, UINT uType);
int     wsprintfA(LPSTR lpOut, LPCSTR lpFmt, ...);
BOOL    PeekMessageA(LPMSG lpMsg, HWND hWnd, UINT wMsgFilterMin, UINT wMsgFilterMax, UINT wRemoveMsg);
BOOL    TranslateMessage(const MSG *lpMsg);
LRESULT DispatchMessageA(const MSG *lpMsg);
BOOL    PostMessageA(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);
void    PostQuitMessage(int nExitCode);
LRESULT DefWindowProcA(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);
BOOL    GetCursorPos(POINT *lpPoint);
BOOL    SetCursorPos(int X, int Y);
int     ShowCursor(BOOL bShow);
HCURSOR SetCursor(HCURSOR hCursor);
short   GetKeyState(int nVirtKey);
BOOL    GetClientRect(HWND hWnd, RECT *lpRect);
BOOL    GetWindowRect(HWND hWnd, RECT *lpRect);
BOOL    ClientToScreen(HWND hWnd, POINT *lpPoint);
BOOL    SetRect(RECT *lprc, int xLeft, int yTop, int xRight, int yBottom);
BOOL    ShowWindow(HWND hWnd, int nCmdShow);
BOOL    UpdateWindow(HWND hWnd);
BOOL    SetForegroundWindow(HWND hWnd);
BOOL    IsIconic(HWND hWnd);
int     GetSystemMetrics(int nIndex);
HDC     GetDC(HWND hWnd);
int     ReleaseDC(HWND hWnd, HDC hDC);
int     GetDeviceCaps(HDC hdc, int index);
HGDIOBJ GetStockObject(int i);

HGLOBAL GlobalAlloc(UINT uFlags, size_t dwBytes);
LPVOID  GlobalLock(HGLOBAL hMem);
BOOL    GlobalUnlock(HGLOBAL hMem);
BOOL    OpenClipboard(HWND hWndNewOwner);
BOOL    CloseClipboard(void);
BOOL    EmptyClipboard(void);
HANDLE  GetClipboardData(UINT uFormat);
HANDLE  SetClipboardData(UINT uFormat, HANDLE hMem);

#define FindFirstFile  FindFirstFileA
#define FindNextFile   FindNextFileA
#define CreateFile     CreateFileA
#define CreateDirectory CreateDirectoryA
#define RemoveDirectory RemoveDirectoryA
#define DeleteFile     DeleteFileA
#define SetFileAttributes SetFileAttributesA
#define GetCurrentDirectory GetCurrentDirectoryA
#define GetModuleFileName GetModuleFileNameA
#define GetModuleHandle GetModuleHandleA
#define LoadLibrary    LoadLibraryA
#define GetPrivateProfileInt GetPrivateProfileIntA
#define GetPrivateProfileString GetPrivateProfileStringA
#define WritePrivateProfileString WritePrivateProfileStringA
#define MessageBox     MessageBoxA
#define wsprintf       wsprintfA

#ifdef __cplusplus
}
#endif

#endif /* DR_PORT_WIN32_SHIM_WINDOWS_H */
