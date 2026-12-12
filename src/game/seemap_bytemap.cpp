// LP64 override for src/seemap_bytemap.cpp (Bytemap_GetBytes).
// On LP64, BitmapBlock header is next(8) + previous(8) + id(4) + occupied(4) = 24 bytes
// (vs 16 bytes on i386).

#include <stddef.h>

struct Bytemap;

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_bytemapGetBytesCondition[] = "bytemap";
extern const char g_bytemapGetBytesFile[] = "D:\\Dev\\Projects\\DarkReign\\Seemap.c";
}

extern "C" unsigned char *__fastcall Bytemap_GetBytes(Bytemap *bytemap) {
    if (!bytemap)
        Game_Assert(183, g_bytemapGetBytesFile, g_bytemapGetBytesCondition);
    return reinterpret_cast<unsigned char *>(reinterpret_cast<size_t>(bytemap) + 24);
}
