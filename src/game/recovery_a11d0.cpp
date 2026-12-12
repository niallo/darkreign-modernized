/*
 * Retail RVA: 0xa11d0 (51 bytes)
 * Provisional queue symbol: provisional_sub_a11d0
 * Source clue: D:\Dev\Projects\DarkReign\Unitact.c (line 312, assert "u")
 * Note: RVA 0x1f60f4 ("u") is not yet bound in config/bindings.json;
 * declared as g_unitActAssertCondU for binding review.
 */

#include "retail_strings.h"

struct UnitActionState {
    unsigned char pad00[0x5c];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_92_0[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_92_1[8];
#endif
    int lastActionTick;
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *cond);
void __fastcall provisional_Unitmove_042390(UnitActionState *unit);
void __fastcall provisional_sub_a0d50(UnitActionState *unit);
extern char retail_source_path_001f60f8[];
extern char g_unitActAssertCondU[];
extern int g_gameTick;
}

extern "C" void __fastcall UnitAct_ResetMove(UnitActionState *unit) {
    if (unit == 0) {
        DR_ASSERT_FILE_AT(
            312,
            retail_source_path_001f60f8,
            "D:\\Dev\\Projects\\DarkReign\\Unitact.c",
            g_unitActAssertCondU,
            "u");
    }
    provisional_Unitmove_042390(unit);
    provisional_sub_a0d50(unit);
    unit->lastActionTick = g_gameTick;
}
