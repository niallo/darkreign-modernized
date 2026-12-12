#include "retail_strings.h"

struct AiFsmEntry {
    char *names[3];
    int activeSlot;
};

extern "C" {
extern AiFsmEntry g_aiTeamFsms[9];                      // RVA 0x30cae0 (activeSlot at +0x0c -> 0x30caec)
extern const char g_aiVariationMinAssertCondition[];    // RVA 0x1ed600 ("variation >= 0")
extern const char retail_source_path_001ed610[];        // RVA 0x1ed610 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char g_aiVariationMaxAssertCondition[];    // RVA 0x1ed630 ("variation < AI_MAX_FSMS")
extern const char retail_source_path_001ed648[];        // RVA 0x1ed648 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")

void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x8b7d0 (67 B, Ai.c; queue provisional_sub_8b7d0).
void __fastcall Ai_SetTeamFsmVariation(int teamIndex, int variation) {
    if (variation < 0) {
        DR_ASSERT_FILE_AT(2755,
                          retail_source_path_001ed610, "D:\\Dev\\Projects\\DarkReign\\Ai.c",
                          g_aiVariationMinAssertCondition, "variation >= 0");
    }
    if (variation >= 3) {
        DR_ASSERT_FILE_AT(2756,
                          retail_source_path_001ed648, "D:\\Dev\\Projects\\DarkReign\\Ai.c",
                          g_aiVariationMaxAssertCondition, "variation < AI_MAX_FSMS");
    }
    g_aiTeamFsms[teamIndex].activeSlot = variation;
}
}
