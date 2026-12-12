/*
 * Recovered from GOG 2.1.0.46 DKREIGN.EXE RVA 0x8a8c0 (31 bytes).
 * Queue symbol: provisional_sub_8a8c0.
 * Source file clue: D:\Dev\Projects\DarkReign\Ai.c (line 1978, expr "sf").
 */

#include "retail_strings.h"

struct AiSquadFormation {
    int id;
};

extern "C" {
    extern const char retail_source_path_001ecc28[];
    extern const char g_aiAssertExprSf[];
    void __fastcall Game_Assert(int line, const char* file, const char* expr);
}

extern "C" int __fastcall Ai_GetSquadFormationId(const AiSquadFormation* squadFormation) {
    if (!squadFormation) {
        DR_ASSERT_FILE_AT(
            1978,
            retail_source_path_001ecc28,
            "D:\\Dev\\Projects\\DarkReign\\Ai.c",
            g_aiAssertExprSf,
            "sf"
        );
    }
    return squadFormation->id;
}
