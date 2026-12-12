/*
 * Recovered from GOG 2.1.0.46 DKREIGN.EXE RVA 0x6d270 (40 bytes).
 * Queue symbol: provisional_sub_6d270.
 * Source file clue: D:\Dev\Projects\DarkReign\Unitmisc.c (line 523, expr "u").
 */

#include "retail_strings.h"

struct UnitRecord {
    unsigned char pad0[0x08];
    int category;
};

extern "C" {
    extern const char retail_source_path_001e6188[];
    extern const char g_unitmiscAssertExprU[];
    void __fastcall Game_Assert(int line, const char* file, const char* expr);
}

extern "C" int __fastcall Unitmisc_IsUnitCategoryThree(const UnitRecord* unit) {
    if (!unit) {
        DR_ASSERT_FILE_AT(
            523,
            retail_source_path_001e6188,
            "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c",
            g_unitmiscAssertExprU,
            "u"
        );
    }
    return unit->category == 3;
}
