// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x27990, 0x27af9) (361 bytes).
// Provisional symbol: provisional_sub_27990 -> Debug_ReallocateTracked.
// Source clues: D:\Dev\Projects\DarkReign\Debug.c (lines 1630, 1638).
// Independent reconstruction; names and layouts follow existing Debug TU conventions.

#include <string.h>

#include "game_error.h"
#include "game_report.h"
#include "retail_strings.h"
#include "debug_allocation_record.h"

extern "C" {
extern const char g_gameAssertFormat[];
extern const char g_debugReallocNewSizeExpr[];
extern const char g_debugReallocOldMemExpr[];
extern const char g_debugReallocCorruptedMsg[];
extern const char g_debugReallocAlwaysFalseExpr[];
extern const char g_debugReallocCorruptedSourceFile[];
extern const char g_debugReallocTag[];
extern const char g_debugReallocNewMemExpr[];
extern const char g_debugReallocNewMemSourceFile[];

int __fastcall Debug_ValidateAllocationGuards(const DebugAllocationRecord *record, const char *file, int line);
int __fastcall Debug_CheckTrackedPayloadGuards(const DebugAllocationRecord *record, const char *file, int line);
void *__fastcall Debug_AllocateTracked(int size, const char *tag, const char *file, int line);
void __fastcall Debug_FreeTracked(void *payload, const char *file, int line);
}

extern "C" void *__fastcall Debug_ReallocateTracked(void *oldMem, int newSize, const char *file, int line)
{
    if (!newSize) {
        g_errorFile = file;
        g_errorLine = line;
        Game_Error(4, DR_STR(g_gameAssertFormat, "ASSERT (%s)"),
                   DR_STR(g_debugReallocNewSizeExpr, "new_size"));
    }

    if (!oldMem) {
        g_errorFile = file;
        g_errorLine = line;
        Game_Error(4, DR_STR(g_gameAssertFormat, "ASSERT (%s)"),
                   DR_STR(g_debugReallocOldMemExpr, "old_mem"));
    }

    DebugAllocationRecord *record = reinterpret_cast<DebugAllocationRecord *>(
        static_cast<unsigned char *>(oldMem) - sizeof(DebugAllocationRecord));
    int oldSize = record->size54;

    if (!Debug_ValidateAllocationGuards(record, file, line)) {
        g_reportFile = file;
        g_reportLine = line;
        Game_Report(1, DR_STR(g_debugReallocCorruptedMsg,
                              "(Realloc)   Re-allocate unallocated or corrupted memory"));

        g_errorFile = DR_STR(g_debugReallocCorruptedSourceFile,
                             "D:\\Dev\\Projects\\DarkReign\\Debug.c");
        g_errorLine = 1630;
        Game_Error(4, DR_STR(g_gameAssertFormat, "ASSERT (%s)"),
                   DR_STR(g_debugReallocAlwaysFalseExpr, "1 == 0"));
    }

    Debug_CheckTrackedPayloadGuards(record, file, line);

    void *newMem = Debug_AllocateTracked(newSize, DR_STR(g_debugReallocTag, "REALLOC"), file, line);
    if (!newMem) {
        g_errorFile = DR_STR(g_debugReallocNewMemSourceFile,
                             "D:\\Dev\\Projects\\DarkReign\\Debug.c");
        g_errorLine = 1638;
        Game_Error(4, DR_STR(g_gameAssertFormat, "ASSERT (%s)"),
                   DR_STR(g_debugReallocNewMemExpr, "new_mem"));
    }

    int copySize = (oldSize < newSize) ? oldSize : newSize;
    int copied = 0;
    unsigned char *src = static_cast<unsigned char *>(oldMem);
    unsigned char *dst = static_cast<unsigned char *>(newMem);
    for (; copied < copySize; ++copied) {
        *dst++ = *src++;
    }
    if (copied < newSize) {
        memset(dst, 0x66, newSize - copied);
    }

    Debug_FreeTracked(oldMem, file, line);
    return newMem;
}
