/*
 * Retail RVA: 0x8a830 (45 bytes)
 * Provisional queue symbol: provisional_sub_8a830
 * Source clue: D:\Dev\Projects\DarkReign\Ai.c (line 1944, assert "sf")
 */

#include "retail_strings.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *cond);
extern char provisional_str_1ecbc8[];
extern char provisional_str_1ecbcc[];
extern void *g_aiCurrentSpecialForce;
extern int g_aiSpecialForceIterIndex;
}

extern "C" void __fastcall Ai_BeginSpecialForceIter(void *specialForce) {
    if (specialForce == 0) {
        DR_ASSERT_FILE_AT(
            1944,
            provisional_str_1ecbcc,
            "D:\\Dev\\Projects\\DarkReign\\Ai.c",
            provisional_str_1ecbc8,
            "sf");
    }
    g_aiSpecialForceIterIndex = 0;
    g_aiCurrentSpecialForce = specialForce;
}
