// Retail RVA 0xa1160 (44 bytes), queue symbol: provisional_sub_a1160
// Source clue: D:\Dev\Projects\DarkReign\Unitact.c line 281, condition "u"

#include "retail_strings.h"

struct UnitActNode {
    unsigned char padding0[0x5c];
    int actionTick;
};

extern "C" {
extern char g_unitactAssertCondU[];
extern char retail_source_path_001f60a8[];
extern int g_gameTick;

void __fastcall Game_Assert(int line, const char *file, const char *expr);
void __fastcall provisional_sub_421a0(UnitActNode *unit);
}

extern "C" void __fastcall Unitact_ResetActionTimer(UnitActNode *unit) {
    if (unit == 0) {
        DR_ASSERT_FILE_AT(
            281,
            retail_source_path_001f60a8,
            "D:\\Dev\\Projects\\DarkReign\\Unitact.c",
            g_unitactAssertCondU,
            "u"
        );
    }

    provisional_sub_421a0(unit);
    unit->actionTick = g_gameTick;
}
