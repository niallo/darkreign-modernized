// LP64 override for src/debug.cpp (Game_Allocate, Game_AllocateZeroed, Game_DuplicateString).
// Zero-initializes Game_Allocate via calloc so LP64 struct padding and legacy
// callers that assume zeroed allocations behave deterministically under -O3 Release.
#include "game_error.h"

#include <stdlib.h>
#include <string.h>

extern "C" {
extern const char g_debugAllocSourceFile[] = "D:\\Dev\\Projects\\DarkReign\\Debug.c";
extern const char g_debugZeroAllocSourceFile[] = "D:\\Dev\\Projects\\DarkReign\\Debug.c";
extern const char g_debugDuplicateSourceFile[] = "D:\\Dev\\Projects\\DarkReign\\Debug.c";
extern const char g_debugAllocError[] = "";
extern const char g_debugZeroAllocError[] = "";
extern const char g_debugDuplicateError[] = "";
}

extern "C" void *__fastcall Game_Allocate(unsigned size) {
    void *allocation = calloc(1, size ? size : 1);
    if (!allocation) {
        g_errorFile = g_debugAllocSourceFile;
        g_errorLine = 91;
        return reinterpret_cast<void *>(Game_Error(3, g_debugAllocError));
    }
    return allocation;
}

extern "C" void *__fastcall Game_AllocateZeroed(unsigned count, unsigned size) {
    void *allocation = calloc(count ? count : 1, size ? size : 1);
    if (!allocation) {
        g_errorFile = g_debugZeroAllocSourceFile;
        g_errorLine = 103;
        return reinterpret_cast<void *>(Game_Error(3, g_debugZeroAllocError));
    }
    return allocation;
}

extern "C" char *__fastcall Game_DuplicateString(const char *text) {
    char *copy = _strdup(text);
    if (!copy) {
        g_errorFile = g_debugDuplicateSourceFile;
        g_errorLine = 115;
        return reinterpret_cast<char *>(Game_Error(3, g_debugDuplicateError));
    }
    return copy;
}

extern "C" void __fastcall Game_FreeSlot(void *slot) {
    void **allocation = static_cast<void **>(slot);
    free(*allocation);
    *allocation = 0;
}
