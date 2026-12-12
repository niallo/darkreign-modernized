// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x87c50, 0x87c9d) (77 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Existing binding / semantic name: @Packman_CrcClass@4 (D:\Dev\Projects\DarkReign\packman.c).
// Caller at 0x18e2f9 passes &g_packClass and stores the returned CRC32.
// Note: Retail Packman_CrcClass omits `archive = archive->next;` inside the
// `while (archive)` loop (esi is never updated between 0x87c7e and 0x87c96);
// this reconstruction preserves the exact retail loop behavior.
// Compiler profile: vc42-squad.

#include "pack.h"
#include "packman.h"
#include "packman_internal.h"
#include "retail_strings.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *expr);
const char *__fastcall Pack_GetPath(int handle);
unsigned long __fastcall Crc32_UpdateFile(unsigned long crc, const char *path);

extern const char g_packmanCrcAssertExpr[]; // RVA 0x1eb7b8 ("pclass")
extern const char g_packmanCrcAssertFile[]; // RVA 0x1eb7c0 ("D:\\Dev\\Projects\\DarkReign\\packman.c")
}

extern "C" unsigned long __fastcall Packman_CrcClass(const PackClass *pclass) {
    if (!pclass) {
        DR_ASSERT_FILE_AT(
            725,
            g_packmanCrcAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\packman.c",
            g_packmanCrcAssertExpr,
            "pclass");
    }

    unsigned long crc = 0;
    PackArchive *archive = g_packClassSlots[pclass->handle].archives;
    while (archive) {
        const char *path = Pack_GetPath(archive->handle);
        if (path) {
            crc = Crc32_UpdateFile(crc, path);
        }
    }
    return crc;
}
