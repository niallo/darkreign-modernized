// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// RVA [0xc3900, 0xc3927), size 39 bytes.
// Source path evidence: "D:\\Dev\\Projects\\DarkReign\\Build.c" (RVA 0x1faa34),
// assert line 518 ("b", RVA 0x1faa30).
// Queue symbol: @Build_IsAvailable@4 (legacy placeholder binding to rename: @provisional_sub_c3900@4).

#include "building_full.h"
#include "retail_strings.h"

extern "C" {

extern const char g_buildGetStateAssertCond[]; // RVA 0x1faa30 ("b")
extern const char g_buildGetStateAssertFile[]; // RVA 0x1faa34 ("D:\\Dev\\Projects\\DarkReign\\Build.c")

void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740

int __fastcall Build_IsAvailable(const Building *b) {
    if (!b) {
        DR_ASSERT_FILE_AT(
            518,
            g_buildGetStateAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildGetStateAssertCond,
            "b");
    }

    return b->state == 0;
}

} // extern "C"
