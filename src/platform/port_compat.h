#ifndef DR_PORT_COMPAT_H
#define DR_PORT_COMPAT_H

/*
 * Force-included compatibility header for native 64-bit builds.
 * Neutralizes MSVC/i386 calling conventions and attributes, overrides DR_STR
 * so string literals resolve directly without external retail .data bindings,
 * and provides MSVC CRT shims on POSIX.
 */

#ifndef DR_PORT_NATIVE
#define DR_PORT_NATIVE 1
#endif

#ifndef DR_PORT_LP64
#define DR_PORT_LP64 1
#endif

#include <ctype.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#ifdef _WIN32
#include <io.h>
#include <direct.h>
#undef _findfirst
#undef _findnext
#endif
#include "dr_types.h"
#include "legacy_api.h"
#if defined(__cplusplus)
static_assert(sizeof(void *) == 8 && sizeof(dr_iptr) == 8);
static_assert(sizeof(dr_long32) == 4 && sizeof(dr_ulong32) == 4);
#endif

/* Neutralize x86/MSVC calling conventions and attributes on non-Windows targets. */
#ifndef _WIN32
#ifndef __fastcall
#define __fastcall
#endif
#ifndef __stdcall
#define __stdcall
#endif
#ifndef __cdecl
#define __cdecl
#endif
#ifndef __thiscall
#define __thiscall
#endif
#ifndef __declspec
#define __declspec(x)
#endif
#endif
#ifndef WINAPI
#define WINAPI
#endif
#ifndef CALLBACK
#define CALLBACK
#endif
#ifndef APIENTRY
#define APIENTRY
#endif

/*
 * Intercept include/retail_strings.h so DR_STR / DR_ASSERT_* expand directly
 * to their verified string literals in native builds.
 */
#ifndef DR_RETAIL_STRINGS_H
#define DR_RETAIL_STRINGS_H
#define DR_STR(sym, literal) (literal)
#define DR_ASSERT_AT(line, file_sym, cond_sym, cond_literal) \
    Game_Assert((line), (file_sym), (cond_literal))
#define DR_ASSERT_FILE_AT(line, file_sym, file_literal, cond_sym, cond_literal) \
    Game_Assert((line), (file_literal), (cond_literal))
#endif

/* Minimal Win32 base types for TUs that reference them without <windows.h>. */
#ifndef DR_PORT_NO_WIN32_TYPES
typedef uint8_t   BYTE;
typedef uint16_t  WORD;
typedef uint32_t  DWORD;
typedef int32_t   LONG;
typedef uint32_t  ULONG;
typedef uint32_t  UINT;
typedef int32_t   BOOL;
typedef int32_t   HRESULT;
typedef uintptr_t WPARAM;
typedef intptr_t  LPARAM;
typedef intptr_t  LRESULT;
typedef void     *HANDLE;
typedef void     *HWND;
typedef void     *HINSTANCE;
typedef void     *HMODULE;
typedef void     *HDC;
typedef void     *HGLOBAL;

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif
#ifndef MAX_PATH
#define MAX_PATH 260
#endif

#ifndef DR_WIN32_GEOM_DEFINED
#define DR_WIN32_GEOM_DEFINED
typedef struct tagRECT {
    LONG left;
    LONG top;
    LONG right;
    LONG bottom;
} RECT;

typedef struct tagPOINT {
    LONG x;
    LONG y;
} POINT;
#endif
#endif /* DR_PORT_NO_WIN32_TYPES */

/* MSVC CRT string and I/O compatibility shims. */
#ifndef _WIN32

#define _stricmp  strcasecmp
#define _strcmpi  strcasecmp
#define _strnicmp strncasecmp
#define _strdup   strdup
#define _fileno   fileno
#define _close    close
#define _read     read
#define _write    write
#define _stat     stat

/* MSVC <ctype.h> bitmask constants and __max / __min macros */
#ifndef _UPPER
#define _UPPER   0x01
#define _LOWER   0x02
#define _DIGIT   0x04
#define _SPACE   0x08
#define _PUNCT   0x10
#define _CONTROL 0x20
#define _BLANK   0x40
#define _HEX     0x80
#define _ALPHA   (0x0100 | _UPPER | _LOWER)
#endif
#ifndef __max
#define __max(a, b) (((a) > (b)) ? (a) : (b))
#endif
#ifndef __min
#define __min(a, b) (((a) < (b)) ? (a) : (b))
#endif
static inline int _isctype(int c, int mask) {
    unsigned char uc = (unsigned char)c;
    int r = 0;
    if ((mask & _UPPER)   && isupper(uc)) r |= _UPPER;
    if ((mask & _LOWER)   && islower(uc)) r |= _LOWER;
    if ((mask & _DIGIT)   && isdigit(uc)) r |= _DIGIT;
    if ((mask & _SPACE)   && isspace(uc)) r |= _SPACE;
    if ((mask & _PUNCT)   && ispunct(uc)) r |= _PUNCT;
    if ((mask & _CONTROL) && iscntrl(uc)) r |= _CONTROL;
    if ((mask & _BLANK)   && (uc == ' ' || uc == '\t')) r |= _BLANK;
    if ((mask & _HEX)     && isxdigit(uc)) r |= _HEX;
    if ((mask & 0x0100)   && isalpha(uc)) r |= 0x0100;
    return r;
}

#ifdef __cplusplus
extern "C" {
#endif
extern const unsigned short *const _pctype;
#ifdef __cplusplus
}
#endif

#ifndef _A_NORMAL
#define _A_NORMAL 0x00
#define _A_RDONLY 0x01
#define _A_HIDDEN 0x02
#define _A_SYSTEM 0x04
#define _A_SUBDIR 0x10
#define _A_ARCH   0x20
#endif

#ifndef _MAX_DRIVE
#define _MAX_DRIVE 3
#define _MAX_DIR   256
#define _MAX_FNAME 256
#define _MAX_EXT   256
#define _MAX_PATH  260
#endif

struct _finddata_t {
    unsigned attrib;
    time_t   time_create;
    time_t   time_access;
    time_t   time_write;
    uint32_t size;
    char     name[260];
};

#endif /* !_WIN32 */

#ifdef __cplusplus
extern "C" {
#endif

char *dr_strlwr(char *s);
char *dr_strupr(char *s);
char *dr_itoa(int value, char *buf, int radix);
void  dr_splitpath(const char *path, char *drive, char *dir, char *fname, char *ext);
void  dr_makepath(char *path, const char *drive, const char *dir, const char *fname, const char *ext);

intptr_t dr_findfirst(const char *filespec, struct _finddata_t *fileinfo);
int      dr_findnext(intptr_t handle, struct _finddata_t *fileinfo);
int      dr_findclose(intptr_t handle);

int dr_access(const char *path, int mode);
int dr_unlink(const char *path);
int dr_mkdir(const char *path);
int dr_rmdir(const char *path);
FILE *dr_vfs_fopen(const char *path, const char *mode);

#ifdef __cplusplus
}
#endif

#ifndef DR_PORT_NO_FOPEN_REDIRECT
#define fopen      dr_vfs_fopen
#endif

#define _strlwr    dr_strlwr
#define _strupr    dr_strupr
#define _itoa      dr_itoa
#define _splitpath dr_splitpath
#define _makepath  dr_makepath
#define _findfirst dr_findfirst
#define _findnext  dr_findnext
#define _findclose dr_findclose
#define _access    dr_access
#define _unlink    dr_unlink
#define _mkdir     dr_mkdir
#define _rmdir     dr_rmdir


#endif /* DR_PORT_COMPAT_H */
